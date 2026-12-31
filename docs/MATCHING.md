# Matching tricks

How to get MSVC6 SP5 (/Ob2) to emit the original bytes. Each entry is a pattern that actually fixed a diff.

## Source conventions

- Build is object-only: a class can be redeclared minimally (only the fields/methods used) in another TU.
- Calls resolve by an annotated declaration comment: `int Foo(int a); // 0x10001234`. CRT and logs.dll imports resolve automatically.
- Grep for `g_XXXXXXXX` before adding a `// GLOBAL:` – a duplicate definition breaks the build.
- Small same-TU callees get inlined (/Ob2). If the original calls them, put the caller in a different TU;
  if the original inlines them (e.g. `GetCurBatchMagazineId`), the caller must be in the same TU.
- MSVC6 `for` scope leaks: reusing `for (int i...)` twice in one function is an error.

## Tricks that worked

- Branch layout: swap if/else bodies (or test `!= 0` vs `== 0`) to flip `je`/`jne`.
- `!= 2` compiled as `mov; sub 2; je` → write `switch (x) { case 2: break; default: ... }`.
- Unsigned `x > 0` gives `jbe/ja`; plain `x` gives `je/jne`.
- Tail-merged switch blocks keep source case order; reorder the cases to match.
- `r = cond ? a : 0` gives `neg; sbb; and`.
- Store order follows statement order; when two loads come in the wrong registers, reorder the stores.
- Struct copy vs field-wise copy differ (c_Vector3). `v = f();` (assignment) copies through `eax`; `T v = f();` does not.
- Loop index that must stay in memory: reuse a variable whose address was taken
  (`i = 0x40; Save(&i, 4); for (i = 0; ...)`).
- When the original overwrites a dead pointer register with a new load (`mov esi, [esi+0x18]`), reassign the same
  variable (`e = (T *)e->m_18;`) instead of using a new one.
- Save-game loaders read small fields inline (`mov ecx,[eax+ebx]; add eax,4; mov [esi],eax`): use the
  `GAM_SAV_Rd(field, buf, pos)` template in `gam_ai.cpp`; larger reads call `GAM_SAV_Get`.
- Zero stores that copy one register (`mov edx,eax; mov ecx,eax`), or two adjacent globals cleared with a short-lived
  `xor eax,eax`, are a `memset(&v, 0, sizeof(v))` on the struct or array. Field-by-field `= 0` gives extra `xor`s or a
  cached zero register instead.
- A returned `c_Vector3` with a zero path: `eax` is loaded from the hidden return pointer in each path, so give each
  path its own local and its own `return`.
- A redundant null test on the same pointer (`p` tested, its member freed, `p` tested again) means the outer test is on
  the slot and the inner one on a local: `if (a[i]) { T *p = a[i]; p->Release(); if (p) HeapFree(..., p); a[i] = NULL; }`.
  Testing one variable twice lets the compiler fold the second test.
- `xor eax,eax; test n; jbe` followed by `rep stosd` and a later `buf[eax] = 0` is a fill loop the compiler turned
  into memset: write `for (k = 0; k < n; k++) buf[k] = ' '; buf[k] = 0;`, not `memset`.
- Several early `return 0`s: MSVC clones small epilogues or merges them all at the end. When the original keeps the first
  ones separate and shares one copy in the middle, write `goto fail;` for the shared ones and put the label inside the last
  test: `if (last) { fail: return 0; }`.
- Loop bound with `jb` against an end address (`cmp esi, &arr[64]; jb`) means the index is `unsigned`; `jl` means `int`.
- `sub ecx, 2; je` for a lone comparison is a one-case `switch`. The order of `case` bodies in the asm is the source order.
- A linked list walked with `prev`: `c = h->m_next; pp = &h->m_next; while (c) {...; pp = &c->m_next; c = *pp;}`.
- `mov eax,ebx; and eax,0xffff; je` / `shr eax,16; je` (value kept, then compared again) comes from an inline helper taking
  the masked value as a parameter; the direct expression becomes `test ebx,0xffff0000`.
- A plain `while (cond) {...}` produces the rotated loop that keeps the condition value in `eax`.
- A float parameter makes MSVC cache an import pointer in a callee-saved register instead of the parameter.
- Dead argument slots are reused for locals by the compiler itself – just declare a local.
- Script-message functions (`COM_EXCP_SetProc` / `SCR_ExecScript` / `SCR_GetExecError` / `COM_message`) form
  big families: `memset` of the message vs partial init is visible in the asm; once one matches, siblings
  usually match on the first try.
- GUI node classes: non-EH destructors derive from `c_GAM_refObj` (virtual dtor at 0x10001660),
  its constructor is `c_GAM_refObj(p)` at 0x100012f0; the vtable store is emitted automatically.

- `fld [mem]; fstp [dst]` for a plain float copy (instead of an integer `mov` pair) means the value went through an
  inline setter or getter with a `float` parameter or result: `void SetX(float v) { m_trs->x = v; m_flags |= 4; }`.
