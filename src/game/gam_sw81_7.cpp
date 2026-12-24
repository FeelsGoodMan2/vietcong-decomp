// Swarm worker 81: console/help command dispatcher.
#include <windows.h>

void GAM_CopyMem(void *dst, const void *src, unsigned int n); // 0x100231b0
int GAM_StrLen(const char *s);                      // 0x10023340
int GAM_StrToInt(char *s);                          // 0x100eaa50
unsigned int GAM_TokenLen(const char *s);           // 0x100ea210
unsigned int GAM_TokLen(char *s);                   // 0x100ea260
extern int g_1071bac4, g_1071bb30;

__forceinline unsigned int SW81_TokenLen(const char *s)
{
    unsigned int i = 0;
    unsigned int n = GAM_StrLen(s);
    while ((i < n && (s[i] == ' ' || s[i] == '=' || s[i] == '"')) || s[i] == '(' || s[i] == ')' || s[i] == ',')
        i++;
    return i;
}
__forceinline unsigned int SW81_TokLen(char *s)
{
    unsigned int i = 0;
    unsigned int n = GAM_StrLen(s);
    for (; i < n; i++) {
        char c = s[i];
        if (c == ' ' || c == '"' || c == ',' || c == ')')
            break;
    }
    return i;
}

class c_GAM_console {
public:
    int Exec(int id, char *arg, int star);          // 0x100e98b0
    void Func_100e9630(int kind, char *s);          // 0x100e9630
    void *Load(char *name, int a, int b);           // 0x100e9320 (c_GAM_helpFile)
    int ParseRef(char *s);                          // 0x100e9470 (c_GAM_helpFile)
    int _00[0x16];
    int m_58;
    int _5c[0x10];
    int m_9c;                                       // +0x9c
    int m_a0;
    int _a4[2];
    int m_ac;
    int m_b0;
    int m_b4;
    int m_b8;
    int m_bc;
    int m_c0;
    int m_c4;
};

inline int SW81_Scale(unsigned int v, int g, float k)
{
    float a = (float)v;
    return (int)(a * (g * k));
}
#define LOAD_ARG(id) Load(arg + SW81_TokenLen(arg), id, star)
#define GET_NUM(len)                                \
    char *s = arg;                                  \
    s += GAM_TokenLen(arg);                         \
    unsigned int n = len(s);                        \
    char buf[260];                                  \
    GAM_CopyMem(buf, s, n);                         \
    buf[n] = 0;
#define SCALED(m, len, g, k)                        \
    {                                               \
        GET_NUM(len)                                \
        unsigned int v = GAM_StrToInt(buf);         \
        m = (int)((float)v * ((float)g * k));                   \
    }

// STUB: GAME 0x100e98b0 esi/edi roles in the number parsing and x87 order of the scale, logic complete (87 % aligned)
int c_GAM_console::Exec(int id, char *arg, int star)
{
    switch ((unsigned int)id) {
    case 0x1000b:
        Func_100e9630(3, arg);
        break;
    case 0x1000a:
        Func_100e9630(2, arg);
        break;
    case 0x10000:
        m_58 = 1;
        break;
    case 0x1000c:
        Func_100e9630(1, arg);
        break;
    case 0x20000:
        m_58 = 2;
        break;
    case 0x20010:
        LOAD_ARG(id);
        break;
    case 0x21000:
        SCALED(m_9c, GAM_TokLen, g_1071bb30, 0.00124999997f)
        break;
    case 0x20fff:
        LOAD_ARG(0x20fff);
        break;
    case 0x24000:
        SCALED(m_b0, GAM_TokLen, g_1071bac4, 0.00166666671f)
        break;
    case 0x23000:
        SCALED(m_ac, GAM_TokLen, g_1071bb30, 0.00124999997f)
        break;
    case 0x22000:
        SCALED(m_a0, GAM_TokLen, g_1071bac4, 0.00166666671f)
        break;
    case 0x25000:
        SCALED(m_b8, SW81_TokLen, g_1071bb30, 0.00124999997f)
        break;
    case 0x27000: {
        GET_NUM(GAM_TokLen)
        m_b4 = GAM_StrToInt(buf);
        break;
    }
    case 0x26000:
        SCALED(m_bc, GAM_TokLen, g_1071bac4, 0.00166666671f)
        break;
    case 0x28000:
        SCALED(m_c0, GAM_TokLen, g_1071bac4, 0.00166666671f)
        break;
    case 0x29000: {
        GET_NUM(SW81_TokLen)
        m_c4 = GAM_StrToInt(buf);
        break;
    }
    case 0x2f001:
    case 0x2f002:
    case 0x2f003:
    case 0x2f004:
    case 0x2f005:
    case 0x2f006:
    case 0x2f007:
    case 0x2f008:
    case 0x2f009:
    case 0x2f00a:
        LOAD_ARG(id);
        break;
    case 0x2000d:
    case 0x2000e:
    case 0x2000f:
    case 0x20001:
    case 0x20002:
    case 0x20003:
    case 0x20004:
    case 0x20005:
    case 0x20006:
    case 0x20007:
    case 0x20008:
    case 0x20009:
    case 0x2000a:
    case 0x2000b:
    case 0x20020:
    case 0x20021:
    case 0x20022:
    case 0x20023:
    case 0x20025:
    case 0x20026:
    case 0x20027:
    case 0x20028:
    case 0x20029:
    case 0x20030:
    case 0x20031:
    case 0x21f00:
    case 0x2ff00:
    case 0x2ff01:
    case 0x2ff02:
    case 0x2ff03:
        LOAD_ARG(id);
        break;
    case 0x2fff1:
    case 0x2fff2:
    case 0x2fff3:
    case 0x2fff4:
    case 0x2fff5:
    case 0x2fff6:
    case 0x2fff7:
    case 0x2fff8:
    case 0x2fff9:
        LOAD_ARG(id);
        break;
    case 0x30001:
        ParseRef(arg);
        break;
    case 0x30000:
        m_58 = 3;
        break;
    default:
        return 0;
    }
    return 1;
}
