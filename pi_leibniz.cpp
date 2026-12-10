#include "contract.h"

extern "C" float Pi(int K) {
    float sum = 0.0f;
    for (int i = 0; i < K; i++) {
        float term = 1.0f / (2 * i + 1);
        if (i % 2 == 0) sum += term;
        else            sum -= term;
    }
    return sum * 4.0f;
}