- Clamps that always store back are the ternary form: `a = a < 0xa0 ? a : 0xa0;`, not `if (a >= 0xa0) a = 0xa0;`.
- `jbe` first and the pointer copy (`mov ecx,eax`) after it, with one `add ecx,4` per element, is an index that starts at 0
  and is post-incremented: `int k = 0; for (i = 0; i < n; i++) { a = d[k++]; b = d[k++]; }`.
- `cmp ecx,eax; ja` with the call result on the right is `len > f()`; swap the operands of `==` to swap the `cmp` operands.
- An extra 12 bytes of frame plus an int copy after a call that returns a vector: declare first, assign later
  (`c_Vector3 p; p = o->GetPos();`), not an initialiser.
- One variable reused for several `fwrite(&i, ...)` calls or a later loop explains locals that share a stack slot.
- With `/Ob2` MSVC6 also inlines functions defined later in the same file: moving the callee below is not enough, use
  another file.
- A jump table whose last entries point at the epilogue is explicit `case 3: case 4: break;` next to a non-empty `default`.
- A variable that seems to be reloaded from an argument slot on one `switch` path is an uninitialised local sharing that slot:
  leave out the `default` assignment.
- `shr 12; inc; shl 12` kept as is needs two statements: `g = x >> 12; g = (g + 1) * 0x1000;`.
- `dec/je` or `sub/je` switch chains can have the cases in descending order in the source (2, 1, 0).
- Identical calls the original does not tail-merge may be different functions folded to one address: declare them under
  different names with the same address comment.
- `fld [mem]; fstp [esp]` for a plain float argument: `f(x + 0.0f)`, an inline getter, or a read through a pointer cast.
- `fabs(x)` compared as a dword: `(float)fabs(x) > 0.01f`.
- Loop with the call at the top, `jl out` and `jmp top` (not rotated): `do { k = f(); if (k < 0) continue; ... } while (k >= 0);`.
- Far `je fail` with the fail block at the end: `int ok = 1; if (c) ok = Test(); if (ok) {...} else {...}`.
- `cmp; jbe` then `jne` on the same flags: `if (n > i) ... else if (n == i && ...)` with the same operand order.
- `push 1; jmp; push 0; call` is an if/else with two calls; the ternary gives `sbb`/`sete`.
- Rotated scratch registers after a length check: put the pointer argument in a local first
  (`void *t = n->m_4->m_5c; if (fread(t, ...))`).
- `and reg,8; test al,al`: constant on the left, `if (0 != (x & 8))`.
- In a dialog proc, `break` to the shared `return 0` instead of `return 0` in the case swaps `pop esi` / `xor eax,eax`.
- Matrix position getter: clear and return the result local itself (`if (!m) { memset(&v, 0, sizeof v); return v; }`);
  a second zero local swaps two registers.
- `fld st(0); fadd [x]` can come from an embedded assignment, `c.x += (d = h * 0.05f);`.
- `test ecx,ecx; jl` on a computed index: an inline `GetIdx()` returning -1 when out of range, then `if (k >= 0)`.
- An int copy of a float global used after a call is a local: `float a = g; ... a - f()`.
- `compare.py` masks every relocated operand: a wrong float, string, global or callee still says MATCH.
  Run `tools/checkrefs.py game` as well; it must end with `0 wrong`.
- Commutative operands and chained stores (`a + b`, `a = b = 0`): the bytes are equal either way, checkrefs tells the order. Swap them in the source.
- Global reloaded after a char write or `strcpy`: count and array are members of one global struct, not separate externs.
- `lea ebp,[i*8]` with a dead `add ebp,base`: a struct copy, `T s = arr[i];`.
- Unrotated inner loop ending in `jmp top`: a label and `goto again`, or an inline `Count()`/`Find()` with a constant argument.
- `fmul a; fmul b` that gets folded: put the first product in a local or an inline helper.
- `add ecx,eax; mov [ecx],edx` in a buffer append: an inline `Append(const void *, len)` called with 4.
- Result lives in the argument slot: reassign the parameter (`a = New(a)`).
- Vector operators: `c_Vector3 r; r.x = ...; r.y = ...; r.z = ...; return r;`, not `return c_Vector3(...)`; second operand of `+`
  by value, of `-` by const ref.
- `fld z; fld y; fld x` before a length: an inline `Len(float x, float y, float z)`.
- `mov [mem], 0` as an immediate while a zero register is live: the field is a `float`.
- `sete; dec; and 0x64` is `x != 7 ? 100 : 0`; `x == 7 ? 0 : 100` gives `sub/neg/sbb`.
- `lea edi,[eax+1]` as a loop bound: `n = f(); i < n + 1`.
- Stack locals are placed by reference density, not declaration order: a separate `for (unsigned int j...)` per loop instead of one
  reused index fixes slot swaps. Only the frame size wrong: a wrong buffer size (260, not 256).
