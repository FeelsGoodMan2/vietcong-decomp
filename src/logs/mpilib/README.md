# PGP mpilib (big integer arithmetic linked into logs.dll)

`mpilib.cpp`, `mpilib.h`: Philip Zimmermann's multiprecision library from PGP 2.3, taken from the ncpfs 2.2.6 source
package (`lib/`, Debian). Copyright 1986-92 Philip Zimmermann, distributed under the GPL according to ncpfs `README.NDS`.

Changed here to match logs.dll: `// FUNCTION:` annotations, `MAX_BIT_PRECISION` 2048, `countbits` returns `int`,
the `mp_smul` loop, and a missing `#` before an `else`. `usuals.h` and `platform.h` are our own.
Built as C++ with `/O2 /Ob2 /G6` (`tools/build.ps1`): 16-bit units, Smith's modmult.
