// logs.dll: script virtual machine: run (0x100f1380) and single step for the debugger (0x100f29a0).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>

struct s_SCRinstr {             // 0x0c
    int m_op;                   // +0x00
    int m_a;                    // +0x04
    int m_b;                    // +0x08
};

struct s_VarItem {              // 0x1c, external function
    char *m_name;               // +0x00
    void *m_value;              // +0x04
    int m_nArg;                 // +0x08 dwords of arguments, -1: on the stack
    int m_nRet;                 // +0x0c dwords reserved for the result
    int m_retSize;              // +0x10
    int m_retFloat;             // +0x14 1 float, 2 double
    int m_last;                 // +0x18
};

struct SCRIPT {
    int m_nParams;              // +0x00
    int m_04;                   // +0x04 entry point
    int m_08;                   // +0x08
    int *m_paramType;           // +0x0c
    s_VarItem *m_item;          // +0x10
    s_SCRinstr *m_code;         // +0x14
    int *m_globals;             // +0x18
    int *m_stack;               // +0x1c
    int m_sp;                   // +0x20
    int m_bp;                   // +0x24
    int m_ip;                   // +0x28
    int m_2c;                   // +0x2c
    int _30;
    int m_nCode;                // +0x34
    int _38;
    int m_state;                // +0x3c

    int M_100f1380(int *params, int n);
    int M_100f29a0();
};

extern char g_10ff37e4[];

int LOG_1012b2d0(SCRIPT *s, unsigned int a, unsigned int b, unsigned int c); // 0x1012b2d0
void COM_EXCP_SetTxtProc(unsigned long i, char *txt); // 0x1013c2c0

#define S(T, i) (*(T *)&m_stack[m_sp - (i)])
#define BP(T) (*(T *)&m_stack[m_bp + in->m_a])

static __forceinline void SCR_PushArgs(int *args, int num, int first)
{
    int from = first;
    __asm {
        mov ecx, num
        mov esi, args
        mov eax, esp
        add eax, from
        mov edi, eax
        rep movsd
    }
}

static __forceinline void SCR_Call(void *fn, int *res, int isFloat, unsigned int retSize)
{
    if (isFloat > 0) {
        if (isFloat == 1) {
            __asm {
                call fn
                mov eax, res
                fstp dword ptr [eax]
            }
        } else {
            __asm {
                call fn
                mov eax, res
                fstp qword ptr [eax]
            }
        }
    } else {
        switch (retSize) {
        case 0:
            __asm call fn
            break;
        case 1:
            __asm {
                call fn
                mov edi, res
                mov [edi], al
            }
            break;
        case 2:
            __asm {
                call fn
                mov edi, res
                mov [edi], ax
            }
            break;
        case 4:
            __asm {
                call fn
                mov edi, res
                mov [edi], eax
            }
            break;
        case 8:
            __asm {
                call fn
                mov edi, res
                mov [edi], eax
                mov eax, edi
                add eax, 4
                mov [eax], edx
            }
            break;
        default:                        // a structure: its address is one more argument
            __asm {
                push res
                call fn
                pop ebx
            }
            break;
        }
    }
}