- `x = c ? f() : 0` stores in both branches; an inline helper `if (!c) return 0; return f();` gives one shared store.
- `int size = n * sizeof(T)` in a local keeps the product across the `HeapAlloc` call.
- Constants inside an inline helper are not shared with the caller's; float locals stop folding of `rand() * K * 8.0f`.
- Literal zeros stored through a counter's register: set `n = 0` before those stores.
- Unwanted strength reduction: index as `buf[i + k]` and do `i += k` last.
- Two equal-sized stack buffers swapped: declare them as one `k[2][64]`.
- Clamp: `a = g; if (a > 1) a = 1; a *= k;`, not an inline ternary. An unsigned switch type gives `cmp; ja` instead of a jump table.
- Only one of several calls inlined: an inline copy under another name for that call, the extern for the others.
- String copy into a new buffer: `l = strlen(s) + 1; p = Alloc(l); memcpy(p, s, l)` can match where `strcpy` does not.
- Separate pushes per branch: write the call out in both if/else branches instead of passing `cond ? 0 : X`.
- Values computed from out-params: fresh float locals, do not reuse the out-param variables.
- Push order around `SendMessage`: load `HWND list = GetDlgItem(...)` into a local first.
- Moving a counter's initialisation next to its use fixes registers and spills.
- Switch compare tree off: list the empty `case X: break;` and add `default: return 0;`. `mov; dec; jne` is `switch (m) { case 1: }`.
- Duplicated epilogues: `if (!f()) return 0; return 1;` instead of `return f() != 0`.
- Only register or scheduling differences left: `tools/permute.py` tries statement orders and marked source alternatives.
- Compiler flags are settled: `tools/flagtest.py` compiled every stub with 13 other sets (28 Dec 2026) and none fits another library.
  Closer with `/Ob1` means that ours inlines a callee which the original calls: `#pragma auto_inline(off)` around that callee.
- `x = (a * k);` and `x = a * k;` schedule a float store differently (GAM_SetUserCamera).
- `tools/checkconst.py` lists stubs whose float constants or strings differ from the original. `0.05f * 0.05f` is not `0.0025f`, and
  a product of two original constants means that the compiler folded ours: split the expression. The rest are real mistakes.
- Operand order of `a * k1 + b * k2`: name the products first (`float x = a * k1; float y = b * k2; x + y`), then try both orders.
- `logs.dll` does not auto-inline (it behaves like /Ob1, `game.dll` like /Ob2): inlined callees need a `static inline` copy
  next to a thin exported wrapper.
- `add esp` flushed before every call to one callee: it is variadic (`void Trace(char *fmt, ...)`), even when empty.
- `rep movsd` straight into an argument slot: an inline copy constructor doing `memcpy(this, &a, sizeof)`.
  `rep movsd` of a local onto itself: `T r = InlineFnReturningT();`.
- `cmp [ecx],0` before `mov al,[ecx]` in a string loop: indexed `for (i = 0; s[i]; i++)`.
- Parallel arrays zeroed in one loop only stay one loop when they are members of one global struct.
- esi/edi swap: assign the comparison (`a = f() == 1.0f`), or reassign the result (`r = -2; return r`).
- Write call + unlock + `return 1` out in every branch; the compiler merges the tails like the original.
- An extra reload of `g[i]` after a null test: the rest was an inline helper called with both the pointer and the index.
- `sub 3; je; dec; je` to one block: separate `case 3:` and `case 4:` with identical bodies.
- A found block placed after the not-found return: put the found code and its `return` inside the loop, no `break`.
- `T *r = &g.m_rec[i];` as a local fixes the induction base; two null tests of one pointer: an inline `Has()` then an inline method.
- Wrong frame size: move info structs to function scope, or an out pointer into the block that uses it.
- `HeapAlloc(h, 0, n * 4 + 4)` written directly keeps `lea ecx,[eax*4+4]`; an inline `Alloc(size)` does not.
- `fld b; fmul a` in a matrix product: an inline `float &operator()(i, j)`.
- Only some calls of a helper inlined: a `__forceinline` copy for those, the extern for the rest.
- An `extern int` cast `(short)g` at each use, when the original loads a `short` global as a dword.
- `short` return: write the body in the function; `return inlineFn()` gives the `eax` forms.
- `float v = p->m` as fld/fstp instead of an integer mov: pass it through `inline float F(float f) { return f; }`.
- fld order in float sums: pass the vector by value or by pointer, or use a local alias pointer; reordering terms rarely helps.
  `y = a * c; y += b * s;` forces the product order; `float a = i * K1; x = a * K2;` keeps two fmuls.
- `v++, i++` or `i++, v++` in the `for` increment decides the order of the `add` / `inc` pair.
- `if (--t->refs == 0)` or `t->refs--; if (!t->refs)`: flips operand order in an inlined destructor loop.
- `T *p = new T; g = p; if (!p)` keeps the null test after the join; `g = new T; if (!g)` jumps past it.
- List linking inside the constructor: the failed-`new` path skips it.
- Peeled list search: `if (r) { if (r->x == k) return it; for (r = r->next; r; r = r->next) ... }`.
- `if (s) return s; return world;` in an inline getter keeps the caller's second null test; so does an inline callee testing it again.
- `x < 0 ? -6 : 0` gives `setge; dec; and`; `x >= 0 ? 0 : -6` gives `setl; dec; and; add`.
- Frame a few dwords too large: one variable for several short reads. Second half of a function equals another export: an inline copy of it.
- Allocation wrappers: `HeapAlloc` directly, an inline `Alloc(size)` and a macro all give different scratch registers; try all three.
- `(float)fabs(x)` before comparing with a constant gives `fcomp dword` instead of `qword`.
- A whole library a few swapped instructions off everywhere: try it without `/G6`. Speex and the GameSpy SDK in `logs.dll`
  (0x1013e580 and up) were built that way; such files are named `*_gb_*` and `tools/build.ps1` drops the flag for them.
