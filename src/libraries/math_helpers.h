#pragma once
#include <algorithm>
#include <climits>
#include <cmath>
#include <limits>

static inline float integrate(float A, float B, float e, bool trapezoids) {
    if (!std::isfinite(A) || !std::isfinite(B) || !std::isfinite(e) || e <= 0)
        return std::numeric_limits<float>::quiet_NaN();
    double a = A, b = B, sign = 1;
    if (a > b) {
        std::swap(a, b);
        sign = -1;
    }
    if (a == b) return 0;
    const double step = e;

    if (b - step >= b)
        return std::numeric_limits<float>::quiet_NaN();
    double sum = 0;
    for (double left = a; left < b;) {
        const double right = std::min(b, left + step);
        if (right <= left) return std::numeric_limits<float>::quiet_NaN();
        double height = std::sin(left);
        if (trapezoids) height = (height + std::sin(right)) / 2;
        sum += height * (right - left);
        left = right;
    }
    return static_cast<float>(sign * sum);
}

static inline char* convert(long x, unsigned base) {
    static char buffer[sizeof(long) * CHAR_BIT + 2];
    char* p = buffer + sizeof(buffer) - 1;
    *p = '\0';
    unsigned long n = static_cast<unsigned long>(x);
    if (x < 0) n = 0UL - n;
    do {
        *--p = static_cast<char>('0' + n % base);
        n /= base;
    } while (n != 0);
    if (x < 0) *--p = '-';
    return p;
}
