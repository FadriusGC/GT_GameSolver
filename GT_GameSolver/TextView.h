#ifndef TEXTVIEW_H
#define TEXTVIEW_H

#include <ostream>
#include <string>

#include "InputData.h"

class TextView {
 public:
  // Запись результатов в файл с таблицами
  static void writeResultsToFile(const GameResults& results,
                                 const std::string& filename);

  // Отображение результатов в консоли (кратко)
  static void displayResults(const GameResults& results);

  // Отображение полных результатов в консоли (аналогично файлу)
  static void displayFullResults(const GameResults& results);

  // Отображение краткой сводки
  static void displaySummary(const GameResults& results);

 private:
  // Форматирование чисел
  static std::string formatNumber(double value, int width = 12,
                                  int precision = 3);

  // Создание таблиц
  static void createTable(std::ostream& stream,
                          const std::vector<std::vector<double>>& data,
                          const std::string& title,
                          const std::string& rowPrefix,
                          const std::string& symbol);
};

#endif  // TEXTVIEW_H
