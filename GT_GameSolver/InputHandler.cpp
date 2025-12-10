#include "InputHandler.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "Utils.h"

double InputHandler::parseDouble(const std::string& str) {
  std::stringstream ss(str);
  double value;
  ss >> value;
  if (ss.fail()) {
    throw std::invalid_argument(u8"Не удалось преобразовать строку в число: " +
                                str);
  }
  return value;
}

void InputHandler::printParam(const std::string& name,
                              const std::string& symbol, double value) {
  std::cout << name << u8" (" << symbol << u8") = " << value << std::endl;
}

void InputHandler::printParam(const std::string& name,
                              const std::string& symbol, int value) {
  std::cout << name << u8" (" << symbol << u8") = " << value << std::endl;
}

GameParams InputHandler::loadFromFile(const std::string& filename) {
  setupConsole();

  std::ifstream file(filename);
  if (!file.is_open()) {
    throw std::runtime_error(u8"Не удалось открыть файл: " + filename);
  }

  GameParams params;
  std::vector<std::string> lines;
  std::string line;

  // Читаем все строки из файла
  while (std::getline(file, line)) {
    // Удаляем комментарии (все после #)
    std::size_t commentPos = line.find('#');
    if (commentPos != std::string::npos) {
      line = line.substr(0, commentPos);
    }

    // Удаляем начальные и конечные пробелы
    line.erase(0, line.find_first_not_of(" \t"));
    line.erase(line.find_last_not_of(" \t") + 1);

    if (!line.empty()) {
      lines.push_back(line);
    }
  }
  file.close();

  if (lines.size() < 12) {
    throw std::runtime_error(
        u8"Недостаточно строк в файле. Ожидается минимум 12 строк.");
  }

  // Парсим данные в точном соответствии с парсером товарища
  try {
    // Строка 0: p (maxProductCost)
    params.p = parseDouble(lines[0]);

    // Строка 1: n (num)
    params.n = std::stoi(lines[1]);

    // Строка 2: rho (discount)
    params.rho = parseDouble(lines[2]);

    // Строка 3: T (time)
    params.T = std::stoi(lines[3]);

    // Строка 4: delta (aging)
    params.delta = parseDouble(lines[4]);

    // Строка 5: eta (liquidity)
    params.eta = parseDouble(lines[5]);

    // Строка 6: eta_i (maxCompanyValues)
    std::stringstream ss6(lines[6]);
    std::string value;
    params.eta_i.clear();
    while (ss6 >> value) {
      params.eta_i.push_back(parseDouble(value));
    }

    // Строка 7: epsilon (conversion)
    params.epsilon = parseDouble(lines[7]);

    // Строка 8: alpha (personalInvestments)
    params.alpha = parseDouble(lines[8]);

    // Строка 9: beta (friendsInvestments)
    params.beta = parseDouble(lines[9]);

    // Строка 10: gamma (notFriendsInvestments)
    params.gamma = parseDouble(lines[10]);

    // Строка 11: c0 (unitCosts)
    std::stringstream ss11(lines[11]);
    params.c0.clear();
    while (ss11 >> value) {
      params.c0.push_back(parseDouble(value));
    }

    // Строки 12..12+n-1: pi (cooperationCosts)
    if (lines.size() < static_cast<std::size_t>(12 + params.n)) {
      throw std::runtime_error(
          u8"Недостаточно строк для матрицы издержек сотрудничества.");
    }

    params.pi.resize(params.n, std::vector<double>(params.n, 0.0));
    for (int i = 0; i < params.n; i++) {
      std::stringstream ss(lines[12 + i]);
      for (int j = 0; j < params.n; j++) {
        if (!(ss >> value)) {
          throw std::runtime_error(
              u8"Ошибка чтения матрицы издержек сотрудничества.");
        }
        params.pi[i][j] = parseDouble(value);
      }
    }

  } catch (const std::exception& e) {
    throw std::runtime_error(std::string(u8"Ошибка разбора файла: ") +
                             e.what());
  }

  // Выводим информацию о загруженных данных
  std::cout << u8"\nЗагружены параметры из файла:\n";
  std::cout << u8"===============================\n";
  printParam(u8"Максимальная цена продукта", "p", params.p);
  printParam(u8"Количество фирм", "n", params.n);
  printParam(u8"Коэффициент дисконтирования", u8"ρ", params.rho);
  printParam(u8"Количество периодов", "T", params.T);
  printParam(u8"Коэффициент старения", u8"δ", params.delta);
  printParam(u8"Параметр терминальной прибыли", u8"η", params.eta);
  std::cout << u8"Максимальные цены (η_i): ";
  for (double val : params.eta_i) std::cout << val << u8" ";
  std::cout << u8"\n";
  printParam(u8"Коэффициент затрат на инвестиции", u8"ε", params.epsilon);
  printParam(u8"Эффективность инвестиций", u8"α", params.alpha);
  printParam(u8"Эффект сотрудничества", u8"β", params.beta);
  printParam(u8"Эффект без сотрудничества", u8"γ", params.gamma);
  std::cout << u8"Начальные издержки (c_i(0)): ";
  for (double val : params.c0) std::cout << val << u8" ";
  std::cout << u8"\n";

  return params;
}

