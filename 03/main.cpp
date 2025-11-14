#include "include/calculator.hpp"
#include <iostream>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Использование: " << argv[0] << " <файл>" << std::endl;
        return 1;
    }

    calc::Parent parent(argv[1]);
    return parent.CalculateSum() ? 0 : 1;
}