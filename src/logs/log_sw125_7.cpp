// logs.dll: the engine's own memory, string and math helpers (hand written assembly in the original).
#include <math.h>
#include <string.h>
#include <float.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
};

struct s_fill {
    int _00[4];
    ulong m_size;               // +0x10
    ulong *m_data;              // +0x14
};

// FUNCTION: LOGS 0x10068370
ulong STR_Len(char *s)
{
    ulong n;
    __asm {
        mov edx, s
        xor eax, eax
        dec edx
    next:
        inc edx
        cmp [edx], al
        jne next
        sub edx, s
        mov n, edx
    }
    return n;
}

// FUNCTION: LOGS 0x10079510
float LOG_10079510(c_Vector3 *v)
{
    float r;
    __asm {
        mov eax, v
        fld dword ptr [eax + 8]
        fadd dword ptr [eax + 4]
        fadd dword ptr [eax]
        fstp r
    }
    return r;
}

#pragma optimize("", on)
// FUNCTION: LOGS 0x10124700
void LOG_10124700(void *p)
{
    s_fill *f = (s_fill *)p;
    ulong n = f->m_size;
    ulong v = 0x7fffffff;
    ulong *d = f->m_data;
    __asm {
        mov ecx, n
        shr ecx, 2
        mov eax, v
        mov edi, d
        rep stosd
    }
}

// FUNCTION: LOGS 0x1012ef80
void LOG_1012ef80(void *d, void *s, ulong n)
{
    __asm {
        mov edi, d
        or edi, edi
        je done
        mov esi, s
        or esi, esi
        je done
        mov ebx, n
        mov ecx, ebx
        shr ecx, 2
        rep movsd
        shr ebx, 1
        jnc nobyte
        movsb
    nobyte:
        shr ebx, 1
        jnc done
        movsw
    done:
    }
}

// FUNCTION: LOGS 0x1012efb0
void LOG_1012efb0(void *p, int width, int n, int v)
{
    if (p) {
        __asm {
            mov edi, p
            mov ecx, n
            mov eax, v
            cmp width, 4
            je dwords
            cmp width, 2
            je words
            rep stosb
            jmp done
        dwords:
            rep stosd
            jmp done
        words:
            rep stosw
        done:
        }
    }
}

// FUNCTION: LOGS 0x1012efe0
int LOG_1012efe0(char *s)
{
    int n;
    __asm {
        xor eax, eax
        mov n, eax
        mov edi, s
        or edi, edi
        je done
        mov ecx, -1
        repne scasb
        mov n, -2
        sub n, ecx
    done:
    }
    return n;
}

// upper case in place
// FUNCTION: LOGS 0x1012f0a0
ulong LOG_1012f0a0(char *s)
{
    ulong n = 0;
    __asm {
        mov edi, s
        or edi, edi
        je done
        mov ecx, -1
    next:
        mov al, [edi]
        cmp al, 'a'
        jb keep
        cmp al, 'z'
        ja keep
        sub byte ptr [edi], 0x20
    keep:
        inc edi
        inc ecx
        or al, al
        jne next
        mov n, ecx
    done:
    }
    return n;
}

// copies the directory part of a path, up to the last backslash
// FUNCTION: LOGS 0x1012f0e0
unsigned int LOG_1012f0e0(char *d, char *s)
{
    unsigned int n = 0;
    __asm {
        mov edi, d
        or edi, edi
        je done
        xor ebx, ebx
        mov esi, s
        or esi, esi
        jne next
        mov [edi], bl
        jmp done
    next:
        mov al, [esi]
        mov [edi], al
        inc esi
        inc edi
        cmp al, '\\'
        jne same
        mov ebx, edi                // path ends behind the last backslash
    same:
        or al, al
        jne next
        or ebx, ebx
        je none
        mov [ebx], al
        sub ebx, d
        mov n, ebx
        jmp done
    none:
        xor edx, edx
        mov edi, d
        mov [edi], dl
        mov n, edx
    done:
    }
    return n;
}

