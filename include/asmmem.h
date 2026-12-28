#pragma once
// The memory and string helpers that the original wrote in inline assembly, for the places where they are inlined.
// The exported copies are LOG_1012efe0 (StrLen), LOG_101306a0 (StrCopy), LOG_10130640 (MemFill) in logs.dll.

static __forceinline unsigned int AsmStrLen(const char *s)
{
    unsigned int n;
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

static __forceinline unsigned int AsmStrCopy(char *d, const char *s)
{
    unsigned int n;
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

// fills n elements of width 1, 2 or 4
static __forceinline void AsmMemFill(void *p, int width, unsigned int n, int value)
{
    int c = value;
    unsigned int count = n;
    int elem = width;
    __asm {
        mov edi, p
        or edi, edi
        je done
        mov ecx, count
        mov eax, c
        cmp elem, 4
        je dwords
        cmp elem, 2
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

static __forceinline void AsmMemCopy(void *d, const void *s, unsigned int n)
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

static __forceinline unsigned int AsmStrUpper(char *s)
{
    unsigned int n;
    __asm {
        mov edi, s
        or edi, edi
        je done
        mov ecx, -1
    next:
        mov al, [edi]
        cmp al, 'a'
        jb same
        cmp al, 'z'
        ja same
        sub byte ptr [edi], 0x20
    same:
        inc edi
        inc ecx
        or al, al
        jne next
        mov n, ecx
    done:
    }
    return n;
}

// copies the part up to the last backslash
static __forceinline unsigned int AsmStrDir(char *d, const char *s)
{
    unsigned int n;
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

static __forceinline int AsmStrCmp(const char *a, const char *b)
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
