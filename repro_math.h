#pragma once

// Maths functions that give the same bits for the same input on every
// compiler and platform. These are fdlibm's functions (fdlibm/), under 1 ulp.
// A program that must give the same result on every platform calls these and
// never libm's. It must also follow the rules of repro_fp.h in its own
// arithmetic.
//
// sqrt, floor, fabs and fmod are not here: IEEE 754 fixes their result, so
// libm's are the same on every platform.
//
// The f versions return the double result rounded to float. This is the same
// on every platform, but in rare cases it is not the float nearest to the
// exact result.
//
// The library is librepro (static, C99). It needs nothing but the C
// library. The functions have no state and may run on any number of threads
// at once.

#ifdef __cplusplus
extern "C" {
#endif

double repro_sin(double x);
double repro_cos(double x);
double repro_tan(double x);
double repro_acos(double x);
double repro_asin(double x);
double repro_atan(double x);
double repro_exp(double x);
double repro_log(double x);
double repro_pow(double x, double y);
double repro_atan2(double y, double x);

float repro_sinf(float x);
float repro_cosf(float x);
float repro_tanf(float x);
float repro_acosf(float x);
float repro_asinf(float x);
float repro_atanf(float x);
float repro_expf(float x);
float repro_logf(float x);
float repro_powf(float x, float y);
float repro_atan2f(float y, float x);

#ifdef __cplusplus
}
#endif
