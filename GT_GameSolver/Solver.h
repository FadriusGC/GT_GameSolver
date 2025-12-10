#ifndef SOLVER_H
#define SOLVER_H

#include "InputData.h"

class Solver {
 public:
  // Решение игры (точный аналог Solve() товарища)
  static GameResults solve(const GameParams& params);

 private:
  // Вспомогательные функции
  static double powDiscount(double discount, int power);
};

#endif  // SOLVER_H
