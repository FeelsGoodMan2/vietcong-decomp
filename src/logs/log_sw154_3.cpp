// logs.dll: processor clock measurement. The original reads the time stamp counter with inline assembler, VC6 has no intrinsic for it.
#include <windows.h>

// STUB: LOGS 0x1013ce70 two stack slots swapped
__int64 LOG_1013ce70(void (*f)(unsigned long), unsigned long n)
{
    unsigned long lo0, lo1, hi0, hi1;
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
            mov hi1, edx
            mov lo1, eax
            mov hi0, edi
            mov lo0, esi
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return -1;
    }
    return (__int64)hi1 * 0x100000000 - ((__int64)hi0 << 32) - lo0 + lo1;
}
