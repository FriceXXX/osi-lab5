#include <iostream>
#include "contract.h"

int main() {
    std::cout << "Program 1 (linked at compile-time with impl1)\n";
    std::cout << "Commands:\n";
    std::cout << "  1 A B  - GCF(A, B)\n";
    std::cout << "  2 K    - Pi(K)\n";
    std::cout << "  q      - quit\n";

    char cmd;
    while (std::cout << "> " && std::cin >> cmd) {
        if (cmd == 'q' || cmd == 'Q') {
            break;
        } else if (cmd == '1') {
            int a, b;
            if (std::cin >> a >> b) {
                std::cout << "GCF(" << a << ", " << b << ") = " << GCF(a, b) << "\n";
            } else {
                std::cout << "Invalid arguments\n";
            }
        } else if (cmd == '2') {
            int k;
            if (std::cin >> k) {
                std::cout << "Pi(" << k << ") = " << Pi(k) << "\n";
            } else {
                std::cout << "Invalid argument\n";
            }
        } else {
            std::cout << "Unknown command\n";
        }
    }
    return 0;
}