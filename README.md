# repro

Code that gives the same bits for the same input on every compiler and
platform. Today: the floating-point rules, and the maths functions `sin`,
`cos`, `tan`, `acos`, `asin`, `atan`, `exp`, `log`, `pow`, `atan2` in double and
float. A C99 static library that needs only the C library.

## Contents
- `repro_fp.h` - the floating-point rules. A source file that must give the same bits includes it first.
- `repro_math.h` - the maths functions. Every name starts with `repro_`.
- `repro_math.c` - the float versions: the double result rounded to float.
- `fdlibm/` - the double versions: FreeBSD's fdlibm sources, unchanged. `fdlibm/math_private.h` is ours and gives the functions their `repro_` names.
- `test/repro_pinned.h` - the hash of fixed inputs that every platform must give.
- `test/repro_test.c` - a C program that checks the hash (`repro_test`).
- `CMakeLists.txt` - `repro` (static library), `repro_obj` (objects, for a project that puts them into its own library), `repro_test`.

## How to extend
Only code that exists to give the same bits everywhere belongs here, and
nothing with state. A new topic gets its own header, `repro_<topic>.h`.

To add a maths function, download its file from the same FreeBSD tag into `fdlibm/`
(see `fdlibm/README.md`). Add its name to the list in `fdlibm/math_private.h`,
declare it in `repro_math.h`, add its float version to `repro_math.c` and its file
to `CMakeLists.txt`. Add it to the hash in `test/repro_pinned.h`, and
change the pinned value in the same change.

## Notes
- Build without fused multiply-add: `-ffp-contract=off`, or `/fp:precise`. The CMake file does this. A build that does not use it must pass the flag itself.
- Code that calls these functions must follow `repro_fp.h` too, or its own arithmetic differs between platforms.
- `sqrt`, `floor`, `fabs` and `fmod` are not here. IEEE 754 fixes their result, so the C library's are the same everywhere.
- A float version is the same on every platform. In rare cases it is not the float nearest to the exact result.
- A change of the pinned hash changes the results of every user.
- The pinned value comes from macOS on arm64. No other platform has run the test yet.