// STUB: LOGS 0x100f1380 asm external calls written; registers differ in the interpreter
int SCRIPT::M_100f1380(int *params, int n)
{
    m_stack = params;
    m_sp = m_08 + m_nParams;
    m_2c = 0;
    m_stack[m_sp] = -1;
    m_sp++;
    m_stack[m_sp] = -1;
    m_sp++;
    m_bp = m_sp;
    if (n == 0)
        m_ip = m_04;
    else
        m_ip = 0;
    if (m_state == 0)
        m_state = -1;
    if (m_state == -3) {
        if (LOG_1012b2d0(this, 0, 0, 0))
            m_state = -999;
        else
            m_state = m_bp < 0 ? 0 : -1;
    }
    int st;
    while ((st = m_state) == -1) {
        s_SCRinstr *in = &m_code[m_ip];
        switch (in->m_op) {
        case 0x00:
            m_stack[m_sp] = m_ip;
            m_sp++;
            m_stack[m_sp] = m_bp;
            m_sp++;
            m_bp = m_sp;
            m_ip = in->m_a - 1;
            break;
        case 0x01:
            m_sp -= in->m_a + 1;
            m_bp = m_stack[m_sp];
            m_sp--;
            m_ip = m_stack[m_sp];
            if (m_ip == -1) {
                m_state = 0;
                m_ip--;
            }
            break;
        case 0x02:
            m_stack[m_sp] = m_stack[m_bp + in->m_a];
            m_sp++;
            break;
        case 0x03:
            m_stack[m_sp] = m_globals[in->m_a];
            m_sp++;
            break;
        case 0x04:
            m_sp--;
            m_stack[m_bp + in->m_a] = m_stack[m_sp];
            break;
        case 0x05:
            m_sp--;
            m_globals[in->m_a] = m_stack[m_sp];
            break;
        case 0x06:
            m_sp += in->m_a;
            break;
        case 0x07:
            m_sp -= in->m_a;
            break;
        case 0x08:
            m_stack[m_bp + in->m_a]++;
            break;
        case 0x09:
            m_stack[m_bp + in->m_a]--;
            break;
        case 0x0a:
            m_sp--;
            S(int, 1) = S(int, 1) + S(int, 0);
            break;
        case 0x0b:
            m_sp--;
            S(int, 1) = S(int, 1) - S(int, 0);
            break;
        case 0x0c:
            S(int, 1) = -S(int, 1);
            break;
        case 0x0d:
            m_sp--;
            S(int, 1) = S(int, 1) * S(int, 0);
            break;
        case 0x0e:
            {
                m_sp--;
                unsigned int *p = (unsigned int *)&m_stack[m_sp - 1];
                p[0] = p[0] / p[1];
            }
            break;
        case 0x0f:
            m_sp--;
            S(int, 1) = S(int, 1) < S(int, 0);
            break;
        case 0x10:
            m_sp--;
            S(int, 1) = S(int, 1) <= S(int, 0);
            break;
        case 0x11:
            m_sp--;
            S(int, 1) = S(int, 1) > S(int, 0);
            break;
        case 0x12:
            m_sp--;
            S(int, 1) = S(int, 1) >= S(int, 0);
            break;
        case 0x13:
            m_sp--;
            S(int, 1) = S(int, 1) == S(int, 0);
            break;
        case 0x14:
            m_sp--;
            S(int, 1) = S(int, 1) != S(int, 0);
            break;
        case 0x15:
            m_sp--;
            if (S(int, 1) && S(int, 0))
                S(int, 1) = 1;
            else
                S(int, 1) = 0;
            break;
        case 0x16:
            m_sp--;
            if (S(int, 1) || S(int, 0))
                S(int, 1) = 1;
            else
                S(int, 1) = 0;
            break;
        case 0x17:
            S(int, 1) = !S(int, 1);
            break;
        case 0x18:
            m_ip = in->m_a - 1;
            break;
        case 0x19:
            m_sp--;
            if (!S(int, 0))
                m_ip = in->m_a - 1;
            break;
        case 0x1a:
            m_sp--;
            if (S(int, 0))
                m_ip = in->m_a - 1;
            break;
        case 0x1b:
            {
                m_sp--;
                float *p = (float *)&m_stack[m_sp - 1];
                p[0] = p[0] + p[1];
            }
            break;
        case 0x1c:
            {
                m_sp--;
                float *p = (float *)&m_stack[m_sp - 1];
                p[0] = p[0] - p[1];
            }
            break;
        case 0x1d:
            S(float, 1) = -S(float, 1);
            break;
        case 0x1e:
            {
                m_sp--;
                float *p = (float *)&m_stack[m_sp - 1];
                p[0] = p[0] * p[1];
            }
            break;
        case 0x1f:
            {
                m_sp--;
                float *p = (float *)&m_stack[m_sp - 1];
                p[0] = p[0] / p[1];
            }
            break;
        case 0x20:
            S(float, 1) = 1.0f / S(float, 1);
            break;
        case 0x21:
            {
                m_sp--;
                float *p = (float *)&m_stack[m_sp - 1];
                if (p[0] < p[1])
                    *(int *)p = 1;
                else
                    *(int *)p = 0;
            }
            break;
        case 0x22:
            {
                m_sp--;
                float *p = (float *)&m_stack[m_sp - 1];
                if (p[0] <= p[1])
                    *(int *)p = 1;
                else
                    *(int *)p = 0;
            }
            break;
        case 0x23:
            {
                m_sp--;
                float *p = (float *)&m_stack[m_sp - 1];
                if (p[0] > p[1])
                    *(int *)p = 1;
                else
                    *(int *)p = 0;
            }
            break;
        case 0x24:
            {
                m_sp--;
                float *p = (float *)&m_stack[m_sp - 1];
                if (p[0] >= p[1])
                    *(int *)p = 1;
                else
                    *(int *)p = 0;
            }
            break;
        case 0x25:
            {
                m_sp--;
                float *p = (float *)&m_stack[m_sp - 1];
                if (p[0] == p[1])
                    *(int *)p = 1;
                else
                    *(int *)p = 0;
            }
            break;
        case 0x26:
            {
                m_sp--;
                float *p = (float *)&m_stack[m_sp - 1];
                if (p[0] != p[1])
                    *(int *)p = 1;
                else
                    *(int *)p = 0;
            }
            break;
        case 0x27:
            m_stack[m_sp] = (int)&m_stack[m_bp + in->m_a];
            m_sp++;
            break;
        case 0x28:
            m_stack[m_sp] = (int)&m_globals[in->m_a];
            m_sp++;
            break;
        case 0x29:
            S(int, 1) = *S(int *, 1) + in->m_a;
            break;
        case 0x2a:
            S(int, 1) += in->m_a;
            break;
        case 0x2b:
            {
                m_sp--;
                char *d = (char *)&m_stack[m_sp];
                char *s = *(char **)d;
                m_sp += (in->m_a + sizeof(int) - 1) / sizeof(int);
                for (int j = 0; j < in->m_a; j++)
                    d[j] = s[j];
            }
            break;
        case 0x2c:
            {
                m_sp--;
                char *d = S(char *, 0);
                m_sp -= (in->m_a + sizeof(int) - 1) / sizeof(int);
                char *s = (char *)&m_stack[m_sp];
                for (int j = 0; j < in->m_a; j++)
                    d[j] = s[j];
            }
            break;
        case 0x2d:
            {
                m_sp--;
                char *d = S(char *, 0);
                char *s = (char *)&m_stack[m_sp - (in->m_a + sizeof(int) - 1) / sizeof(int)];
                for (int j = 0; j < in->m_a; j++)
                    d[j] = s[j];
            }
            break;
        case 0x2e:
            BP(char)++;
            break;
        case 0x2f:
            BP(char)--;
            break;
        case 0x30:
            m_sp--;
            S(char, 1) += S(char, 0);
            break;
        case 0x31:
            m_sp--;
            S(char, 1) -= S(char, 0);
            break;
        case 0x32:
            S(char, 1) = -S(char, 1);
            break;
        case 0x33:
            m_sp--;
            S(char, 1) = S(char, 1) * S(char, 0);
            break;
        case 0x34:
            m_sp--;
            S(char, 1) /= S(char, 0);
            break;
        case 0x35:
            m_sp--;
            S(int, 1) = S(char, 1) < S(char, 0);
            break;
        case 0x36:
            m_sp--;
            S(int, 1) = S(char, 1) <= S(char, 0);
            break;
        case 0x37:
            m_sp--;
            S(int, 1) = S(char, 1) > S(char, 0);
            break;
        case 0x38:
            m_sp--;
            S(int, 1) = S(char, 1) >= S(char, 0);
            break;
        case 0x39:
            m_sp--;
            S(int, 1) = S(char, 1) == S(char, 0);
            break;
        case 0x3a:
            m_sp--;
            S(int, 1) = S(char, 1) != S(char, 0);
            break;
        case 0x3b:
            BP(short)++;
            break;
        case 0x3c:
            BP(short)--;
            break;
        case 0x3d:
            m_sp--;
            S(short, 1) += S(short, 0);
            break;
        case 0x3e:
            m_sp--;
            S(short, 1) -= S(short, 0);
            break;
        case 0x3f:
            S(short, 1) = -S(short, 1);
            break;
        case 0x40:
            m_sp--;
            S(short, 1) = S(short, 1) * S(short, 0);
            break;
        case 0x41:
            m_sp--;
            S(short, 1) /= S(short, 0);
            break;
        case 0x42:
            m_sp--;
            S(int, 1) = S(short, 1) < S(short, 0);
            break;
        case 0x43:
            m_sp--;
            S(int, 1) = S(short, 1) <= S(short, 0);
            break;
        case 0x44:
            m_sp--;
            S(int, 1) = S(short, 1) > S(short, 0);
            break;
        case 0x45:
            m_sp--;
            S(int, 1) = S(short, 1) >= S(short, 0);
            break;
        case 0x46:
            m_sp--;
            S(int, 1) = S(short, 1) == S(short, 0);
            break;
        case 0x47:
            m_sp--;
            S(int, 1) = S(short, 1) != S(short, 0);
            break;
        case 0x48:
            m_sp -= 2;
            S(double, 2) += S(double, 0);
            break;
        case 0x49:
            m_sp -= 2;
            S(double, 2) -= S(double, 0);
            break;
        case 0x4a:
            S(double, 2) = -S(double, 2);
            break;
        case 0x4b:
            m_sp -= 2;
            S(double, 2) *= S(double, 0);
            break;
        case 0x4c:
            m_sp -= 2;
            S(double, 2) /= S(double, 0);
            break;
        case 0x4d:
            S(double, 2) = 1.0 / S(double, 2);
            break;
        case 0x4e:
            m_sp -= 2;
            if (S(double, 2) < S(double, 0)) {
                m_sp--;
                S(int, 1) = 1;
            } else {
                m_sp--;
                S(int, 1) = 0;
            }
            break;
        case 0x4f:
            m_sp -= 2;
            if (S(double, 2) <= S(double, 0)) {
                m_sp--;
                S(int, 1) = 1;
            } else {
                m_sp--;
                S(int, 1) = 0;
            }
            break;
        case 0x50:
            m_sp -= 2;
            if (S(double, 2) > S(double, 0)) {
                m_sp--;
                S(int, 1) = 1;
            } else {
                m_sp--;
                S(int, 1) = 0;
            }
            break;
        case 0x51:
            m_sp -= 2;
            if (S(double, 2) >= S(double, 0)) {
                m_sp--;
                S(int, 1) = 1;
            } else {
                m_sp--;
                S(int, 1) = 0;
            }
            break;
        case 0x52:
            m_sp -= 2;
            if (S(double, 2) == S(double, 0)) {
                m_sp--;
                S(int, 1) = 1;
            } else {
                m_sp--;
                S(int, 1) = 0;
            }
            break;
        case 0x53:
            m_sp -= 2;
            if (S(double, 2) != S(double, 0)) {
                m_sp--;
                S(int, 1) = 1;
            } else {
                m_sp--;
                S(int, 1) = 0;
            }
            break;
        case 0x54:
            S(short, 1) = (short)S(char, 1);
            break;
        case 0x55:
            S(int, 1) = (int)S(char, 1);
            break;
        case 0x56:
            S(float, 1) = (float)S(char, 1);
            break;
        case 0x57:
            S(double, 1) = (double)S(char, 1);
            m_sp++;
            break;
        case 0x59:
            S(int, 1) = (int)S(short, 1);
            break;
        case 0x5a:
            S(float, 1) = (float)S(short, 1);
            break;
        case 0x5b:
            S(double, 1) = (double)S(short, 1);
            m_sp++;
            break;
        case 0x5e:
            S(float, 1) = (float)S(int, 1);
            break;
        case 0x5f:
            S(double, 1) = (double)S(int, 1);
            m_sp++;
            break;
        case 0x60:
            S(char, 1) = (char)S(float, 1);
            break;
        case 0x61:
            S(short, 1) = (short)S(float, 1);
            break;
        case 0x62:
            S(int, 1) = (int)S(float, 1);
            break;
        case 0x63:
            S(double, 1) = (double)S(float, 1);
            m_sp++;
            break;
        case 0x64:
            m_sp--;
            S(char, 1) = (char)S(double, 1);
            break;
        case 0x65:
            m_sp--;
            S(short, 1) = (short)S(double, 1);
            break;
        case 0x66:
            m_sp--;
            S(int, 1) = (int)S(double, 1);
            break;
        case 0x67:
            m_sp--;
            S(float, 1) = (float)S(double, 1);
            break;
        case 0x68:
            S(void *, 1) = malloc(S(int, 1));
            break;
        case 0x69:
            m_sp--;
            free(S(void *, 0));
            break;
        case 0x6a:
            S(char, 1) = ~S(char, 1);
            break;
        case 0x6b:
            S(short, 1) = ~S(short, 1);
            break;
        case 0x6c:
            S(int, 1) = ~S(int, 1);
            break;
        case 0x6d:
            S(char, 2) %= S(char, 1);
            m_sp--;
            break;
        case 0x6e:
            S(short, 2) %= S(short, 1);
            m_sp--;
            break;
        case 0x6f:
            S(int, 2) %= S(int, 1);
            m_sp--;
            break;
        case 0x70:
            S(char, 2) <<= S(char, 1);
            m_sp--;
            break;
        case 0x71:
            S(short, 2) <<= S(short, 1);
            m_sp--;
            break;
        case 0x72:
            S(int, 2) <<= S(int, 1);
            m_sp--;
            break;
        case 0x73:
            S(char, 2) >>= S(char, 1);
            m_sp--;
            break;
        case 0x74:
            S(short, 2) >>= S(short, 1);
            m_sp--;
            break;
        case 0x75:
            S(int, 2) >>= S(int, 1);
            m_sp--;
            break;
        case 0x76:
            S(char, 2) &= S(char, 1);
            m_sp--;
            break;
        case 0x77:
            S(short, 2) &= S(short, 1);
            m_sp--;
            break;
        case 0x78:
            S(int, 2) &= S(int, 1);
            m_sp--;
            break;
        case 0x79:
            S(char, 2) ^= S(char, 1);
            m_sp--;
            break;
        case 0x7a:
            S(short, 2) ^= S(short, 1);
            m_sp--;
            break;
        case 0x7b:
            S(int, 2) ^= S(int, 1);
            m_sp--;
            break;
        case 0x7c:
            S(char, 2) |= S(char, 1);
            m_sp--;
            break;
        case 0x7d:
            S(short, 2) |= S(short, 1);
            m_sp--;
            break;
        case 0x7e:
            S(int, 2) |= S(int, 1);
            m_sp--;
            break;
        case 0x7f:
            m_sp--;
            S(int, 1) /= S(int, 0);
            break;
        case 0x80:
            S(short, 1) = (short)S(char, 1);
            break;
        case 0x81:
            S(int, 1) = (int)S(char, 1);
            break;
        case 0x82:
            S(int, 1) = (int)S(short, 1);
            break;
        case 0x83:
            ((short *)m_stack)[m_sp - 1] &= 0xff;
            break;
        case 0x84:
            S(int, 1) &= 0xff;
            break;
        case 0x85:
            S(int, 1) &= 0xffff;
            break;
        case 0x86:
            {
                m_sp--;
                int k = S(s_SCRinstr *, 0) - m_code;
                m_stack[m_sp] = m_ip;
                m_sp++;
                m_stack[m_sp] = m_bp;
                m_sp++;
                m_bp = m_sp;
                m_ip = k - 1;
            }
            break;
        case 0x87:
            m_stack[m_sp] = (int)&m_code[in->m_a];
            m_sp++;
            break;
        case 0x88:
            {
                s_VarItem *f = &m_item[in->m_a];
                int old = st;
                if (!f->m_value) {
                    m_state = -2;
                    m_ip--;
                    break;
                }
                int n = f->m_nArg;
                if (n == -1) {
                    m_sp--;
                    n = m_stack[m_sp];
                }
                int argSize = n * 4;
                __asm sub esp, argSize
                if (argSize > 0)
                    SCR_PushArgs(&m_stack[m_sp - f->m_nRet - n], n, 0);
                sprintf(g_10ff37e4, "%s - BEGIN", f->m_name);
                COM_EXCP_SetTxtProc(4, g_10ff37e4);
                SCR_Call(f->m_value, &m_stack[m_sp - f->m_nRet], f->m_retFloat, f->m_retSize);
                __asm add esp, argSize
                sprintf(g_10ff37e4, "%s - END", f->m_name);
                COM_EXCP_SetTxtProc(4, g_10ff37e4);
                if (m_state == 0 || m_state == -1)
                    m_state = old;
            }
            break;
        case 0x89:
            m_state = -3;
            if (LOG_1012b2d0(this, 0, 0, 0)) {
                m_state = -999;
                m_ip--;
            } else {
                m_state = m_bp < 0 ? 0 : st;
                m_ip--;
            }
            break;
        case 0x8a:
            m_sp--;
            S(int, 1) = S(unsigned char, 1) < S(unsigned char, 0);
            break;
        case 0x8b:
            m_sp--;
            S(int, 1) = S(unsigned short, 1) < S(unsigned short, 0);
            break;
        case 0x8c:
            m_sp--;
            S(int, 1) = S(unsigned int, 1) < S(unsigned int, 0);
            break;
        case 0x8d:
            m_sp--;
            S(int, 1) = S(unsigned char, 1) <= S(unsigned char, 0);
            break;
        case 0x8e:
            m_sp--;
            S(int, 1) = S(unsigned short, 1) <= S(unsigned short, 0);
            break;
        case 0x8f:
            m_sp--;
            S(int, 1) = S(unsigned int, 1) <= S(unsigned int, 0);
            break;
        case 0x90:
            m_sp--;
            S(int, 1) = S(unsigned char, 1) > S(unsigned char, 0);
            break;
        case 0x91:
            m_sp--;
            S(int, 1) = S(unsigned short, 1) > S(unsigned short, 0);
            break;
        case 0x92:
            m_sp--;
            S(int, 1) = S(unsigned int, 1) > S(unsigned int, 0);
            break;
        case 0x93:
            m_sp--;
            S(int, 1) = S(unsigned char, 1) >= S(unsigned char, 0);
            break;
        case 0x94:
            m_sp--;
            S(int, 1) = S(unsigned short, 1) >= S(unsigned short, 0);
            break;
        case 0x95:
            m_sp--;
            S(int, 1) = S(unsigned int, 1) >= S(unsigned int, 0);
            break;
        }
        m_ip++;
    }
    return m_state;
}

