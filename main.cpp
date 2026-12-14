#include "GameController.h"
#include <clocale>

int main() {
    setlocale(LC_ALL, "Russian");
    GameController controller;
    controller.runSerializationScenarios();
    controller.runConsoleLoop();
    return 0;
}
