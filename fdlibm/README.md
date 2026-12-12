# fdlibm (from FreeBSD msun)

The maths functions of repro: `sin`, `cos`, `tan`, `acos`, `asin`, `atan`, `exp`,
`log`, `pow`, `atan2` in IEEE double arithmetic only. The system's versions differ
between platforms in the last bits; these give the same bits everywhere, with
an error under 1 ulp.

- **Source:** FreeBSD `lib/msun/src`, tag `release/14.1.0`
  (`https://raw.githubusercontent.com/freebsd/freebsd-src/release/14.1.0/lib/msun/src/<file>`).
- **Licence:** Sun Microsystems' notice at the top of every file: "Permission
  to use, copy, modify, and distribute this software is freely granted,
  provided that this notice is preserved."
- **The `.c` files are unchanged.** Do not edit them; to update, download the
  same files from a newer tag and run `repro_test`.
- **`math_private.h` is ours,** not FreeBSD's: the few macros the files use.

Each file is compiled as C on its own (`../CMakeLists.txt`). `math_private.h`
changes the names, so a file defines `repro_sin` and not `sin`, and the host's
maths library is not replaced. `e_rem_pio2.c` is not compiled on its own:
`s_sin.c`, `s_cos.c` and `s_tan.c` include it.

| File | Function |
|---|---|
| `s_sin.c`, `s_cos.c`, `s_tan.c` | sin, cos, tan |
| `k_sin.c`, `k_cos.c`, `k_tan.c` | their kernels on [-pi/4, pi/4] |
| `e_rem_pio2.c`, `k_rem_pio2.c` | argument reduction by pi/2 |
| `e_exp.c`, `e_log.c`, `e_pow.c` | exp, log, pow |
| `s_atan.c`, `e_atan2.c` | atan, atan2 |
| `e_acos.c`, `e_asin.c` | acos, asin |