- An error return placed at the function's end: wrap the body in `if (ok) { ... } return err;`.
- Byte loads merged into one word load: write the code in place instead of in an inline helper.

### Inline assembly

- Any `__asm` in a function (or in a `__forceinline` helper inlined into it) gives it the `ebp` frame and memory homes
  for the locals that the block names. An `ebp` frame in an optimised function is the first sign of it.
- `lodsb`, `stosb`, `loop`, `std`, `repne scasb` into a stack slot, `mul` with a C local as the operand, or a value stored
  and read back at once are never compiler output: write that part in `__asm`.
- The memory and string helpers of the engine are in `include/asmmem.h` (`AsmStrLen`, `AsmMemFill`, ...), the hand-made
  varargs copy in `include/fmtargs.h` (`FMT_SPRINTF`).
- A constant argument of an inlined asm helper is propagated into the block (`mov ecx, 8`); copy the parameter to a local
  inside the helper when the original reads it from a slot.
- `size`, `even`, `offset`, `ptr`, `type` and `length` are reserved inside `__asm`: rename a C local that has such a name.
- MSVC6 writes `st(0)`, not `st`. `_emit` works, also for the half instruction that swallows the next one.
- A C statement next to a loop can be asm as well: in unoptimised code `mov eax, step; add ptr, eax` is not `ptr += step`.
- In a function with `#pragma optimize("", off)` the stack slot of a local depends on its name.
- Whether VC6 merges identical exits can change with the function that stands before it in the file (`0x10008470`).

### Further patterns

