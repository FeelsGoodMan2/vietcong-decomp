#pragma once
// Forwards "..." to sprintf: counts the arguments that the format needs (%f and %g take two dwords), copies them
// with inline assembly and calls sprintf. The original has this in every message function of logs.dll and pd3d8.dll.
#include <stdio.h>
#include <string.h>

static const char s_fmtFlags[] = "0123456789+-. ";

#define FMT_SPRINTF(buf, fmt) \
    int args = 0; \
    unsigned int len = strlen(fmt); \
    for (unsigned int i = len; i;) { \
        i--; \
        if (fmt[i] == '%') { \
            args++; \
            int more = 1; \
            for (unsigned int j = i + 1; more & (j < len); j++) { \
                char c = fmt[j]; \
                more = 0; \
                for (unsigned int k = 0; k < sizeof(s_fmtFlags) - 1; k++) { \
                    if (c == s_fmtFlags[k]) { \
                        more = 1; \
                        goto next; \
                    } \
                } \
                switch (c) { \
                case 'f': \
                case 'F': \
                case 'g': \
                case 'G': \
                    args++; \
                } \
            next:; \
            } \
        } \
    } \
    __asm { \
        __asm shl args, 2 \
        __asm lea edx, buf \
        __asm mov ecx, args \
        __asm lea esi, fmt \
        __asm mov ebx, [esi] \
        __asm add esi, 4 \
        __asm or ecx, ecx \
        __asm je copied \
        __asm mov edi, esp \
        __asm sub edi, ecx \
        __asm sub esp, ecx \
        __asm rep movsb \
    __asm copied: \
        __asm push ebx \
        __asm push edx \
        __asm call sprintf \
        __asm mov eax, args \
        __asm add eax, 8 \
        __asm add esp, eax \
    }
