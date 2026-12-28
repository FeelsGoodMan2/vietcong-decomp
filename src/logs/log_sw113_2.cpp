// logs.dll: string helpers that are inline assembly in the original (number parser, compare, wildcard match).
#include <string.h>
#include "asmmem.h"

// 0x10130830: decimal string with '.' or ',' and optional '-' to float; 0 on success, 5 on a bad character.
// FUNCTION: LOGS 0x10130830
int LOG_10130830(float *dest, char *s)
{
    int neg = 0, tmp, res;
    float val;
    __asm {
        xor eax, eax
        xor ebx, ebx
        mov ecx, 10
        mov edi, s
        cmp byte ptr [edi], '-'
        jne digits
        inc edi
        mov neg, 1
    digits:
        mov bl, [edi]
        cmp bl, '.'
        je point
        cmp bl, ','
        je point
        or ebx, ebx
        je whole
        mul ecx
        sub bl, '0'
        jb bad
        cmp bl, 9
        ja bad
        add eax, ebx
        inc edi
        jmp digits
    point:
        mov tmp, eax
        fild tmp
        fstp val
        mov esi, 1
        xor eax, eax
        inc edi
    fraction:
        mov bl, [edi]
        or ebx, ebx
        je last
        mul ecx
        xchg esi, eax
        mul ecx
        xchg esi, eax
        sub bl, '0'
        jb bad
        cmp bl, 9
        ja bad
        add eax, ebx
        inc edi
        jmp fraction
    bad:
        mov eax, 5
        jmp done
    whole:
        mov tmp, eax
        fild tmp
        fstp val
        jmp store
    last:
        or eax, eax
        je store
        mov tmp, eax
        fild tmp
        mov tmp, esi
        fild tmp
        fdivp st(1), st(0)
        fld val
        faddp st(1), st(0)
        fstp val
    store:
        mov eax, val
        test neg, 1
        je positive
        or eax, 0x80000000
    positive:
        mov edi, dest
        mov [edi], eax
        mov eax, 0
    done:
        mov res, eax
    }
    return res;
}

// FUNCTION: LOGS 0x1012f010
int LOG_1012f010(char *a, char *b)
{
    int r;
    __asm {
        mov edi, a
        xor ebx, ebx
        or edi, edi
        je len2
        mov ecx, -1
        xor eax, eax
        repne scasb
        mov ebx, -2
        sub ebx, ecx
    len2:
        mov edi, b
        xor edx, edx
        or edi, edi
        je compare
        mov ecx, -1
        xor eax, eax
        repne scasb
        mov edx, -2
        sub edx, ecx
    compare:
        mov ecx, edx
        cmp ecx, ebx
        jne differ
        or ecx, ecx
        je equal
    differ:
        jb shorter
        mov ecx, ebx
    shorter:
        or edx, edx
        je greater
        or ebx, ebx
        je less
        mov edi, a
        mov esi, b
        repe cmpsb
        mov al, [edi - 1]
        cmp al, [esi - 1]
        ja greater
        jb less
        cmp ebx, edx
        ja greater
        je equal
    less:
        mov r, -1
        jmp done
    greater:
        mov r, 1
        jmp done
    equal:
        mov r, 0
    done:
    }
    return r;
}

static __forceinline unsigned int StrCopyLen(char *d, const char *s)
{
    unsigned int n = 0;
    __asm {
        mov edi, d
        or edi, edi
        je done
        mov ebx, edi
        mov esi, s
        or esi, esi
        jne next
        mov byte ptr [edi], 0
        jmp done
    next:
        mov al, [esi]
        mov [edi], al
        inc esi
        inc edi
        or al, al
        jne next
        sub edi, ebx
        dec edi
        mov n, edi
    done:
    }
    return n;
}

// 0x1012f5e0: does the file name match the mask ('*', '?'), both including the directory part.
// FUNCTION: LOGS 0x1012f5e0
int LOG_1012f5e0(char *name, char *mask)
{
    int star = 0;
    char m[260];
    char n[260];
    char ndir[260];
    char mdir[260];
    unsigned int ml = StrCopyLen(m, mask);
    unsigned int nl = StrCopyLen(n, name);
    if (ml > nl + 2)
        return 0;
    AsmStrUpper(m);
    AsmStrUpper(n);
    AsmStrDir(mdir, m);
    AsmStrDir(ndir, n);
    if (AsmStrCmp(mdir, ndir))
        return 0;
    unsigned int i = 0;
    unsigned int j = 0;
    for (; i < ml; i++) {
        if (j >= nl)
            break;
        char c = m[i];
        if (c != '*') {
            if (c != '?' && c != n[j])
                return 0;
            j++;
        } else {
            if (!star) {
                j = nl;
                while (j > 0) {
                    j--;
                    if (n[j] == '.')
                        break;
                }
                if (!j)
                    j = nl;
                star = 1;
            } else {
                j = nl;
            }
        }
    }
    if (j < nl)
        return 0;
    if (i < ml && (m[i] != '.' || m[i + 1] != '*'))
        return 0;
    return 1;
}
