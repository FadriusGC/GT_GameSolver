#include "TextView.h"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

#include "Utils.h"

// Функция для записи UTF-8 BOM
static void writeUTF8BOM(std::ofstream& file) {
  unsigned char bom[] = {0xEF, 0xBB, 0xBF};
  file.write(reinterpret_cast<char*>(bom), 3);
}

std::string TextView::formatNumber(double value, int width, int precision) {
  std::stringstream ss;
  ss << std::fixed << std::setprecision(precision) << std::setw(width) << value;
  return ss.str();
}

void TextView::createTable(std::ostream& stream,
                           const std::vector<std::vector<double>>& data,
                           const std::string& title,
                           const std::string& rowPrefix,
                           const std::string& symbol) {
  int n = static_cast<int>(data.size());
  if (n == 0) return;
  int T = static_cast<int>(data[0].size()) - 1;

  stream << u8"\n" << title << u8"\n";
  stream << std::string(60, '-') << u8"\n";

  // Заголовок таблицы
  stream << std::setw(15) << u8"Фирма \\ Время";
  for (int t = 0; t <= T; t++) {
    stream << std::setw(12) << (u8"t=" + std::to_string(t));
  }
  stream << u8"\n" << std::string(60, '-') << u8"\n";

  // Данные
  for (int i = 0; i < n; i++) {
    stream << std::setw(15)
           << (rowPrefix + std::to_string(i + 1) + u8"(t) [" + symbol + u8"]");
    for (int t = 0; t <= T; t++) {
      stream << formatNumber(data[i][t]);
    }
    stream << u8"\n";
  }
  stream << u8"\n";
}

void TextView::writeResultsToFile(const GameResults& results,
                                  const std::string& filename) {
  setupConsole();

  // Открываем файл в бинарном режиме для записи UTF-8
  std::ofstream file(filename, std::ios::binary);

  if (!file.is_open()) {
    std::cerr << u8"Ошибка открытия файла: " << filename << std::endl;
    return;
  }

  int n = results.n;
  int T = results.T;

  // Записываем UTF-8 BOM
  writeUTF8BOM(file);

  // Настройка форматирования
  file << std::fixed << std::setprecision(3);

  // Заголовок
  file << u8"=========================================================\n";
  file << u8"            РЕЗУЛЬТАТЫ ДИНАМИЧЕСКОЙ ИГРЫ\n";
  file << u8"         (с обучением и сотрудничеством фирм)\n";
  file << u8"=========================================================\n\n";
  file << u8"Параметры задачи:\n";
  file << u8"Количество фирм (n): " << n << u8"\n";
  file << u8"Количество периодов (T): " << T << u8"\n";
  file << u8"=========================================================\n\n";

  // Блок 1: Выпуск продукции (u_i(t))
  createTable(file, results.u, u8"БЛОК 1: ВЫПУСК ПРОДУКЦИИ (u_i(t))", u8"u_",
              u8"u");

  // Блок 2: Инвестиции в снижение издержек (y_i(t))
  createTable(file, results.y,
              u8"БЛОК 2: ИНВЕСТИЦИИ В СНИЖЕНИЕ ИЗДЕРЖЕК (y_i(t))", u8"y_",
              u8"y");

  // Блок 3: Удельные издержки (c_i(t))
  createTable(file, results.c, u8"БЛОК 3: УДЕЛЬНЫЕ ИЗДЕРЖКИ (c_i(t))", u8"c_",
              u8"c");

  // Блок 4: Прибыли фирм
  file << u8"\nБЛОК 4: ПРИБЫЛИ ФИРМ\n";
  file << std::string(60, '-') << u8"\n";
  for (int i = 0; i < n; i++) {
    file << u8"Фирма " << i + 1 << u8": "
         << formatNumber(results.profits[i], 15, 2) << u8"\n";
  }

  // Блок 5: Сводная информация
  file << u8"\nБЛОК 5: СВОДНАЯ ИНФОРМАЦИЯ\n";
  file << std::string(60, '-') << u8"\n";

  double totalProfit = 0.0;
  double maxProfit = results.profits[0];
  double minProfit = results.profits[0];
  int bestFirm = 0;
  int worstFirm = 0;

  for (int i = 0; i < n; i++) {
    totalProfit += results.profits[i];
    if (results.profits[i] > maxProfit) {
      maxProfit = results.profits[i];
      bestFirm = i;
    }
    if (results.profits[i] < minProfit) {
      minProfit = results.profits[i];
      worstFirm = i;
    }
  }

  file << u8"Общая прибыль всех фирм: " << formatNumber(totalProfit, 15, 2)
       << u8"\n";
  file << u8"Средняя прибыль: " << formatNumber(totalProfit / n, 15, 2)
       << u8"\n";
  file << u8"Максимальная прибыль: " << formatNumber(maxProfit, 15, 2)
       << u8" (фирма " << bestFirm + 1 << u8")\n";
  file << u8"Минимальная прибыль: " << formatNumber(minProfit, 15, 2)
       << u8" (фирма " << worstFirm + 1 << u8")\n";

  // Блок 6: Сетевые структуры сотрудничества
  file << u8"\nБЛОК 6: СЕТЕВЫЕ СТРУКТУРЫ СОТРУДНИЧЕСТВА (g_ij(t))\n";
  for (int t = 0; t <= T; t++) {
    file << u8"\nВремя t = " << t << u8":\n";
    file << std::setw(8) << u8"i\\j";
    for (int j = 0; j < n; j++) {
      file << std::setw(6) << (u8"F" + std::to_string(j + 1));
    }
    file << u8"\n" << std::string(8 + 6 * n, '-') << u8"\n";

    for (int i = 0; i < n; i++) {
      file << std::setw(8) << (u8"F" + std::to_string(i + 1));
      for (int j = 0; j < n; j++) {
        file << std::setw(6) << results.g[i][j][t];
      }
      file << u8"\n";
    }
  }

  file.close();
  std::cout << u8"Результаты сохранены в файл: " << filename << std::endl;
}

