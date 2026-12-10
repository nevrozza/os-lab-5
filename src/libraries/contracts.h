#pragma once

#if defined(_WIN32) && defined(LAB_EXPORT)
#define LAB_API __declspec(dllexport)
#elif defined(_WIN32) && defined(LAB_IMPORT)
#define LAB_API __declspec(dllimport)
#else
#define LAB_API
#endif

extern "C" {
LAB_API float SinIntegral(float A, float B, float e);
LAB_API char * translation(long x);
}
