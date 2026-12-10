#include <iostream>
#include <string>
#include <dlfcn.h>
#include "contract.h"

typedef int   (*GCF_FUNC)(int, int);
typedef float (*PI_FUNC)(int);

int main() {
    void *handle = nullptr;
    GCF_FUNC gcf = nullptr;
    PI_FUNC  pi  = nullptr;
    int current_impl = 1;

    std::string lib_path = "./libimpl" + std::to_string(current_impl) + ".so";
    handle = dlopen(lib_path.c_str(), RTLD_NOW);
    if (!handle) {
        std::cerr << "dlopen failed: " << dlerror() << "\n";
        return 1;
    }

    *(void**)(&gcf) = dlsym(handle, "GCF");
    *(void**)(&pi)  = dlsym(handle, "Pi");
    if (!gcf || !pi) {
        std::cerr << "dlsym failed: " << dlerror() << "\n";
        dlclose(handle);
        return 1;
    }

    std::cout << "Program 2 (dynamic loading via dlopen)\n";
    std::cout << "Loaded: " << lib_path << " (implementation " << current_impl << ")\n";
    std::cout << "Commands:\n";
    std::cout << "  0      - switch implementation\n";
    std::cout << "  1 A B  - GCF(A, B)\n";
    std::cout << "  2 K    - Pi(K)\n";
    std::cout << "  q      - quit\n";

    char cmd;
    while (std::cout << "> " && std::cin >> cmd) {
        if (cmd == 'q' || cmd == 'Q') {
            break;
        } else if (cmd == '0') {
            dlclose(handle);
            current_impl = (current_impl == 1) ? 2 : 1;
            lib_path = "./libimpl" + std::to_string(current_impl) + ".so";

            handle = dlopen(lib_path.c_str(), RTLD_NOW);
            if (!handle) {
                std::cerr << "dlopen failed: " << dlerror() << "\n";
                return 1;
            }
            *(void**)(&gcf) = dlsym(handle, "GCF");
            *(void**)(&pi)  = dlsym(handle, "Pi");
            if (!gcf || !pi) {
                std::cerr << "dlsym failed: " << dlerror() << "\n";
                dlclose(handle);
                return 1;
            }
            std::cout << "Switched to implementation " << current_impl
                      << " (" << lib_path << ")\n";
        } else if (cmd == '1') {
            int a, b;
            if (std::cin >> a >> b) {
                std::cout << "GCF(" << a << ", " << b << ") = " << gcf(a, b) << "\n";
            } else {
                std::cout << "Invalid arguments\n";
            }
        } else if (cmd == '2') {
            int k;
            if (std::cin >> k) {
                std::cout << "Pi(" << k << ") = " << pi(k) << "\n";
            } else {
                std::cout << "Invalid argument\n";
            }
        } else {
            std::cout << "Unknown command\n";
        }
    }

    dlclose(handle);
    return 0;
}