void TextView::displayResults(const GameResults& results) {
  setupConsole();

  int n = results.n;
  int T = results.T;

  std::cout << std::fixed << std::setprecision(3);

  std::cout << u8"\n" << std::string(60, '=') << std::endl;
  std::cout << u8"           ОСНОВНЫЕ РЕЗУЛЬТАТЫ" << std::endl;
  std::cout << std::string(60, '=') << std::endl;

  // Прибыли
  std::cout << u8"\nПРИБЫЛИ ФИРМ:\n";
  std::cout << std::string(40, '-') << std::endl;
  for (int i = 0; i < n; i++) {
    std::cout << u8"Фирма " << i + 1 << u8" (π_" << i + 1 << u8"): "
              << std::setw(15) << results.profits[i] << std::endl;
  }

  // Краткая сводка
  displaySummary(results);

  // Пример динамики для первой фирмы
  if (n > 0) {
    std::cout << u8"\nДИНАМИКА ФИРМЫ 1 (в качестве примера):\n";
    std::cout << std::string(60, '-') << std::endl;
    std::cout << std::setw(8) << u8"Время(t)" << std::setw(12) << u8"u_1(t)"
              << std::setw(12) << u8"y_1(t)" << std::setw(12) << u8"c_1(t)"
              << std::endl;

    for (int t = 0; t <= std::min(T, 5); t++) {
      std::cout << std::setw(8) << t << std::setw(12) << results.u[0][t]
                << std::setw(12) << results.y[0][t] << std::setw(12)
                << results.c[0][t] << std::endl;
    }
    if (T > 5) {
      std::cout << u8"..." << std::endl;
    }
  }
}

