#include <math.h>

float Pi(int K) {
    double prod = 1.0;
    for (int i = 1; i <= K;  ++i) {
        double numer =  4.0 * pow(i, 2.0);
        double denum = numer - 1;
        prod *= (numer / denum);
    }
    return 2.0 * prod;
}

float E(int x) {
    double sum = 0.0;
    double factorial = 1.0;
    for (int i = 0; i <= x; ++i) {
        factorial *= i;
        sum += 1.0 / factorial;
    }
    return sum;
}