// copies the file name part of a path
// FUNCTION: LOGS 0x1012f140
int LOG_1012f140(char *d, char *s)
{
    int n = 0;
    __asm {
        mov edi, d
        or edi, edi
        je done
        xor ebx, ebx
        mov [edi], bl
        mov esi, s
        or esi, esi
        je done
    next:
        mov al, [esi]
        inc esi
        cmp al, '\\'
        jne same
        mov ebx, esi                // name starts behind the last backslash
    same:
        or al, al
        jne next
        or ebx, ebx
        jne found
        mov ebx, s
    found:
        mov ecx, esi
        sub ecx, ebx
        mov eax, ecx
        dec eax
        mov n, eax
        mov esi, ebx
        rep movsb
    done:
    }
    return n;
}

// FUNCTION: LOGS 0x10130640
void LOG_10130640(void *p, int width, int n, int c)
{
    __asm {
        mov edi, p
        or edi, edi
        je done
        mov ecx, n
        mov eax, c
        cmp width, 4
        je dwords
        cmp width, 2
        je words
        rep stosb
        jmp done
    dwords:
        rep stosd
        jmp done
    words:
        rep stosw
    done:
    }
}

// FUNCTION: LOGS 0x10130670
void LOG_10130670(void *p, ulong n)
{
    __asm {
        xor eax, eax
        mov edi, p
        or edi, edi
        je done
        mov ebx, n
        mov ecx, ebx
        shr ecx, 2
        rep stosd
        and ebx, 3
        je done
        mov ecx, ebx
        rep stosb
    done:
    }
}

// FUNCTION: LOGS 0x101306a0
unsigned int LOG_101306a0(char *d, char *s)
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

// FUNCTION: LOGS 0x10130f60
float LOG_10130f60(float f)
{
    float r;
    __asm {
        fld f
        fsqrt
        fstp r
    }
    return r;
}

// FUNCTION: LOGS 0x10130f80
float LOG_10130f80(float a)
{
    float r;
    __asm {
        fld a
        fsin
        fstp r
    }
    return r;
}

// FUNCTION: LOGS 0x10130fa0
float LOG_10130fa0(float a)
{
    float r;
    __asm {
        fld a
        fcos
        fstp r
    }
    return r;
}

// arc cosine
// FUNCTION: LOGS 0x10130fc0
float LOG_10130fc0(float f)
{
    float r;
    __asm {
        fld f
        fld1
        fadd st(0), st(1)
        fld1
        fsub st(0), st(2)
        fmulp st(1), st
        fsqrt
        fxch st(1)
        fpatan
        fstp r
    }
    return r;
}

// FUNCTION: LOGS 0x10130ff0
float LOG_10130ff0(float f)
{
    float r;
    __asm {
        fld f
        fabs
        fstp r
    }
    return r;
}

#pragma optimize("", on)
// FUNCTION: LOGS 0x10131010
float LOG_10131010(float f)
{
    int old, cw;
    float r;
    __asm {
        fstcw word ptr cw
        mov ebx, cw
        mov old, ebx
        and cw, 0xf3ff          // round to nearest
        fldcw word ptr cw
        fld f
        frndint
        fstp r
        fldcw word ptr old
    }
    return r;
}

// FUNCTION: LOGS 0x10131040
int LOG_10131040(float f)
{
    int old, cw, r;
    __asm {
        fstcw word ptr cw
        mov ebx, cw
        mov old, ebx
        and cw, 0xf3ff          // round to nearest
        fldcw word ptr cw
        fld f
        fistp r
        fldcw word ptr old
    }
    return r;
}

// single precision, round to nearest
// FUNCTION: LOGS 0x101397d0
void COM_fpu_set()
{
    int cw;
    __asm {
        fstcw word ptr cw
        and cw, 0xfffff0ff          // round to nearest, 24 bit precision
        fldcw word ptr cw
    }
}