- `add esp` not flushed before a variadic callee (`sprintf`): the C source had no prototype; call it through a non-variadic cast.
- Jump table missing because empty cases were dropped: `return` instead of `break` in them.
- Inline `isspace` that reads `__mb_cur_max`: C++ lacks the C macro, so define `(MB_CUR_MAX > 1 ? _isctype(c, _SPACE) : _pctype[c] & _SPACE)`.
- Shared `return 1` in the middle of an if chain: `if (t == 0) goto ok; ... if (t == 2) { ok: return 1; }`.
- Calls to logs.dll's own exports from inside logs.dll are declared without `dllimport`, or they compile as indirect calls.
- Double zero store with the jump past both: `if (p) { BES_FREE(p); p = 0; }`. Dword `fcomp`: `(float)fabs(x) < 0.2f` (qword without the cast).
- `x=0; y=0; z=0;` stores ascending, `x=y=z=0` stores z first.
- Constants loaded into registers before a run of stores: one local object pointer plus inline setters taking the constants as parameters.
- libjpeg in logs.dll (0x1005xxxx-0x1006xxxx) is IJG 6a: no `client_data` in cinfo, UINT16 is `unsigned int`, only JDCT_ISLOW; LOCAL functions need `static inline`.
- RSA code at 0x100ee000-0x100f0c10 is Crypto++ 1.x on top of PGP mpilib (16-bit SecBlock). Crypto++ 2.3 (new Integer class) and 5.0 are too new.
- List search: if nothing re-tests the pointer after the `_stricmp` loop, nest the follow-up inside the `if` and return there; if `test p,p` follows, `break` plus `if (!p)`.
- `jbe` after `test` on an unsigned means `if (n > 0)`. Float min/max with int `mov` instead of fld/fstp: if/else assignments, not nested `?:`.
- `[base+idx]` operand order: index through a reference (`T *&q = e->m_arr; q[j]`). `test reg,reg` kept after `add reg,4` in save functions: `size += n` in both arms of `if (p)`.
- An early `return` block that stays in place after `if (a || b)`: put the test in a `static __forceinline bool Bad(x)`.
- A global used by one translation unit only is `static` in the original; VC6 then drops repeated null tests (script list 0x110a15cc).
- `(pos & 0xffffffff00000000) + lo` gives `xor eax,eax; add; adc`, while `(u64)hi << 32` calls a 64-bit helper.
- One reused length variable (`l = 4; memcpy(p, &x, l); pos += l; l = n * 4; ...`) keeps `add 4` separate. `((unsigned int)p[i] & 0xff)` on a char keeps the redundant `and`.
- Script functions: game.dll registers them in 0x101c0500 (`push fn; push "SC_Name(argtypes)ret"; push ctx; call SCR_EnableFnToScript`), so their names and argument types are the original ones. Use them, do not invent.
- Structures that scripts pass to `SC_*` functions are in `src/game/sc_types.h` (original names and layout); include it after `c_Vector3`.
- Array append as an inline member that returns the new element fixes the registers after `rep stosd`; `T *h = &arr[i];` at the top of a loop body gives the hoisted `lea`.
- Right or nearly right frame size but wrong slots: map original to own stack slots on the aligned instructions, then move vectors between function and block scope (GAM_MISS_NetCame went from 24 % to 99.8 %).
- A spilled outer counter or pointer can mean that the inner loop reuses the same variable. `not ecx; test ch,20h` is `(~flags & 0x2000)`.
- Weapon definitions (`w_*` commands, parser WEAP_CompileFile): record in `src/game/gam_weapdef.h`.
- Switches: writing each `case x: break;` separately changes the pivot of the compare tree; `case N: r = 0; break;` keeps the case in the jump table. Block-local variables stop tail merging, function-scope ones allow it.
- An inline that takes a class by value is not inlined when its argument contains another inline call: take `const T &`. An empty default constructor in c_Vector3/c_Matrix avoids an extra copy.
- A frame that is only too small usually means a wrong buffer size (`text[260]`, not 256). HeapAlloc as a macro with `n*4` keeps `lea [eax*4]`, an inline Alloc gives `shl`. `if (x != N) return 0; return N;` gives `neg/sbb/and`.
- Physics engine (logs.dll 0x100a7000-0x100dd000): classes and an address overview are in `src/logs/log_phs.h`; use it in every file of that range.
- Matrix copies: `const M &m = Get(); M inv; inv = F(m);`, `M m; m = Ref();` and `M m = Get();` give different frame sizes and fld orders: try all three.
- A static array whose class has an empty inline destructor gives the guard byte plus `atexit(ret)`. `int k = 0; int n = 0; for (; k < i; k++)` fixes the order of two `xor`s.
- An inline called through the field (`o->m_cell->Unlink(o)`), not through the equal local, gives `cmp [eax]; mov ebp,eax`.
- `__try/__except(1)` in plain C is reproduced by MSVC6, so an `fs:[0]` frame alone is no reason to skip (its filter and handler are separate rows in functions.csv). In such a function the slot order of the outer locals depends on the variable NAMES: compile a dummy with candidate names, read the order from /FAs, rename.
- An extra `mov [ebp-x], reg` that is never read back is the result of an inline getter (`GetId() == id`) or an inline's parameter.
- `*p = GetViewPos(a)` in a small void inline shares the vector temporary. `if (l > 0.0f) Scale(1.0f / l);` gives the memory-based Normalize.
- Point times matrix: the fld order changes with `const T &v`, a local alias `const T *v = &vv` or by value, and even with unrelated locals of the caller. `0 != (f & 2)` gives `and; test dl,dl`; `for (i = 0, k = -1; ...)` fixes xor/or order.
- Which variable gets spilled: declare a pointer after the box copies, test a member mask directly instead of through a local. A local moved out of an inner `if` lets two by-value struct results share a slot.
- `T a[1]` of a struct with a class-array member gives the `??_H` constructor call.
- Last resort for the fld order of inlined float sums: unused locals (`int a0 = o->m_n; int a0b = a0;`) in the surrounding blocks change the order without generating code (matched 0x100b9500). Try a grid of 0-4 pairs per block with permute.py. Term order in the source and variable names have no effect there.
- `game.dll` and `logs.dll` were built with `/GX`: a C++ `fs:[0]` frame comes from `new X(...)` with a constructor that may throw or from locals with destructors; write the plain C++ and the frame appears.
- A frame in ours that the original lacks: declare the constructor or callee `throw()` (in the original it was defined earlier in the same file).
- Static array with `atexit(ret)` but no `??_L`/`??_M`: the array sits in a struct with an empty destructor (`struct S { c_Vector3 v[20]; ~S() {} };`).
- `while (1) { if (!(o = next)) break; ... }` keeps the loop test at the top; `while (next)` and `for (;;)` get rotated.
- `__forceinline` helpers get past the inline budget in very large functions; the budget also decides whether an empty constructor is called.
- Euler matrix (`LOG_10006b60`, `LOG_100087b0` and inline copies): assign `m[0]`..`m[15]` in natural order with the zeros in place, products as `-nz * cy * sx` and `-nx * cy * sy`.
- One float reused for several purposes (friction, length, time) can fix the frame of a big function; a single `return res` at the end keeps `res` in memory.
- `r / F(x)` with an identity inline gives `fdivr`; `inline void Assign(c_Vector3 *a, c_Vector3 b)` loads all three words before storing.
- `/GX` frames: a state set before the constructor body means members with destructors (one state each). `return Add(T(a))` with `const T &` passes the constructor's `eax`.
- `n > 0` on an unsigned gives `jbe`, plain `n` gives `je`; `delete p` and `operator delete(p)` pick different registers. `{ char alloc; T *first, *last, *end; }` with `delete first` in the destructor is the STL `vector`.
- A loop counter that becomes a countdown in ours but not in the original: declare the index parameter of the called (virtual) method `unsigned short`. `for (k = 1; k < 4; k++) f(&t[k - 1], &t[k])` decides which pointer is kept.
- `mov eax,[g]; dec eax; jne` is `switch (g) { case 1: }`. A store at the end of every switch branch is the assignment repeated in each case. Two separate `push ""` come from an inline getter returning 0 and `if (!s) Set(""); else Set(s);`.
- `fstp` to a global after `add esp,4` and the pops: an inline setter taking a `float`.
- `cmp eax, ebx` against a zero register where ours has `test eax, eax`: store the call result in a local first (`res = F(); if (res)`).
- Size rounding `shr; inc; shl` is `(n / 0x1000000 + 1) * 0x1000000`; the version with shifts folds to `and; add`. `new T[n + 1]` with a non-inline constructor and destructor gives the vector iterator calls of the array Grow functions.
- A destructor of the original without vtable stores is the implicit one: do not define it, annotate it with the definition inside `#if 0` (see log_sw50_4.cpp). A second constructor overload that is only declared reproduces mixed inline and called member constructors.
- mpilib helpers: `short p = *(int *)&global_precision;` gives `mov eax,[g]; mov si,ax`. No unwind state before a call inside a constructor: the callee is `throw()` or the call is part of a member's constructor.
- An unexplained value kept on the stack is often an earlier variable reused for something else (`num` of buttons, later a height; `&got`): merge the two variables. Large frames of switch-local variables shrink with one struct at function scope.
- `cmp eax, esi` (zero register) after a call used as a condition: a nested `?:` in an inline, `(f & 2) ? 0 : (f & 4) ? 1 : p ? p->F() : 0`; the `&&`/`||` form gives `test eax, eax`.
- `(float)(m * 3.0f) / (d * 12.566371f)` keeps the two `fmul` when `d` was just set to a constant; without the cast they are folded.
- Very large float functions: write several equivalent helpers (`Mul`/`Dot`/`Len`/`Add`/`Sub` with by-value, `const &` and member forms) and choose one per call site by the aligned diff; greedy search over the call sites gains 1-4 points per function (MoveObj, TurnObj and the impact reached 93-95 % aligned this way).
- Style `Set(int id, ...)` switches match when the cases stand in the order of the original blocks. A message handler that reuses its return variable for data (`res = n; ... return res`) keeps the original's register.
- Interface pages: copy a pair field by field through an `int` for `eax` reuse; `T *&g = m_ptr` flips the index operand order; set scalar `rcInit` fields before the rect copy; the case order of a switch sets the EH state numbers; name float products (`float k = a * b;`) or MSVC folds the constants. Extra declarations in a prelude can break a match (0x1010bad0), so do not unify the preludes of gam_sw54_*.
- Copying an object that owns a buffer (list cell with a string): check that ours calls the original's deep copy and not a bitwise one, or the buffer is freed twice.
- Asm signatures worth searching for: `mov edx,p; xor eax,eax; dec edx; inc edx; cmp [edx],al; jne` (strlen), `add edx,4; cmp [edx],eax; jne; sub edx,first; shr edx,2` (first free slot), `mov eax,a; mov ebx,b; mov b,eax; mov a,ebx` (pointer swap), `mov ecx,[n]; shr ecx,2; rep movsd` (line copy). An `ebp` frame where ours has none is the first hint.
- A call missing in ours: often a function static with constructor or destructor (`_atexit`, vector constructor iterator); wrap the array in a struct with an empty destructor.
- An extra call to a small helper in ours: the original inlined it, make it `__forceinline`; the opposite (a call only in the original): `#pragma auto_inline(off)` around its definition.
- Do not keep a variant only because it scores higher: run `tools/emutest.py` on it, an invented `case` can score better and behave wrongly.
- `(float)(x * A) * B` keeps two `fmul` with dword constants; `x * A * B` is folded into one.
- `cmp; jge out; ...; jmp top` (a loop that is not rotated) is `while (1) { if (a >= b) break; ... if (c) break; }`, also inside an inline helper.
- `xor eax, eax; push eax` in one arm and a duplicated call is `F(p ? p->m : 0)`, not two calls.
- A clamp placed after the end of the function: `if (n <= 16) g = n; else g = n = 16;`.
- `mov eax, [msg]; and eax, 0xffff; sub eax, 2` is `switch (LOWORD(wp))` with one case; `jb` instead of `jl` at the loop end is an unsigned counter or pointer.
- `fld; fstp` of a float member that ours copies through `eax`: an inline setter with a `float` parameter. A `mov eax, reg` just before `ret`: the function returns its argument, not `void`.
- `k = 1.0f` in one branch and one product after the branches gives `fld 1.0; fmul x` in the duplicated tail.
- Do not put a new helper between an annotation and its function; `compare.py` then looks for the helper.
- A member changed in both arms of an `if` where the registers differ: read it into a local, change the local, store it once after the `if` (`f = p->m; if (on) f &= ~x; else f |= x; p->m = f;`).
- An inlined `Free()`/`Release()` that tests the member twice in the original: index the array each time (`m_e[i].m_nod`, `m_e[i].Free()`) instead of keeping a pointer to the element.
- A one register difference in a small message handler: move the `return 1` out of the inner `if` to the end of the `case`, or let all cases `break` to one `return` at the end.
- Loop variables that share stack slots between the format branches: `int x, y, off; switch (fmt) { case A: ... case B: ... }` with the locals declared before the `switch`; separate `if` blocks with their own locals do not share them.
- Three equal byte stores or a three byte copy: `memcpy(dst, src, 3)` gives the word plus byte moves.
- The same block written twice in the original, each with its own constant: one `static __forceinline` helper called twice, with the flags passed as an argument and masked inside.
- A pointer argument stored in a typed local at the top (`const T *src = (const T *)b`) changes the registers of the whole function; cast at the place of use when the original reloads the argument.

