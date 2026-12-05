#include <iostream>
#include <ostream>

#include "base/Application.h"

using namespace Azer;

int main() {
    try {
        Application app;
        app.Run();
    } catch (std::exception& e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }

    return 0;
}
