#include "contract.h"

extern "C" int GCF(int A, int B) {
    int min = (A < B) ? A : B;
    int result = 1;
    for (int i = 1; i <= min; i++) {
        if (A % i == 0 && B % i == 0) {
            result = i;
        }
    }
    return result;
}