GameParams InputHandler::manualInput() {
  setupConsole();

  GameParams params;

  std::cout << u8"\n=== Ручной ввод параметров ===\n\n";

  // Основные параметры
  std::cout << u8"Основные параметры:\n";
  std::cout << u8"-------------------\n";
  std::cout << u8"Максимальная цена продукта (p): ";
  std::cin >> params.p;

  std::cout << u8"Количество фирм (n): ";
  std::cin >> params.n;

  std::cout << u8"Коэффициент дисконтирования (ρ, 0<ρ<1): ";
  std::cin >> params.rho;

  std::cout << u8"Количество периодов (T): ";
  std::cin >> params.T;

  std::cout << u8"Коэффициент старения (δ): ";
  std::cin >> params.delta;

  std::cout << u8"Параметр терминальной прибыли (η): ";
  std::cin >> params.eta;

  // Максимальные цены
  params.eta_i.resize(params.n);
  std::cout << u8"\nМаксимальные цены для терминальной прибыли (η_i):\n";
  for (int i = 0; i < params.n; i++) {
    std::cout << u8"η_" << i + 1 << u8": ";
    std::cin >> params.eta_i[i];
  }

  // Параметры инвестиций
  std::cout << u8"\nПараметры инвестиций:\n";
  std::cout << u8"---------------------\n";
  std::cout << u8"Коэффициент затрат на инвестиции (ε): ";
  std::cin >> params.epsilon;

  std::cout << u8"Эффективность собственных инвестиций (α): ";
  std::cin >> params.alpha;

  std::cout << u8"Эффект сотрудничества (β): ";
  std::cin >> params.beta;

  std::cout << u8"Эффект без сотрудничества (γ): ";
  std::cin >> params.gamma;

  // Начальные издержки
  params.c0.resize(params.n);
  std::cout << u8"\nНачальные удельные издержки (c_i(0)):\n";
  for (int i = 0; i < params.n; i++) {
    std::cout << u8"c_" << i + 1 << u8"(0): ";
    std::cin >> params.c0[i];
  }

  // Матрица издержек сотрудничества
  params.pi.resize(params.n, std::vector<double>(params.n));
  std::cout << u8"\nИздержки сотрудничества (π_ij):\n";
  for (int i = 0; i < params.n; i++) {
    for (int j = 0; j < params.n; j++) {
      if (i == j) {
        params.pi[i][j] = 0.0;
      } else {
        std::cout << u8"π_" << i + 1 << j + 1 << u8": ";
        std::cin >> params.pi[i][j];
      }
    }
  }

  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

  return params;
}

GameParams InputHandler::useTestData() {
  setupConsole();

  GameParams params;

  // Тестовые данные из задания
  params.epsilon = 100.0;  // ε
  params.n = 5;            // n
  params.T = 4;            // T
  params.eta = 100.0;      // η

  params.eta_i.resize(params.n, 100000.0);  // η_i = 100000

  params.rho = 0.95;                  // ρ
  params.c0.resize(params.n, 100.0);  // c_0 = [100, 100, 100, 100, 100]
  params.alpha = 1.5;                 // α
  params.beta = 1.0;                  // β
  params.gamma = 0.7;                 // γ
  params.p = 800.0;                   // p
  params.delta = 1.2;                 // δ

  // Матрица стоимостей кооперации
  params.pi.resize(params.n, std::vector<double>(params.n, 0.0));

  // Заполняем матрицу согласно тестовым данным
  double matrix[5][5] = {{0, 800, 800, 800, 900},
                         {800, 0, 900, 800, 10000},
                         {900, 800, 0, 700, 800},
                         {900, 700, 700, 0, 1000},
                         {800, 800, 800, 700, 0}};

  for (int i = 0; i < params.n; i++) {
    for (int j = 0; j < params.n; j++) {
      params.pi[i][j] = matrix[i][j];
    }
  }

  std::cout << u8"\nИспользуются тестовые данные:\n";
  std::cout << u8"=============================\n";
  printParam(u8"Коэффициент затрат на инвестиции", u8"ε", params.epsilon);
  printParam(u8"Количество фирм", "n", params.n);
  printParam(u8"Количество периодов", "T", params.T);
  printParam(u8"Параметр терминальной прибыли", u8"η", params.eta);
  std::cout << u8"Максимальные цены (η_i): ";
  for (double val : params.eta_i) std::cout << val << u8" ";
  std::cout << u8"\n";
  printParam(u8"Коэффициент дисконтирования", u8"ρ", params.rho);
  std::cout << u8"Начальные издержки (c_i(0)): ";
  for (double val : params.c0) std::cout << val << u8" ";
  std::cout << u8"\n";
  printParam(u8"Эффективность инвестиций", u8"α", params.alpha);
  printParam(u8"Эффект сотрудничества", u8"β", params.beta);
  printParam(u8"Эффект без сотрудничества", u8"γ", params.gamma);
  printParam(u8"Максимальная цена", "p", params.p);
  printParam(u8"Коэффициент старения", u8"δ", params.delta);

  return params;
}

bool InputHandler::validateParams(const GameParams& params) {
  setupConsole();

  if (params.n <= 0) {
    std::cout << u8"Ошибка: количество фирм (n) должно быть положительным.\n";
    return false;
  }

  if (params.T <= 0) {
    std::cout
        << u8"Ошибка: количество периодов (T) должно быть положительным.\n";
    return false;
  }

  if (params.rho <= 0 || params.rho >= 1) {
    std::cout << u8"Ошибка: коэффициент дисконтирования (ρ) должен быть в "
                 u8"интервале (0,1).\n";
    return false;
  }

  if (static_cast<int>(params.c0.size()) != params.n) {
    std::cout << u8"Ошибка: неверное количество начальных издержек.\n";
    return false;
  }

  if (static_cast<int>(params.eta_i.size()) != params.n) {
    std::cout << u8"Ошибка: неверное количество максимальных цен.\n";
    return false;
  }

  if (static_cast<int>(params.pi.size()) != params.n) {
    std::cout << u8"Ошибка: неверный размер матрицы издержек сотрудничества.\n";
    return false;
  }

  std::cout << u8"\n✓ Параметры успешно проверены.\n";
  return true;
}
