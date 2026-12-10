#include "contracts.h"
#include "math_helpers.h"

float SinIntegral(float A, float B, float e) {
    return integrate(A, B, e, false); // Метод левых прямоугольников
}

char* translation(long x) {
    return convert(x, 2); // Двоичная система
}
