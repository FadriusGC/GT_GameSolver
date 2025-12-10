#ifndef INPUTDATA_H
#define INPUTDATA_H

#include <string>
#include <vector>

struct GameParams {
  // Основные параметры из парсера товарища
  double p = 0.0;      // maxProductCost (p) - максимальная цена продукта
  int n = 0;           // num - количество фирм
  double rho = 0.0;    // discount (ρ) - коэффициент дисконтирования
  int T = 0;           // time - количество периодов
  double delta = 0.0;  // aging (δ) - коэффициент старения
  double eta = 0.0;    // liquidity (η) - параметр терминальной прибыли

  std::vector<double> eta_i;  // maxCompanyValues (η_i) - максимальные цены для
                              // терминальной прибыли

  double epsilon = 0.0;  // conversion (ε) - коэффициент затрат на инвестиции
  double alpha =
      0.0;  // personalInvestments (α) - эффективность собственных инвестиций
  double beta = 0.0;   // friendsInvestments (β) - эффект от сотрудничества
  double gamma = 0.0;  // notFriendsInvestments (γ) - эффект без сотрудничества

  std::vector<double>
      c0;  // unitCosts (c_i(0)) - начальные удельные издержки фирм
  std::vector<std::vector<double>>
      pi;  // cooperationCosts (π_ij) - издержки сотрудничества
};

struct GameResults {
  std::vector<std::vector<double>> y;            // Инвестиции (y_i(t))
  std::vector<std::vector<double>> u;            // Выпуск (u_i(t))
  std::vector<std::vector<double>> c;            // Издержки (c_i(t))
  std::vector<std::vector<std::vector<int>>> g;  // Сотрудничество (g_ij(t))
  std::vector<double> profits;                   // Прибыли фирм
  int n = 0;                                     // Количество фирм
  int T = 0;                                     // Время

  // Конструктор по умолчанию
  GameResults() = default;
};

#endif  // INPUTDATA_H
