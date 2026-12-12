/* The hash of repro's results over fixed inputs. Every compiler and
 * platform must give REPRO_PINNED. The inputs come from integer arithmetic
 * and IEEE 754 basic operations only, so they are the same everywhere. */
#ifndef REPRO_PINNED_H
#define REPRO_PINNED_H

#include "repro_math.h"
#include <math.h>
#include <stdint.h>
#include <string.h>

#define REPRO_PINNED 0x8d783d8090ac2af3ull

static uint64_t repro_mix_(uint64_t h, double v)
{
    uint64_t w;
    memcpy(&w, &v, 8);
    /* every NaN counts as one value: the payload and sign of a NaN result are not pinned */
    if (v != v) w = 0x7ff8000000000000ull;
    return (h ^ w) * 0x100000001b3ull;
}

/* Returns the hash. Also counts the f results that are not the double result rounded. */
static uint64_t repro_pinned_hash(uint32_t* f_off)
{
    uint64_t h = 0xcbf29ce484222325ull, st = 88172645463325252ull;
    uint32_t off = 0;
    for (int i = 0; i < 100000; i++) {
        double u[6];
        for (int k = 0; k < 6; k++) {
            st ^= st << 13, st ^= st >> 7, st ^= st << 17;
            u[k] = (double)(st >> 11) / 9007199254740992.0; /* [0, 1) */
        }
        const double scale = (double)(1ull << (i % 40));
        const double x = (u[0] * 2 - 1) * scale;          /* trig, small to 2^40 */
        const double c = u[1] * 2 - 1;                     /* acos, asin */
        const double e = u[2] * 1500 - 750;                /* exp, past both ends */
        const double m = u[3] * scale / 1048576.0;         /* log: 2^-20 to 2^19 */
        const double base = u[4] * 16, ex = u[5] * 20 - 10; /* pow */
        const double ay = (u[1] - 0.5) * 2e3, ax = (u[2] - 0.5) * 2e3;
        const float xf = (float)x, cf = (float)c, ef = (float)(e / 8), mf = (float)m, bf = (float)base, exf = (float)ex, ayf = (float)ay, axf = (float)ax;
        const double d[10] = {repro_asin(c), repro_sin(x), repro_cos(x), repro_tan(x), repro_acos(c), repro_atan(x), repro_exp(e), repro_log(m), repro_pow(base, ex), repro_atan2(ay, ax)};
        const float f[10] = {repro_asinf(cf), repro_sinf(xf), repro_cosf(xf), repro_tanf(xf), repro_acosf(cf), repro_atanf(xf), repro_expf(ef), repro_logf(mf), repro_powf(bf, exf), repro_atan2f(ayf, axf)};
        const double fd[10] = {repro_asin(cf), repro_sin(xf), repro_cos(xf), repro_tan(xf), repro_acos(cf), repro_atan(xf), repro_exp(ef), repro_log(mf), repro_pow(bf, exf), repro_atan2(ayf, axf)};
        for (int k = 0; k < 10; k++) {
            const float want = (float)fd[k];
            off += memcmp(&f[k], &want, 4) != 0 && (f[k] == f[k] || want == want);
            h = repro_mix_(repro_mix_(h, d[k]), (double)f[k]);
        }
    }
    const double inf = INFINITY, nan = NAN;
    const double special[] = {0.0, -0.0, inf, -inf, nan, 1e300, 5e-324, 710.0, -750.0, 1.0, -1.0, 2.0, 0.5};
    const int n = (int)(sizeof special / sizeof special[0]);
    for (int a = 0; a < n; a++) {
        const double v = special[a];
        h = repro_mix_(h, repro_sin(v)), h = repro_mix_(h, repro_cos(v)), h = repro_mix_(h, repro_tan(v)), h = repro_mix_(h, repro_acos(v)), h = repro_mix_(h, repro_asin(v));
        h = repro_mix_(h, repro_atan(v)), h = repro_mix_(h, repro_exp(v)), h = repro_mix_(h, repro_log(v));
        for (int b = 0; b < n; b++) h = repro_mix_(h, repro_pow(v, special[b])), h = repro_mix_(h, repro_atan2(v, special[b]));
    }
    if (f_off) *f_off = off;
    return h;
}

#endif
