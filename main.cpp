#include "Engine.h"
#include <iostream>

int main() {
    try {
        Engine engine;
        engine.init("data/config.txt");
        engine.run();
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << "\n";
    }
    return 0;
}
