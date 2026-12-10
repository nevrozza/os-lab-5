#include "contracts.h"
#include "math_helpers.h"

float SinIntegral(float A, float B, float e) {
    return integrate(A, B, e, true); // Метод трапеций
}

char* translation(long x) {
    return convert(x, 3); // Троичная система
}
