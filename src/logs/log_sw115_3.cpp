// logs.dll: small exports, list 115 (frustum tests, UniNet, UTXT, messages, strings).
#include <winsock2.h>
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include "fmtargs.h"

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }
typedef unsigned long ulong;

#include "../c_vector3.h"

struct s_sphere {
    c_Vector3 m_pos;
    float m_r;
};

extern int g_10ff0a50;
extern c_Vector3 g_10fa69c8[6];
extern float g_10fe6d70[6];

// FUNCTION: LOGS 0x100e4570
int REN_sphere_visible(c_Vector3 *pos, float rad)
{
    c_Vector3 *normal = g_10fa69c8;
    float *dist = g_10fe6d70;
    g_10ff0a50++;
    c_Vector3 *p = pos;
    int vis;
    __asm {
        fld rad
        fchs
        mov eax, p
        fld dword ptr [eax + 8]
        fld dword ptr [eax + 4]
        fld dword ptr [eax]
        mov ebx, rad
        mov ecx, 6
        mov edx, 1
        mov esi, dist
        mov edi, normal
        push eax
    next:
        fld dword ptr [edi]
        fmul st(0), st(1)
        fld dword ptr [edi + 4]
        fmul st(0), st(3)
        faddp st(1), st(0)
        fld dword ptr [edi + 8]
        fmul st(0), st(4)
        add edi, 12
        faddp st(1), st(0)
        fadd dword ptr [esi]
        fcom st(4)
        add esi, 4
        fstp dword ptr [esp]
        cmp [esp], ebx              // floats compared as integers
        jge outside
        dec ecx
        jne next
        _emit 0x3d                  // cmp eax, imm32 swallows the next instruction
        _emit 0
        _emit 0
    outside:
        mov dl, 0
        fstp dword ptr [esp]
        fstp dword ptr [esp]
        fstp dword ptr [esp]
        fstp dword ptr [esp]
        pop eax
        mov byte ptr vis, dl
    }
    return (unsigned char)vis;
}

// FUNCTION: LOGS 0x100e4610
int REN_sphere_visible(s_sphere *s)
{
    g_10ff0a50++;
    c_Vector3 *normal = g_10fa69c8;
    float *dist = g_10fe6d70;
    float rad = s->m_r;
    c_Vector3 *p = &s->m_pos;
    int vis;
    __asm {
        fld rad
        fchs
        mov eax, p
        fld dword ptr [eax + 8]
        fld dword ptr [eax + 4]
        fld dword ptr [eax]
        mov ebx, rad
        mov ecx, 6
        mov edx, 1
        mov esi, dist
        mov edi, normal
        push eax
    next:
        fld dword ptr [edi]
        fmul st(0), st(1)
        fld dword ptr [edi + 4]
        fmul st(0), st(3)
        faddp st(1), st(0)
        fld dword ptr [edi + 8]
        fmul st(0), st(4)
        add edi, 12
        faddp st(1), st(0)
        fadd dword ptr [esi]
        fcom st(4)
        add esi, 4
        fstp dword ptr [esp]
        cmp [esp], ebx              // floats compared as integers
        jge outside
        dec ecx
        jne next
        _emit 0x3d                  // cmp eax, imm32 swallows the next instruction
        _emit 0
        _emit 0
    outside:
        mov dl, 0
        fstp dword ptr [esp]
        fstp dword ptr [esp]
        fstp dword ptr [esp]
        fstp dword ptr [esp]
        pop eax
        mov byte ptr vis, dl
    }
    return (unsigned char)vis;
}

// FUNCTION: LOGS 0x100e46b0
int REN_sphere_visible_planes(s_sphere *s, int planes)
{
    g_10ff0a50++;
    c_Vector3 *normal = g_10fa69c8;
    float *dist = g_10fe6d70;
    float rad = s->m_r;
    c_Vector3 *p = &s->m_pos;
    int vis;
    __asm {
        fld rad
        fchs
        mov eax, p
        fld dword ptr [eax + 8]
        fld dword ptr [eax + 4]
        fld dword ptr [eax]
        mov ebx, rad
        mov ecx, planes
        mov edx, 1
        mov esi, dist
        mov edi, normal
        push eax
    next:
        fld dword ptr [edi]
        fmul st(0), st(1)
        fld dword ptr [edi + 4]
        fmul st(0), st(3)
        faddp st(1), st(0)
        fld dword ptr [edi + 8]
        fmul st(0), st(4)
        add edi, 12
        faddp st(1), st(0)
        fadd dword ptr [esi]
        fcom st(4)
        add esi, 4
        fstp dword ptr [esp]
        cmp [esp], ebx              // floats compared as integers
        jge outside
        dec ecx
        jne next
        _emit 0x3d                  // cmp eax, imm32 swallows the next instruction
        _emit 0
        _emit 0
    outside:
        mov dl, 0
        fstp dword ptr [esp]
        fstp dword ptr [esp]
        fstp dword ptr [esp]
        fstp dword ptr [esp]
        pop eax
        mov byte ptr vis, dl
    }
    return (unsigned char)vis;
}

