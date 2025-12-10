#include <math.h>

float Pi(int K) {
    double sm = 0.0;
    for (int i = 0; i != K;  ++i) {
        sm += pow(-1.0, i) / (2.0 * i + 1);
    }
    return 4.0 * sm;
}

float E(int x) {
    if (x == 0) {
        return 1.0;
    }
    return pow(1.0 + 1.0 / x, x);
}