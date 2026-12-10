#include "contract.h"

extern "C" float Pi(int K) {
    double product = 1.0;  
    for (int n = 1; n <= K; n++) {
        double n_d = static_cast<double>(n);
        double num = 4.0 * n_d * n_d;        
        double den = 4.0 * n_d * n_d - 1.0;
        product *= num / den;
    }
    return static_cast<float>(product * 2.0);
}