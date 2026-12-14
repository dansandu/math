#pragma once
#if defined(_WIN32)
#if defined(DANSANDU_MATH_BUILDING)
#define DANSANDU_MATH_EXPORT __declspec(dllexport)
#else
#define DANSANDU_MATH_EXPORT __declspec(dllimport)
#endif
#else
#define DANSANDU_MATH_EXPORT __attribute__((visibility("default")))
#endif