// STUB: LOGS 0x100f29a0 asm external calls written; registers differ in the interpreter
int SCRIPT::M_100f29a0()
{
    if (m_state == 0)
        return 0;
    if (m_state != -3) {
        m_state = -999;
        return m_state;
    }
    s_SCRinstr *in = &m_code[m_ip];
    switch (in->m_op) {
    case 0x00:
        m_stack[m_sp] = m_ip;
        m_sp++;
        m_stack[m_sp] = m_bp;
        m_sp++;
        m_bp = m_sp;
        m_ip = in->m_a - 1;
        break;
    case 0x01:
        m_sp -= in->m_a + 1;
        m_bp = m_stack[m_sp];
        m_sp--;
        m_ip = m_stack[m_sp];
        if (m_ip == -1) {
            m_state = 0;
            return 0;
        }
        break;
    case 0x02:
        m_stack[m_sp] = m_stack[m_bp + in->m_a];
        m_sp++;
        break;
    case 0x03:
        m_stack[m_sp] = m_globals[in->m_a];
        m_sp++;
        break;
    case 0x04:
        m_sp--;
        m_stack[m_bp + in->m_a] = m_stack[m_sp];
        break;
    case 0x05:
        m_sp--;
        m_globals[in->m_a] = m_stack[m_sp];
        break;
    case 0x06:
        m_sp += in->m_a;
        break;
    case 0x07:
        m_sp -= in->m_a;
        break;
    case 0x08:
        m_stack[m_bp + in->m_a]++;
        break;
    case 0x09:
        m_stack[m_bp + in->m_a]--;
        break;
    case 0x0a:
        m_sp--;
        S(int, 1) = S(int, 1) + S(int, 0);
        break;
    case 0x0b:
        m_sp--;
        S(int, 1) = S(int, 1) - S(int, 0);
        break;
    case 0x0c:
        S(int, 1) = -S(int, 1);
        break;
    case 0x0d:
        m_sp--;
        S(int, 1) = S(int, 1) * S(int, 0);
        break;
    case 0x0e:
        {
            m_sp--;
            unsigned int *p = (unsigned int *)&m_stack[m_sp - 1];
            p[0] = p[0] / p[1];
        }
        break;
    case 0x0f:
        m_sp--;
        S(int, 1) = S(int, 1) < S(int, 0);
        break;
    case 0x10:
        m_sp--;
        S(int, 1) = S(int, 1) <= S(int, 0);
        break;
    case 0x11:
        m_sp--;
        S(int, 1) = S(int, 1) > S(int, 0);
        break;
    case 0x12:
        m_sp--;
        S(int, 1) = S(int, 1) >= S(int, 0);
        break;
    case 0x13:
        m_sp--;
        S(int, 1) = S(int, 1) == S(int, 0);
        break;
    case 0x14:
        m_sp--;
        S(int, 1) = S(int, 1) != S(int, 0);
        break;
    case 0x15:
        m_sp--;
        if (S(int, 1) && S(int, 0))
            S(int, 1) = 1;
        else
            S(int, 1) = 0;
        break;
    case 0x16:
        m_sp--;
        if (S(int, 1) || S(int, 0))
            S(int, 1) = 1;
        else
            S(int, 1) = 0;
        break;
    case 0x17:
        S(int, 1) = !S(int, 1);
        break;
    case 0x18:
        m_ip = in->m_a - 1;
        break;
    case 0x19:
        m_sp--;
        if (!S(int, 0))
            m_ip = in->m_a - 1;
        break;
    case 0x1a:
        m_sp--;
        if (S(int, 0))
            m_ip = in->m_a - 1;
        break;
    case 0x1b:
        {
            m_sp--;
            float *p = (float *)&m_stack[m_sp - 1];
            p[0] = p[0] + p[1];
        }
        break;
    case 0x1c:
        {
            m_sp--;
            float *p = (float *)&m_stack[m_sp - 1];
            p[0] = p[0] - p[1];
        }
        break;
    case 0x1d:
        S(float, 1) = -S(float, 1);
        break;
    case 0x1e:
        {
            m_sp--;
            float *p = (float *)&m_stack[m_sp - 1];
            p[0] = p[0] * p[1];
        }
        break;
    case 0x1f:
        {
            m_sp--;
            float *p = (float *)&m_stack[m_sp - 1];
            p[0] = p[0] / p[1];
        }
        break;
    case 0x20:
        S(float, 1) = 1.0f / S(float, 1);
        break;
    case 0x21:
        {
            m_sp--;
            float *p = (float *)&m_stack[m_sp - 1];
            if (p[0] < p[1])
                *(int *)p = 1;
            else
                *(int *)p = 0;
        }
        break;
    case 0x22:
        {
            m_sp--;
            float *p = (float *)&m_stack[m_sp - 1];
            if (p[0] <= p[1])
                *(int *)p = 1;
            else
                *(int *)p = 0;
        }
        break;
    case 0x23:
        {
            m_sp--;
            float *p = (float *)&m_stack[m_sp - 1];
            if (p[0] > p[1])
                *(int *)p = 1;
            else
                *(int *)p = 0;
        }
        break;
    case 0x24:
        {
            m_sp--;
            float *p = (float *)&m_stack[m_sp - 1];
            if (p[0] >= p[1])
                *(int *)p = 1;
            else
                *(int *)p = 0;
        }
        break;
    case 0x25:
        {
            m_sp--;
            float *p = (float *)&m_stack[m_sp - 1];
            if (p[0] == p[1])
                *(int *)p = 1;
            else
                *(int *)p = 0;
        }
        break;
    case 0x26:
        {
            m_sp--;
            float *p = (float *)&m_stack[m_sp - 1];
            if (p[0] != p[1])
                *(int *)p = 1;
            else
                *(int *)p = 0;
        }
        break;
    case 0x27:
        m_stack[m_sp] = (int)&m_stack[m_bp + in->m_a];
        m_sp++;
        break;
    case 0x28:
        m_stack[m_sp] = (int)&m_globals[in->m_a];
        m_sp++;
        break;
    case 0x29:
        S(int, 1) = *S(int *, 1) + in->m_a;
        break;
    case 0x2a:
        S(int, 1) += in->m_a;
        break;
    case 0x2b:
        {
            m_sp--;
            char *d = (char *)&m_stack[m_sp];
            char *s = *(char **)d;
            m_sp += (in->m_a + sizeof(int) - 1) / sizeof(int);
            for (int j = 0; j < in->m_a; j++)
                d[j] = s[j];
        }
        break;
    case 0x2c:
        {
            m_sp--;
            char *d = S(char *, 0);
            m_sp -= (in->m_a + sizeof(int) - 1) / sizeof(int);
            char *s = (char *)&m_stack[m_sp];
            for (int j = 0; j < in->m_a; j++)
                d[j] = s[j];
        }
        break;
    case 0x2d:
        {
            m_sp--;
            char *d = S(char *, 0);
            char *s = (char *)&m_stack[m_sp - (in->m_a + sizeof(int) - 1) / sizeof(int)];
            for (int j = 0; j < in->m_a; j++)
                d[j] = s[j];
        }
        break;
    case 0x2e:
        BP(char)++;
        break;
    case 0x2f:
        BP(char)--;
        break;
    case 0x30:
        m_sp--;
        S(char, 1) += S(char, 0);
        break;
    case 0x31:
        m_sp--;
        S(char, 1) -= S(char, 0);
        break;
    case 0x32:
        S(char, 1) = -S(char, 1);
        break;
    case 0x33:
        m_sp--;
        S(char, 1) = S(char, 1) * S(char, 0);
        break;
    case 0x34:
        m_sp--;
        S(char, 1) /= S(char, 0);
        break;
    case 0x35:
        m_sp--;
        S(int, 1) = S(char, 1) < S(char, 0);
        break;
    case 0x36:
        m_sp--;
        S(int, 1) = S(char, 1) <= S(char, 0);
        break;
    case 0x37:
        m_sp--;
        S(int, 1) = S(char, 1) > S(char, 0);
        break;
    case 0x38:
        m_sp--;
        S(int, 1) = S(char, 1) >= S(char, 0);
        break;
    case 0x39:
        m_sp--;
        S(int, 1) = S(char, 1) == S(char, 0);
        break;
    case 0x3a:
        m_sp--;
        S(int, 1) = S(char, 1) != S(char, 0);
        break;
    case 0x3b:
        BP(short)++;
        break;
    case 0x3c:
        BP(short)--;
        break;
    case 0x3d:
        m_sp--;
        S(short, 1) += S(short, 0);
        break;
    case 0x3e:
        m_sp--;
        S(short, 1) -= S(short, 0);
        break;
    case 0x3f:
        S(short, 1) = -S(short, 1);
        break;
    case 0x40:
        m_sp--;
        S(short, 1) = S(short, 1) * S(short, 0);
        break;
    case 0x41:
        m_sp--;
        S(short, 1) /= S(short, 0);
        break;
    case 0x42:
        m_sp--;
        S(int, 1) = S(short, 1) < S(short, 0);
        break;
    case 0x43:
        m_sp--;
        S(int, 1) = S(short, 1) <= S(short, 0);
        break;
    case 0x44:
        m_sp--;
        S(int, 1) = S(short, 1) > S(short, 0);
        break;
    case 0x45:
        m_sp--;
        S(int, 1) = S(short, 1) >= S(short, 0);
        break;
    case 0x46:
        m_sp--;
        S(int, 1) = S(short, 1) == S(short, 0);
        break;
    case 0x47:
        m_sp--;
        S(int, 1) = S(short, 1) != S(short, 0);
        break;
    case 0x48:
        m_sp -= 2;
        S(double, 2) += S(double, 0);
        break;
    case 0x49:
        m_sp -= 2;
        S(double, 2) -= S(double, 0);
        break;
    case 0x4a:
        S(double, 2) = -S(double, 2);
        break;
    case 0x4b:
        m_sp -= 2;
        S(double, 2) *= S(double, 0);
        break;
    case 0x4c:
        m_sp -= 2;
        S(double, 2) /= S(double, 0);
        break;
    case 0x4d:
        S(double, 2) = 1.0 / S(double, 2);
        break;
    case 0x4e:
        m_sp -= 2;
        if (S(double, 2) < S(double, 0)) {
            m_sp--;
            S(int, 1) = 1;
        } else {
            m_sp--;
            S(int, 1) = 0;
        }
        break;
    case 0x4f:
        m_sp -= 2;
        if (S(double, 2) <= S(double, 0)) {
            m_sp--;
            S(int, 1) = 1;
        } else {
            m_sp--;
            S(int, 1) = 0;
        }
        break;
    case 0x50:
        m_sp -= 2;
        if (S(double, 2) > S(double, 0)) {
            m_sp--;
            S(int, 1) = 1;
        } else {
            m_sp--;
            S(int, 1) = 0;
        }
        break;
    case 0x51:
        m_sp -= 2;
        if (S(double, 2) >= S(double, 0)) {
            m_sp--;
            S(int, 1) = 1;
        } else {
            m_sp--;
            S(int, 1) = 0;
        }
        break;
    case 0x52:
        m_sp -= 2;
        if (S(double, 2) == S(double, 0)) {
            m_sp--;
            S(int, 1) = 1;
        } else {
            m_sp--;
            S(int, 1) = 0;
        }
        break;
    case 0x53:
        m_sp -= 2;
        if (S(double, 2) != S(double, 0)) {
            m_sp--;
            S(int, 1) = 1;
        } else {
            m_sp--;
            S(int, 1) = 0;
        }
        break;
    case 0x54:
        S(short, 1) = (short)S(char, 1);
        break;
    case 0x55:
        S(int, 1) = (int)S(char, 1);
        break;
    case 0x56:
        S(float, 1) = (float)S(char, 1);
        break;
    case 0x57:
        S(double, 1) = (double)S(char, 1);
        m_sp++;
        break;
    case 0x59:
        S(int, 1) = (int)S(short, 1);
        break;
    case 0x5a:
        S(float, 1) = (float)S(short, 1);
        break;
    case 0x5b:
        S(double, 1) = (double)S(short, 1);
        m_sp++;
        break;
    case 0x5e:
        S(float, 1) = (float)S(int, 1);
        break;
    case 0x5f:
        S(double, 1) = (double)S(int, 1);
        m_sp++;
        break;
    case 0x60:
        S(char, 1) = (char)S(float, 1);
        break;
    case 0x61:
        S(short, 1) = (short)S(float, 1);
        break;
    case 0x62:
        S(int, 1) = (int)S(float, 1);
        break;
    case 0x63:
        S(double, 1) = (double)S(float, 1);
        m_sp++;
        break;
    case 0x64:
        m_sp--;
        S(char, 1) = (char)S(double, 1);
        break;
    case 0x65:
        m_sp--;
        S(short, 1) = (short)S(double, 1);
        break;
    case 0x66:
        m_sp--;
        S(int, 1) = (int)S(double, 1);
        break;
    case 0x67:
        m_sp--;
        S(float, 1) = (float)S(double, 1);
        break;
    case 0x68:
        S(void *, 1) = malloc(S(int, 1));
        break;
    case 0x69:
        m_sp--;
        free(S(void *, 0));
        break;
    case 0x6a:
        S(char, 1) = ~S(char, 1);
        break;
    case 0x6b:
        S(short, 1) = ~S(short, 1);
        break;
    case 0x6c:
        S(int, 1) = ~S(int, 1);
        break;
    case 0x6d:
        S(char, 2) %= S(char, 1);
        m_sp--;
        break;
    case 0x6e:
        S(short, 2) %= S(short, 1);
        m_sp--;
        break;
    case 0x6f:
        S(int, 2) %= S(int, 1);
        m_sp--;
        break;
    case 0x70:
        S(char, 2) <<= S(char, 1);
        m_sp--;
        break;
    case 0x71:
        S(short, 2) <<= S(short, 1);
        m_sp--;
        break;
    case 0x72:
        S(int, 2) <<= S(int, 1);
        m_sp--;
        break;
    case 0x73:
        S(char, 2) >>= S(char, 1);
        m_sp--;
        break;
    case 0x74:
        S(short, 2) >>= S(short, 1);
        m_sp--;
        break;
    case 0x75:
        S(int, 2) >>= S(int, 1);
        m_sp--;
        break;
    case 0x76:
        S(char, 2) &= S(char, 1);
        m_sp--;
        break;
    case 0x77:
        S(short, 2) &= S(short, 1);
        m_sp--;
        break;
    case 0x78:
        S(int, 2) &= S(int, 1);
        m_sp--;
        break;
    case 0x79:
        S(char, 2) ^= S(char, 1);
        m_sp--;
        break;
    case 0x7a:
        S(short, 2) ^= S(short, 1);
        m_sp--;
        break;
    case 0x7b:
        S(int, 2) ^= S(int, 1);
        m_sp--;
        break;
    case 0x7c:
        S(char, 2) |= S(char, 1);
        m_sp--;
        break;
    case 0x7d:
        S(short, 2) |= S(short, 1);
        m_sp--;
        break;
    case 0x7e:
        S(int, 2) |= S(int, 1);
        m_sp--;
        break;
    case 0x7f:
        m_sp--;
        S(int, 1) /= S(int, 0);
        break;
    case 0x80:
        S(short, 1) = (short)S(char, 1);
        break;
    case 0x81:
        S(int, 1) = (int)S(char, 1);
        break;
    case 0x82:
        S(int, 1) = (int)S(short, 1);
        break;
    case 0x83:
        ((short *)m_stack)[m_sp - 1] &= 0xff;
        break;
    case 0x84:
        S(int, 1) &= 0xff;
        break;
    case 0x85:
        S(int, 1) &= 0xffff;
        break;
    case 0x86:
        {
            m_sp--;
            int k = S(s_SCRinstr *, 0) - m_code;
            m_stack[m_sp] = m_ip;
            m_sp++;
            m_stack[m_sp] = m_bp;
            m_sp++;
            m_bp = m_sp;
            m_ip = k - 1;
        }
        break;
    case 0x87:
        m_stack[m_sp] = (int)&m_code[in->m_a];
        m_sp++;
        break;
    case 0x88:
        {
            s_VarItem *f = &m_item[in->m_a];
            if (!f->m_value)
                return -2;
            int n = f->m_nArg;
            if (n == -1) {
                m_sp--;
                n = m_stack[m_sp];
            }
            int argSize = n * 4;
            __asm sub esp, argSize
            if (argSize > 0)
                SCR_PushArgs(&m_stack[m_sp - f->m_nRet - n], n, 0);
            SCR_Call(f->m_value, &m_stack[m_sp - f->m_nRet], f->m_retFloat, f->m_retSize);
            __asm add esp, argSize
            if (m_state == -999 || m_state == -2)
                return m_state;
            m_state = -3;
        }
        break;
    case 0x89:
        m_state = -999;
        return m_state;
    case 0x8a:
        m_sp--;
        S(int, 1) = S(unsigned char, 1) < S(unsigned char, 0);
        break;
    case 0x8b:
        m_sp--;
        S(int, 1) = S(unsigned short, 1) < S(unsigned short, 0);
        break;
    case 0x8c:
        m_sp--;
        S(int, 1) = S(unsigned int, 1) < S(unsigned int, 0);
        break;
    case 0x8d:
        m_sp--;
        S(int, 1) = S(unsigned char, 1) <= S(unsigned char, 0);
        break;
    case 0x8e:
        m_sp--;
        S(int, 1) = S(unsigned short, 1) <= S(unsigned short, 0);
        break;
    case 0x8f:
        m_sp--;
        S(int, 1) = S(unsigned int, 1) <= S(unsigned int, 0);
        break;
    case 0x90:
        m_sp--;
        S(int, 1) = S(unsigned char, 1) > S(unsigned char, 0);
        break;
    case 0x91:
        m_sp--;
        S(int, 1) = S(unsigned short, 1) > S(unsigned short, 0);
        break;
    case 0x92:
        m_sp--;
        S(int, 1) = S(unsigned int, 1) > S(unsigned int, 0);
        break;
    case 0x93:
        m_sp--;
        S(int, 1) = S(unsigned char, 1) >= S(unsigned char, 0);
        break;
    case 0x94:
        m_sp--;
        S(int, 1) = S(unsigned short, 1) >= S(unsigned short, 0);
        break;
    case 0x95:
        m_sp--;
        S(int, 1) = S(unsigned int, 1) >= S(unsigned int, 0);
        break;
    }
    m_ip++;
    return m_state;
}
