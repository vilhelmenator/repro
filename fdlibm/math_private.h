/*
 * NOT FreeBSD's math_private.h. This is repro's stand-in for it: only what
 * the .c files in this folder use, written so that they compile unchanged as
 * C, on any compiler, with every double operation rounded as IEEE 754 double.
 *
 * Every .c file includes the system's <math.h> before this header. The names
 * below are then changed, so a file defines repro_sin and not sin, and the
 * host's maths library is not replaced.
 */
#ifndef REPRO_FDLIBM_MATH_PRIVATE_H
#define REPRO_FDLIBM_MATH_PRIVATE_H

/* The sources assume a double operation is rounded as a double. */
#include "../repro_fp.h"
#include <math.h>
#include <stdint.h>
#include <string.h>

#if defined(__clang__)
#pragma clang diagnostic ignored "-Wparentheses"
#pragma clang diagnostic ignored "-Wshift-op-parentheses"
#pragma clang diagnostic ignored "-Wunused-variable"
#pragma clang diagnostic ignored "-Wunused-function"
#pragma clang diagnostic ignored "-Wunused-const-variable"
#elif defined(_MSC_VER)
#pragma warning(disable : 4723 4756 4244 4146)
#endif

/* the public functions (repro_math.h) */
#define sin repro_sin
#define cos repro_cos
#define tan repro_tan
#define acos repro_acos
#define asin repro_asin
#define atan repro_atan
#define exp repro_exp
#define log repro_log
#define pow repro_pow
#define atan2 repro_atan2
/* the kernels the files share */
#define __kernel_sin repro_kernel_sin
#define __kernel_cos repro_kernel_cos
#define __kernel_tan repro_kernel_tan
#define __kernel_rem_pio2 repro_kernel_rem_pio2
double repro_atan(double x);
double repro_kernel_sin(double x, double y, int iy);
double repro_kernel_cos(double x, double y);
double repro_kernel_tan(double x, double y, int iy);
int repro_kernel_rem_pio2(double* x, double* y, int e0, int nx, int prec);
/* fabs, floor, scalbn and sqrt are exact by IEEE 754, so the system's are used */

/* The words of a double, through memcpy: no aliasing or union rules to trust. */
#define EXTRACT_WORDS(hi, lo, d) do { uint64_t w_; memcpy(&w_, &(d), 8); (hi) = (int32_t)(w_ >> 32); (lo) = (uint32_t)w_; } while (0)
#define GET_HIGH_WORD(hi, d) do { uint64_t w_; memcpy(&w_, &(d), 8); (hi) = (int32_t)(w_ >> 32); } while (0)
#define GET_LOW_WORD(lo, d) do { uint64_t w_; memcpy(&w_, &(d), 8); (lo) = (uint32_t)w_; } while (0)
#define INSERT_WORDS(d, hi, lo) do { uint64_t w_ = ((uint64_t)(uint32_t)(hi) << 32) | (uint32_t)(lo); memcpy(&(d), &w_, 8); } while (0)
#define SET_HIGH_WORD(d, hi) do { uint64_t w_; memcpy(&w_, &(d), 8); w_ = ((uint64_t)(uint32_t)(hi) << 32) | (uint32_t)w_; memcpy(&(d), &w_, 8); } while (0)
#define SET_LOW_WORD(d, lo) do { uint64_t w_; memcpy(&w_, &(d), 8); w_ = (w_ & 0xffffffff00000000ull) | (uint32_t)(lo); memcpy(&(d), &w_, 8); } while (0)

/* doubles are evaluated as doubles (checked in repro_fp.h), so a plain assignment drops nothing */
#define STRICT_ASSIGN(type, lval, rval) ((lval) = (rval))
/* x + y in double: NaN in, NaN out */
#define nan_mix(x, y) ((x) + (y))
/* nearest integer for |x| < 2^51, in round-to-nearest; then its int */
#define rnint(x) (((double)(x) + 6755399441055744.0) - 6755399441055744.0)
#define irint(x) ((int)(x))

#define __weak_reference(sym, alias)
#ifndef __always_inline
#define __always_inline
#endif
#ifdef _MSC_VER
typedef uint32_t u_int32_t;
#else
#include <sys/types.h>
#endif

#endif
