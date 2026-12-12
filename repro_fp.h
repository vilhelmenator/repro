#pragma once
#include <float.h>

// The floating-point rules of code that must give the same bits on every
// compiler and platform. Include this first in every source file of such
// code, C or C++.
//
// 1. No fused multiply-add. A compiler may fuse a * b + c or not, per call
//    site, and the two round differently. The pragma below turns it off. The
//    build must also pass -ffp-contract=off (MSVC: /fp:precise), because
//    -ffp-contract=fast overrides the pragma.
// 2. A double operation is rounded as a double (no x87 extended precision).
// 3. Every function that IEEE 754 does not fix comes from repro_math.h: the
//    system's versions differ between platforms in the last bits. sqrt,
//    floor, fabs and fmod are exact by the standard and stay the system's.
#if defined(_MSC_VER) && !defined(__clang__)
#pragma fp_contract(off)
#else
#pragma STDC FP_CONTRACT OFF
#endif

#if defined(FLT_EVAL_METHOD) && FLT_EVAL_METHOD != 0
#error "repro needs FLT_EVAL_METHOD 0 (SSE2 or arm64, not x87)"
#endif
