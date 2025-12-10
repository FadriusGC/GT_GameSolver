#ifndef INPUTHANDLER_H
#define INPUTHANDLER_H

#include <string>

#include "InputData.h"

class InputHandler {
 public:
  // Загрузка данных из файла (аналог Parse() товарища)
  static GameParams loadFromFile(const std::string& filename);

  // Ручной ввод данных
  static GameParams manualInput();

  // Использование тестовых данных
  static GameParams useTestData();

  // Валидация параметров
  static bool validateParams(const GameParams& params);

 private:
  static double parseDouble(const std::string& str);
  static void printParam(const std::string& name, const std::string& symbol,
                         double value);
  static void printParam(const std::string& name, const std::string& symbol,
                         int value);
};

#endif  // INPUTHANDLER_H
