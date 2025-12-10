#include "Solver.h"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>

#include "Utils.h"

double Solver::powDiscount(double discount, int power) {
  return std::pow(discount, power);
}

GameResults Solver::solve(const GameParams& params) {
  setupConsole();

  int n = params.n;
  int T = params.T;

  // Инициализация массивов как у товарища
  std::vector<std::vector<double>> c(n, std::vector<double>(T + 1, 0.0));
  std::vector<std::vector<double>> phi(n, std::vector<double>(T + 1, 0.0));
  std::vector<std::vector<double>> y(n, std::vector<double>(T + 1, 0.0));
  std::vector<std::vector<double>> u(n, std::vector<double>(T + 1, 0.0));
  std::vector<std::vector<std::vector<int>>> g(
      n, std::vector<std::vector<int>>(n, std::vector<int>(T + 1, 0)));

  // 1. Инициализация начальных условий (как у товарища)
  for (int i = 0; i < n; i++) {
    for (int t = 0; t <= T; t++) {
      c[i][t] = params.c0[i];  // c[i,t] = c[i,0] для всех t
    }
  }

  // phi[i,T] = -discount^T * liquidity (η)
  for (int i = 0; i < n; i++) {
    phi[i][T] = -powDiscount(params.rho, T) * params.eta;
  }

  // y[i,T-1] = -personalInvestments (α) / (discount^(T-1) * conversion (ε)) *
  // phi[i,T]
  for (int i = 0; i < n; i++) {
    y[i][T - 1] = -params.alpha /
                  (powDiscount(params.rho, T - 1) * params.epsilon) * phi[i][T];
  }

  // u[i,0] = (maxProductCost (p) - (n+1)*unitCosts[i,0] + sumOtherCosts) /
  // (n+1)
  for (int i = 0; i < n; i++) {
    double sumOtherCosts = 0.0;
    for (int j = 0; j < n; j++) {
      if (j != i) sumOtherCosts += params.c0[j];
    }
    u[i][0] = (params.p - (n + 1) * params.c0[i] + sumOtherCosts) / (n + 1);

    // Копируем начальное значение на все моменты
    for (int t = 1; t <= T; t++) {
      u[i][t] = u[i][0];
    }
  }

  // g[i,j,T-1] - определение сотрудничества в последний момент
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      if (i == j) continue;

      double threshold = -1.0 / powDiscount(params.rho, T - 1) *
                         (params.beta - params.gamma) * y[j][T - 1] * phi[i][T];

      g[i][j][T - 1] = (params.pi[i][j] < threshold) ? 1 : 0;
    }
  }

  // 2. Итерационный процесс (метод стрельбы)
  double epsilon = 1e-100;  // как у товарища
  int maxIterations = 1000;

  for (int iter = 0; iter < maxIterations; iter++) {
    // Сохраняем старые значения для проверки сходимости
    auto old_c = c;
    auto old_phi = phi;
    auto old_y = y;
    auto old_u = u;

    // 2.1 Обратный проход (от T-1 к 0) - как у товарища
    for (int t = T - 1; t >= 0; t--) {
      for (int i = 0; i < n; i++) {
        // Оптимальные инвестиции
        y[i][t] = -params.alpha /
                  (powDiscount(params.rho, t) * params.epsilon) * phi[i][t + 1];

        // Оптимальное сотрудничество
        for (int j = 0; j < n; j++) {
          if (i == j) continue;

          double threshold = -1.0 / powDiscount(params.rho, t) *
                             (params.beta - params.gamma) * y[j][t] *
                             phi[i][t + 1];

          g[i][j][t] = (params.pi[i][j] < threshold) ? 1 : 0;
        }

        // Уравнение для сопряженной переменной
        phi[i][t] = -powDiscount(params.rho, t) * u[i][t] +
                    params.delta * phi[i][t + 1];
      }
    }

    // 2.2 Прямой проход (от 0 к T) - как у товарища
    for (int t = 0; t <= T; t++) {
      for (int i = 0; i < n; i++) {
        // Суммарный эффект от сотрудничества
        double sumG = 0.0;
        for (int j = 0; j < n; j++) {
          if (i == j) continue;

          // Взаимное сотрудничество дает больший эффект
          if (g[i][j][t] == 1 && g[j][i][t] == 1) {
            sumG += params.beta * y[j][t];
          } else {
            sumG += params.gamma * y[j][t];
          }
        }

        // Динамика издержек: c[i,t+1] = aging (δ) * c[i,t] -
        // personalInvestments (α) * y[i,t] - sumG
        if (t < T) {
          c[i][t + 1] = params.delta * c[i][t] - params.alpha * y[i][t] - sumG;
        }

        // Оптимальный выпуск (равновесие Курно)
        double sumC = 0.0;
        for (int j = 0; j < n; j++) {
          sumC += c[j][t];
        }

        u[i][t] = (params.p - (n + 1) * c[i][t] + sumC) / (n + 1);
      }
    }

    // 2.3 Проверка сходимости - как у товарища
    double maxChange = 0.0;
    for (int i = 0; i < n; i++) {
      for (int t = 0; t <= T; t++) {
        maxChange = std::max(maxChange, std::abs(c[i][t] - old_c[i][t]));
        maxChange = std::max(maxChange, std::abs(phi[i][t] - old_phi[i][t]));
        maxChange = std::max(maxChange, std::abs(y[i][t] - old_y[i][t]));
        maxChange = std::max(maxChange, std::abs(u[i][t] - old_u[i][t]));
      }
    }

    if (maxChange < epsilon) {
      std::cout << u8"Сходимость достигнута на итерации " << iter << std::endl;
      break;
    }

    if (iter == maxIterations - 1) {
      std::cout << u8"Достигнуто максимальное число итераций" << std::endl;
    }
  }

  // 3. Расчет прибылей - как у товарища
  std::vector<double> profits(n, 0.0);

  for (int i = 0; i < n; i++) {
    // Терминальная прибыль: discount^T * (maxCompanyValues[i] - liquidity *
    // c[i,T])
    double profit =
        powDiscount(params.rho, T) * (params.eta_i[i] - params.eta * c[i][T]);

    // Прибыль в каждый момент времени
    for (int t = 0; t < T; t++) {
      // Доход от продаж: (p - c[i,t] - Σu[j,t]) * u[i,t]
      double sumU = 0.0;
      for (int j = 0; j < n; j++) {
        sumU += u[j][t];
      }
      double revenue = (params.p - c[i][t] - sumU) * u[i][t];

      // Затраты на инвестиции: (conversion * y[i,t]^2) / 2
      double investmentCost = (params.epsilon * y[i][t] * y[i][t]) / 2.0;

      // Затраты на сотрудничество: Σπ_ij * g[i,j,t] * g[j,i,t]
      double cooperationCost = 0.0;
      for (int j = 0; j < n; j++) {
        if (i == j) continue;
        cooperationCost += params.pi[i][j] * g[i][j][t] * g[j][i][t];
      }

      // Дисконтированная прибыль
      profit += (revenue - investmentCost - cooperationCost) *
                powDiscount(params.rho, t);
    }

    profits[i] = profit;
  }

  // Корректировка сетевых структур (взаимность) - как у товарища
  for (int t = 0; t <= T; t++) {
    for (int i = 0; i < n; i++) {
      for (int j = 0; j < n; j++) {
        if (i == j) continue;
        if (g[i][j][t] == 0) g[j][i][t] = 0;
      }
    }
  }

  // Установка выпуска в момент T в 0
  for (int i = 0; i < n; i++) {
    u[i][T] = 0.0;
  }

  // Возврат результатов
  GameResults result;
  result.y = y;
  result.u = u;
  result.c = c;
  result.g = g;
  result.profits = profits;
  result.n = n;
  result.T = T;

  return result;
}