## Recipes by symptom

Each of these turned at least one stubbed function into a match (address of an example in brackets). Start with the
symptom that the diff shows.

**One register differs, the code is otherwise the same**

- The member is loaded twice in the original: keep the owner in a local and write the member twice
  (`pl = l->m_10[j]; if (pl->m_678) pl->m_678->m_318.Add(...)`), not the member itself (0x100c8860).
- The original loads a global before the compare: `T *p = g_x; if (m_4 == p && p->F())` (0x101ca6a0).
- A result compared as `short` or `char`: store it in a local of that type first (`short ammo = GetAmmo(..)`, 0x101ca6a0).
- A struct copy that takes the wrong scratch register: assign through a pointer to the target
  (`s_GAM_v2 *q = &m_p; *q = m_c;`, 0x1011aec0), or copy the members one by one (0x100e8a70).
- An `int` passed where the callee takes a `float` (`*(int *)&f`): correct the prototype and pass the float; the stack
  slots and the `fstp` order then follow (0x1004f420).
- A pointer kept in a local for one use (`T *home = &m_d0`): write `&m_d0` at each use. The opposite also occurs: a member
  array used in a whole function through one local (`c_Vector3 *v = m_v`, 0x1004da70). Try both.

- Flag tests go through a masked copy of the register: `if (0 != (fl & 0x10))`, not `if (fl & 0x10)`, in every test of
  the function (0x100c3cc0).
