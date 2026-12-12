/* The f versions of repro_math.h. The double versions are the files of fdlibm/. */
#include "repro_fp.h"
#include "repro_math.h"

float repro_sinf(float x) { return (float)repro_sin(x); }
float repro_cosf(float x) { return (float)repro_cos(x); }
float repro_tanf(float x) { return (float)repro_tan(x); }
float repro_acosf(float x) { return (float)repro_acos(x); }
float repro_asinf(float x) { return (float)repro_asin(x); }
float repro_atanf(float x) { return (float)repro_atan(x); }
float repro_expf(float x) { return (float)repro_exp(x); }
float repro_logf(float x) { return (float)repro_log(x); }
float repro_powf(float x, float y) { return (float)repro_pow(x, y); }
float repro_atan2f(float y, float x) { return (float)repro_atan2(y, x); }
