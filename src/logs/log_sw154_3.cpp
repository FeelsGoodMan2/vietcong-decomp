// logs.dll: processor clock measurement. The original reads the time stamp counter with inline assembler, VC6 has no intrinsic for it.
#include <windows.h>

// FUNCTION: LOGS 0x1013ce70
__int64 LOG_1013ce70(void (*f)(unsigned long), unsigned long n)
{
    unsigned long sym_a, sym_b, sym_c, sym_d;
    __try {
        __asm {
            push n
            mov ebx, f
            rdtsc
            mov esi, eax
            mov edi, edx
            call ebx
            rdtsc
            pop ebx
            mov sym_d, edx
            mov sym_c, eax
            mov sym_b, edi
            mov sym_a, esi
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return -1;
    }
    return (__int64)sym_d * 0x100000000 - ((__int64)sym_b << 32) - sym_a + sym_c;
}