- A length used several times: copy it into a local in a small block of its own (`{ uint n = len; if (n <= m_0c) ... }`,
  0x100f0900).
- `path + len` is computed again each time: keep the address, or the index `n + len`, in a local (0x1001ca40).
- Stack slots or registers differ and the logic is right: move a declaration to the top of the function (0x100ea6e0), or
  use one variable for two purposes (0x1009b380).

**Loads and stores in another order**

- `m_left -= dt; m_age += dt;` and later uses of the members beat copies in float locals (0x1017b960).
- Whole struct first, then the arithmetic: `len = dir->Length(); v = *dir; v.x /= len;` (0x100d60f0).
- The order of the stores is the order of the statements: move a constant store (`msg.m_01 = 0`) down until it fits
  (0x101633a0), and a struct store below the scalar resets (0x101b5540).
- A value that goes through `eax` or the FPU although a plain copy would do: a small getter inlined with
  `__forceinline` (0x101d4490).

- A constant 0 is kept in a register where the original stores an immediate: store it as a float,
  `*(float *)&x = 0.0f` (0x101aaa10). Check whether the field is a float in the first place.
- `memset` of a small struct against separate stores: set every field to 0 (0x100d1cf0).
- A string built letter by letter on the stack: assign the letters in exactly the order of the original (0x101297e0).

**Branches and exits**

- One exit in the original, several in ours: a single `return` after the `switch` or `if/else` (0x1004fc70, 0x101633a0,
  0x10020e00). An early `return` in ours is often an `else` in the original.
- `c ? 1 : 0` against two separate stores: `if (a) x = 1; else x = 0;` (0x100747c0); a value chosen for a call argument
  the same way, into a local, with the compare operands swapped (0x101177b0).
- The end of a nested condition is shared: `goto yes; ... if (!x) yes: return 1; no: return 0;` (0x101ca6a0).
- A choice between two message texts: two complete calls, one in each arm, not `cond ? "a" : "b"` (0x100dd590).
- `xor` between a comparison and a flag: ``(c == '`') ^ flag``, not `!=` (0x100dd590).

- `if (a && b)` against two nested `if`s: the same jumps, but other registers around them (0x1001e9b0).

**Loops**

- The original steps a pointer that points into the middle of the element (`[esi-10]`, `[esi-0c]`): the source used a
  pointer to the tested field and `do ... while` (0x101a8e10, 0x100888a0). Check first that indexing cannot do it.
- `while (n) { ...; ++p; --n; }` with the parameters themselves as counters (0x101abf90).
- A search loop whose hit is handled after the loop: `while (strcmp(..) != 0) { if (last) return -1; i++; }` and then the
  hit (0x100f12c0).
- The loop bound is compared through a register: get the count from a `__forceinline` helper (0x10024a00, 0x1001b5c0).

**Array helpers of the engine**

- Remove an element: `if (i < count) { copy down; count--; clear the last }` as one inline member (0x1001b5c0).
- An accessor that checks the index (`Get(i)`) is used at every place, also where ours reads `m_08[i]` (0x100ea9b0).

### Found in the latest 139 matches

- **A register is pushed only inside one branch** (the original saves ebx/ebp/edi late): the body of that
  branch was an inlined helper. Move it to a `static __forceinline` function (`ED_MatchEnt`, `EdCmd`).
- **The same compare appears twice, or a value is tested again right away:** several places used one shared
  compare helper returning -1/0/1 (`TreeCmp` in `GAM_TreeMerge`).
- **Our function is a loop but the source was not:** a call to itself as the last statement becomes a jump to
  the top. Write the plain recursive call (`c_LogUnwrap::M_1004e7f0`).