void TextView::displayFullResults(const GameResults& results) {
  setupConsole();

  int n = results.n;
  int T = results.T;

  std::cout << std::fixed << std::setprecision(3);

  std::cout << u8"\n" << std::string(60, '=') << std::endl;
  std::cout << u8"           ПОЛНЫЕ РЕЗУЛЬТАТЫ" << std::endl;
  std::cout << std::string(60, '=') << std::endl;

  // Блок 1: Выпуск продукции (u_i(t))
  createTable(std::cout, results.u, u8"БЛОК 1: ВЫПУСК ПРОДУКЦИИ (u_i(t))",
              u8"u_", u8"u");

  // Блок 2: Инвестиции в снижение издержек (y_i(t))
  createTable(std::cout, results.y,
              u8"БЛОК 2: ИНВЕСТИЦИИ В СНИЖЕНИЕ ИЗДЕРЖЕК (y_i(t))", u8"y_",
              u8"y");

  // Блок 3: Удельные издержки (c_i(t))
  createTable(std::cout, results.c, u8"БЛОК 3: УДЕЛЬНЫЕ ИЗДЕРЖКИ (c_i(t))",
              u8"c_", u8"c");

  // Блок 4: Прибыли фирм
  std::cout << u8"\nБЛОК 4: ПРИБЫЛИ ФИРМ\n";
  std::cout << std::string(60, '-') << std::endl;
  for (int i = 0; i < n; i++) {
    std::cout << u8"Фирма " << i + 1 << u8": "
              << formatNumber(results.profits[i], 15, 2) << std::endl;
  }

  // Блок 5: Сводная информация
  std::cout << u8"\nБЛОК 5: СВОДНАЯ ИНФОРМАЦИЯ\n";
  std::cout << std::string(60, '-') << std::endl;

  double totalProfit = 0.0;
  double maxProfit = results.profits[0];
  double minProfit = results.profits[0];
  int bestFirm = 0;
  int worstFirm = 0;

  for (int i = 0; i < n; i++) {
    totalProfit += results.profits[i];
    if (results.profits[i] > maxProfit) {
      maxProfit = results.profits[i];
      bestFirm = i;
    }
    if (results.profits[i] < minProfit) {
      minProfit = results.profits[i];
      worstFirm = i;
    }
  }

  std::cout << u8"Общая прибыль всех фирм: " << formatNumber(totalProfit, 15, 2)
            << std::endl;
  std::cout << u8"Средняя прибыль: " << formatNumber(totalProfit / n, 15, 2)
            << std::endl;
  std::cout << u8"Максимальная прибыль: " << formatNumber(maxProfit, 15, 2)
            << u8" (фирма " << bestFirm + 1 << u8")\n";
  std::cout << u8"Минимальная прибыль: " << formatNumber(minProfit, 15, 2)
            << u8" (фирма " << worstFirm + 1 << u8")\n";

  // Блок 6: Сетевые структуры сотрудничества
  std::cout << u8"\nБЛОК 6: СЕТЕВЫЕ СТРУКТУРЫ СОТРУДНИЧЕСТВА (g_ij(t))\n";
  for (int t = 0; t <= T; t++) {
    std::cout << u8"\nВремя t = " << t << u8":\n";
    std::cout << std::setw(8) << u8"i\\j";
    for (int j = 0; j < n; j++) {
      std::cout << std::setw(6) << (u8"F" + std::to_string(j + 1));
    }
    std::cout << u8"\n" << std::string(8 + 6 * n, '-') << std::endl;

    for (int i = 0; i < n; i++) {
      std::cout << std::setw(8) << (u8"F" + std::to_string(i + 1));
      for (int j = 0; j < n; j++) {
        std::cout << std::setw(6) << results.g[i][j][t];
      }
      std::cout << std::endl;
    }
  }
}

void TextView::displaySummary(const GameResults& results) {
  setupConsole();

  int n = results.n;

  std::cout << u8"\nСВОДНАЯ ИНФОРМАЦИЯ:\n";
  std::cout << std::string(40, '-') << std::endl;

  double totalProfit = 0.0;
  double maxProfit = results.profits[0];
  double minProfit = results.profits[0];
  int bestFirm = 0;
  int worstFirm = 0;

  for (int i = 0; i < n; i++) {
    totalProfit += results.profits[i];
    if (results.profits[i] > maxProfit) {
      maxProfit = results.profits[i];
      bestFirm = i;
    }
    if (results.profits[i] < minProfit) {
      minProfit = results.profits[i];
      worstFirm = i;
    }
  }

  std::cout << u8"Общая прибыль (Σπ_i): " << totalProfit << std::endl;
  std::cout << u8"Средняя прибыль: " << totalProfit / n << std::endl;
  std::cout << u8"Лучшая фирма: №" << bestFirm + 1 << u8" (π_" << bestFirm + 1
            << u8" = " << maxProfit << u8")" << std::endl;
  std::cout << u8"Худшая фирма: №" << worstFirm + 1 << u8" (π_" << worstFirm + 1
            << u8" = " << minProfit << u8")" << std::endl;
}