unsigned int LOG_10130f40(int id, ...); // 0x10130f40
extern ulong g_10ff94a8;

// FUNCTION: LOGS 0x10126c60
ulong UNET_Init()
{
    WSADATA data;
    int err = WSAStartup(0x202, &data);
    if (err) {
        switch (err) {
        case 0x2733:
            return 1;
        case 0x276d:
            return 2;
        }
        return 0xff;
    }
    if (++g_10ff94a8 <= 1)
        LOG_10130f40(0x93746511, "UniNet");
    return 0;
}

// FUNCTION: LOGS 0x10126ce0
ulong UNET_Exit()
{
    if (!g_10ff94a8)
        return 2;
    WSACleanup();
    if (--g_10ff94a8 == 0)
        LOG_10130f40(0x93746511);
    return 0;
}

// FUNCTION: LOGS 0x10126d80
char *UNET_GetErrorTxt(ulong err)
{
    switch (err) {
    case 0:
        return "Operation completed successfully";
    case 1:
        return "unexpected WSA_WOULDBLOCK";
    case 2:
        return "Socket has not been initialized";
    case 3:
        return "Cannot obtain IP from URL";
    case 4:
        return "Error while creating socket";
    case 5:
        return "Operation timeouted";
    case 6:
        return "Unexpected data on input (protocol error)";
    case 7:
        return "Requested item (host / file ) not found";
    case 8:
        return "Unknown error value returned from remote server";
    case 9:
        return "Remote server closed the socket";
    case 0x10:
        return "Error creating destination file";
    case 0x11:
        return "No more data";
    case 0x12:
        return "Input buffer is too small to fit the data";
    case 0xfd:
        return "User canceled operation";
    case 0xfe:
        return "Wrong input parameter";
    case 0xff:
        return "Unspecified error";
    }
    return "Undefined error value !!";
}

void LG(ulong lvl, char *fmt, ...); // 0x10138220
extern HANDLE g_110cb9f0;
extern ulong g_10ff9800[60000];
extern unsigned short *g_11034180;
extern unsigned short *g_11034184[60000];
extern ulong g_1106eb10;
extern int g_1106eb14;
extern unsigned short *g_1106eb18;

// FUNCTION: LOGS 0x10127e90
void UTXT_Release()
{
    LG(0xd, "UTXT_Release");
    memset(g_11034184, 0, sizeof g_11034184);
    memset(g_10ff9800, 0, sizeof g_10ff9800);
    BES_FREE(g_11034180);
    BES_FREE(g_1106eb18);
    g_1106eb10 = 0;
    g_1106eb14 = 0;
    LG(0xd, "UTXT_Release end");
}

// FUNCTION: LOGS 0x101383a0
void COM_message(char *fmt, ...)
{
    char buf[1000];
    FMT_SPRINTF(buf, fmt)
}

// FUNCTION: LOGS 0x10138610
int COM_TXT_strings_same(char *a, char *b)
{
    if (!a)
        return b == 0;
    if (!b)
        return 0;
    char diff;
    __asm {
        mov edi, a
        mov esi, b
    next:
        mov al, [edi]
        mov ah, [esi]
        inc edi
        inc esi
        cmp ax, 0
        je done
        cmp al, ah
        je next
        mov al, 1
    done:
        mov diff, al
    }
    return 1 - (unsigned char)diff;
}

// FUNCTION: LOGS 0x10138670
int COM_TXT_strings_same_len(char *a, char *b, ulong n)
{
    char diff;
    __asm {
        mov ebx, n
        mov edi, a
        mov esi, b
        inc ebx
    next:
        dec ebx
        je same
        mov al, [edi]
        mov ah, [esi]
        inc edi
        inc esi
        cmp ax, 0
        je done
        cmp al, ah
        je next
        mov al, 1
        jmp done
    same:
        mov al, 0
    done:
        mov diff, al
    }
    return 1 - (unsigned char)diff;
}