- **A helper we call is too tidy:** if the original reloads members or orders the stores differently, write the
  helper's body out in place (the three `EntryAdd` functions, `Save`, list fills).
- **Vector loads in another order:** try passing or copying the vector by value (`c_Vector3 d = *dir;`), or the
  reverse, a `const &` parameter. For a dot product write the sum in the order of the original's fmuls.
- **fmul operands swapped in a matrix product:** write the three loops out and load one factor into a local first.
- **Fields zeroed as a block:** `memset(&first, 0, 12)`, also over globals that lie in a row (they were one
  struct). The reverse, single stores, is just as common.
- **A store moves past a load:** take the member's address first (`int *p = &m_f8; *p = 0;`); one such pointer is
  usually enough. Two equal stores can also be swapped in the source.
- **Pointer local or full expression:** `g_arr[i].m_x` written out every time against `T *e = &g_arr[i]`.
- **Every switch case stores the result and returns:** the original set a local, broke out, and stored once
  after the switch (`NSP_Server_PutMessage`).
- **A default assigned at the declaration:** assign it in the else branches instead (`float v;` ... `else v = 1.0f;`).
  Likewise one shared statement after the branches may have been written in each branch, and the reverse.
- **Success and failure blocks in the wrong order:** negate the test and return early (`if (!ok) { ...; return 0; }`).
- **Loop end compares a register the original reloads:** `n = t->m_n;` before the loop and again at its end.
- **Arguments are read one stack slot off:** a parameter is missing (`GUI_ListFree(q, del, wait)`).
- **Float constants kept as 4 bytes:** cast before multiplying, `(float)t * 100.0f`, not `(float)(t * 100.0f)`.
- **One fstp/fld pair too few or too many:** move the float's declaration above or below the store next to it.
- `int` against `unsigned int` for loop counters is worth one try whenever only the jump kind differs.

## Checking a proposed rewrite

- A higher score is not proof. `tools/emutest.py` must not report DIFF, and the diff has to be read as well: rewrites
  that scored better dropped calls or inverted a condition (0x1001dc70, 0x10139500).
- Some rows of `functions.csv` end too early: the code after an `__except` or `catch` handler is outside the row
  (0x1001dc70 goes on at 0x1001dd50, 0x10139500 at 0x101395aa). The score of such a function covers its first part only
  and emutest reports DIFF for correct code. Disassemble the jump targets and compare by hand.
- After a match, simplify: put back the shorter spelling piece by piece as long as the bytes stay the same. In 0x1011aec0
  an inline that had been written out by hand turned out to need one extra pointer.
- A few per cent more for an unnatural spelling (64-bit values handled in halves, casts through `char *`) is not worth it.
- Short rounds work best: one idea, compile, read the new diff, go on. Several matches came after ten or more attempts
  that changed nothing.

- A low score can mislead: one wrong detail moves the registers of the whole function. 0x100d1cf0 went from 52 % to a match
  with one change, so functions at 50-80 % are worth a try.
- Check the match with the whole file compiled. A function can match alone and still get other registers behind the rest of
  its file (0x10100310, 0x1002cd70); `autopermute.py --apply` rejects such results.
- Compare the calls with the original. One rewrite of 0x10169e70 scored better only because it sent the same message three
  times.

## Known unsolved patterns (stubbed)

The full list is the `// STUB:` comments in `src/` (`grep -rn "STUB:" src`). Recurring causes:

- eax/ecx swap in the `c_GAM_apiNode` accessor family (0x1001e6xx).
- Register swaps from MSVC's allocator (ebx/ebp, esi/edi) that no statement reorder fixed.

## How the compiler decides (stack slots, operand order, inlining)

Rules worked out by the [mafia-re](https://github.com/Marvisak/mafia-re) project on a slightly newer build of the same code generator
(13.00.9044, ours is 12.00.8966), so take them as strong hints and check the result.

- **Stack slots of scalars:** a variable's weight is the number of its memory references. Heavier ones get a slot first; a variable shares
  a free slot when their lifetimes do not overlap. So to move a scalar, change how often it is read from memory or where it dies: read a
  member twice instead of keeping it in a local (or the reverse), reuse one variable, or end its life earlier with a block.
- **Frames over 128 bytes** are sorted: slots with more references lie lower, arrays and big structs lie above the scalars.
  Smaller frames keep the order in which the slots were made.
- **The rule does not hold for small structs** such as `c_Vector3` (checked on five of our functions): for those the order comes from
  declarations and from inlined helpers returning by value.
- **Swapped operands** (`fld a; fmul b` against `fld b; fmul a`, the same with `add`): the order comes from the variables' internal numbers,
  not from the order in the source. Numbers go up with the first appearance, and every inlined call takes some. What changes them:
  declaring or first using a variable elsewhere, a getter by value instead of by reference, one inline call more or less before the spot.
- **Two loads in swapped order** and everything else equal: again only the numbering. Move the first use of one of them.
- **Inlining** goes call by call against a budget: twice the size of the calling function, at least 1000. Later calls in a long function
  stay calls when it is used up, and past a fixed total only `__forceinline` helpers go in. If the original calls a small helper near the
  end that ours inlines, our function is too small before it (a helper written out by hand, or a missing one); the reverse means too big.
