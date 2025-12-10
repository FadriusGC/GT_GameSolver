#include <cstdlib>
#include <iostream>
#include <limits>
#include <string>

#include "InputHandler.h"
#include "Solver.h"
#include "TextView.h"
#include "Utils.h"

void clearInputBuffer() {
  std::cin.clear();
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int main() {
  setupConsole();

  std::cout << u8"==================================================\n";
  std::cout << u8"       РЕШЕНИЕ ДИНАМИЧЕСКОЙ СЕТЕВОЙ ИГРЫ\n";
  std::cout << u8"              Автор: Гришин Д.А.\n";
  std::cout << u8"==================================================\n\n";

  while (true) {
    std::cout << u8"Выберите источник данных:\n";
    std::cout << u8"1. Загрузить из файла input.txt\n";
    std::cout << u8"2. Ручной ввод параметров\n";
    std::cout << u8"3. Использовать тестовые данные\n";
    std::cout << u8"4. Выход\n";
    std::cout << u8"\nВаш выбор: ";

    int choice;
    std::cin >> choice;
    clearInputBuffer();

    GameParams params;
    bool paramsValid = false;

    try {
      switch (choice) {
        case 1:
          params = InputHandler::loadFromFile("input.txt");
          paramsValid = InputHandler::validateParams(params);
          break;

        case 2:
          params = InputHandler::manualInput();
          paramsValid = InputHandler::validateParams(params);
          break;

        case 3:
          params = InputHandler::useTestData();
          paramsValid = InputHandler::validateParams(params);
          break;

        case 4:
          std::cout << u8"Выход из программы...\n";
          return 0;

        default:
          std::cout << u8"Неверный выбор! Попробуйте снова.\n\n";
          continue;
      }
    } catch (const std::exception& e) {
      std::cout << u8"Ошибка: " << e.what() << u8"\n\n";
      continue;
    }

    if (!paramsValid) {
      std::cout << u8"Параметры невалидны. Попробуйте снова.\n\n";
      continue;
    }

    // Решение игры
    std::cout << u8"\n" << std::string(50, '=') << std::endl;
    std::cout << u8"              НАЧИНАЕМ ВЫЧИСЛЕНИЯ..." << std::endl;
    std::cout << std::string(50, '=') << std::endl;

    try {
      GameResults results = Solver::solve(params);

      // Отображение краткой сводки
      TextView::displaySummary(results);

      // Сохранение в файл
      char saveChoice;
      std::cout
          << u8"\nСохранить полные результаты в файл game_results.txt? (y/n): ";
      std::cin >> saveChoice;
      clearInputBuffer();

      if (saveChoice == 'y' || saveChoice == 'Y') {
        TextView::writeResultsToFile(results, "game_results.txt");
      }

      // Показать подробные результаты
      std::cout << u8"\nПоказать подробные результаты в консоли? (y/n): ";
      std::cin >> saveChoice;
      clearInputBuffer();

      if (saveChoice == 'y' || saveChoice == 'Y') {
        // Показать полные результаты (аналогично файлу)
        TextView::displayFullResults(results);
      } else {
        // Показать только краткие результаты
        TextView::displayResults(results);
      }

    } catch (const std::exception& e) {
      std::cout << u8"Ошибка при вычислениях: " << e.what() << std::endl;
    }

    // Запрос на продолжение
    std::cout << u8"\n" << std::string(50, '=') << std::endl;
    std::cout << u8"Хотите выполнить еще один расчет? (y/n): ";
    char continueChoice;
    std::cin >> continueChoice;
    clearInputBuffer();

    if (continueChoice != 'y' && continueChoice != 'Y') {
      std::cout << u8"Выход из программы...\n";
      break;
    }

    std::cout << u8"\n";
  }

  return 0;
}
