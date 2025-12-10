#include "Utils.h"

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

void setupConsole() {
#ifdef _WIN32
  SetConsoleOutputCP(CP_UTF8);
  SetConsoleCP(CP_UTF8);
#endif
}
