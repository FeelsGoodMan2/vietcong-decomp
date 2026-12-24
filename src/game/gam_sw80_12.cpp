// Console: the server settings commands (and the voice chat switch of a client).
#include <stdio.h>

__declspec(dllimport) void CNS_AddTxt(char *txt);
__declspec(dllimport) unsigned long NSP_Server_Close();
__declspec(dllimport) unsigned long NSP_Client_Close();

struct s_CNS_execommand {
    int m_id;
    int m_arg[8];
};
class c_GAM_nspClient {
public:
    unsigned long Init();                           // 0x1016db30
};

void GAM_CliSend(int id, char *buf, int len, int rel, float d);             // 0x1014b640
int GAM_1014b800(int to, void *buf, int len, int b, int c);                 // 0x1014b800
void GAM_NSP_ServerInit(int a);                                             // 0x1014d7b0
void GAM_1014ea80(int id, int a);                                           // 0x1014ea80
int GAM_SrvUpdate(int a, int b, int c, int d, int e);                      // 0x101602b0
void GAM_10166440(int to, char a, char b, int send, int local);             // 0x10166440
void GAM_101664a0(int to, char a, int b);                                   // 0x101664a0
void GAM_10166550(int to, char a, char *s);                                 // 0x10166550

extern char *g_1020bd90[];
extern int g_1020da7c;
extern void *g_1020da84;
extern int g_107776f4;
extern int g_10777d88, g_10777d8c, g_10777d90, g_10777da0;
extern unsigned int g_10777ee8, g_10777efc, g_10777f00, g_10777f14;
extern unsigned int g_10777f1c, g_10777f20, g_10777f24, g_10777f28, g_10777f2c;
extern unsigned int g_10777f44;
extern int g_10777f48, g_10777f4c;
extern unsigned int g_10778098;
extern unsigned int g_107792b0, g_107792b4, g_107792b8, g_107792bc, g_107792c0;
extern unsigned int g_10779300, g_10779304, g_10779308, g_1077930c, g_10779310;
extern unsigned int g_1079ca30;                     // vote flags (first word of the vote object)
extern int *g_107c0fa0;
extern int g_107c0fb8;
extern int g_1080d608;

#pragma pack(push, 1)
struct s_GAM_msg58 {
    char m_type, m_1, m_2;
    int m_3;
    int m_7;
    int m_11;
};
#pragma pack(pop)

#define GAM_LIMIT80(code, a, b, c)          \
    {                                       \
        unsigned int v = cmd->m_arg[1];     \
        if (v >= 0x40)                      \
            v = 0x40;                       \
        a = v;                              \
        b = v;                              \
        c = v;                              \
        GAM_1014ea80(2, 1);                 \
        GAM_10166440(2, code, v, 1, 1);     \
        return 1;                           \
    }

// STUB: GAME 0x10142a80 register choice in packet build and cases
int GAM_10142a80(s_CNS_execommand *cmd, int srv, int to)
{
    char buf[0x100];
    union {
        char raw[0x64];
        s_GAM_msg58 m;
    } msg;
    char pkt[4];
    if (cmd->m_arg[0] != 0x16) {
        if (!srv) {
            if (to && cmd->m_id) {
                msg.m.m_type = 0x58;
                msg.m.m_1 = 2;
                msg.m.m_2 = 0;
                msg.m.m_3 = cmd->m_id;
                msg.m.m_7 = cmd->m_arg[0];
                msg.m.m_11 = cmd->m_arg[1];
                GAM_CliSend(to, msg.raw, 0xf, 1, 0.0f);
            }
            return 1;
        }
        switch (cmd->m_arg[0]) {
        case 0:
            g_10777da0 = cmd->m_arg[1] != 0;
            GAM_1014ea80(2, 1);
            GAM_10166440(2, 2, cmd->m_arg[1] != 0, 1, 1);
            return 1;
        case 1:
            g_10777d90 = cmd->m_arg[1] != 0;
            GAM_10166440(2, 3, cmd->m_arg[1] != 0, 1, 1);
            return 1;
        case 2:
            g_10777d88 = cmd->m_arg[1] != 0;
            GAM_1014ea80(2, 1);
            GAM_10166440(2, 4, cmd->m_arg[1] != 0, 1, 1);
            return 1;
        case 3:
            g_10777d8c = cmd->m_arg[1] != 0;
            GAM_1014ea80(2, 1);
            GAM_10166440(2, 5, cmd->m_arg[1] != 0, 1, 1);
            return 1;
        case 4:
            if (cmd->m_arg[1])
                g_10778098 |= 8;
            else
                g_10778098 &= ~8;
            GAM_1014ea80(2, 1);
            GAM_10166440(2, 0x1e, cmd->m_arg[1] != 0, 1, 1);
            return 1;
        case 5:
            GAM_LIMIT80(6, g_10777f1c, g_107792bc, g_1077930c)
        case 6:
            GAM_LIMIT80(7, g_10777f20, g_107792b8, g_10779308)
        case 7:
            GAM_LIMIT80(8, g_10777f24, g_107792b4, g_10779304)
        case 8:
            GAM_LIMIT80(9, g_10777f28, g_107792c0, g_10779310)
        case 9:
            GAM_LIMIT80(0xa, g_10777f2c, g_107792b0, g_10779300)
        case 12: {
            unsigned int v = cmd->m_arg[1];
            if (v >= 0x14)
                v = 0x14;
            else if (v && v <= 2)
                v = 2;
            g_10777f00 = v;
            GAM_10166440(2, 0xb, v, 1, 1);
            return 1;
        }
        case 13: {
            unsigned int v = cmd->m_arg[1];
            if (v >= 0x2ee)
                v = 0x2ee;
            else if (v && v <= 0x32)
                v = 0x32;
            g_10777efc = v;
            GAM_101664a0(2, 0xc, v);
            return 1;
        }
        case 14:
            if (!cmd->m_arg[1]) {
                g_1079ca30 |= 1;
                g_10777f48 = 0;
            } else {
                g_1079ca30 &= ~1;
                g_10777f48 = 1;
            }
            GAM_10166440(2, 0x23, (char)cmd->m_arg[1], 1, 1);
            return 1;
        case 15:
            if (!cmd->m_arg[1]) {
                g_1079ca30 |= 2;
                g_10777f4c = 0;
            } else {
                g_1079ca30 &= ~2;
                g_10777f4c = 1;
            }
            GAM_10166440(2, 0x24, (char)cmd->m_arg[1], 1, 1);
            return 1;
        case 16:
            switch (cmd->m_arg[1]) {
            case 0:
                g_10778098 &= ~0x300;
                break;
            case 1:
                g_10778098 = (g_10778098 & ~0x200) | 0x100;
                break;
            case 2:
                g_10778098 = (g_10778098 & ~0x100) | 0x200;
                break;
            default:
                return 1;
            }
            GAM_1014ea80(2, 1);
            GAM_10166440(2, 0x27, (char)cmd->m_arg[1], 1, 1);
            return 1;
        case 17:
            if (cmd->m_arg[1])
                g_10778098 |= 0x20;
            else
                g_10778098 &= ~0x20;
            GAM_1014ea80(2, 1);
            GAM_10166440(2, 0x28, (char)cmd->m_arg[1], 1, 1);
            return 1;
        case 18:
            if (!cmd->m_arg[1])
                g_10778098 |= 0x40;
            else
                g_10778098 &= ~0x40;
            GAM_1014ea80(2, 1);
            GAM_10166440(2, 0x29, (char)cmd->m_arg[1], 1, 1);
            return 1;
        case 19: {
            unsigned int v = cmd->m_arg[1];
            if (v > 3)
                v = 3;
            g_10777ee8 = v;
            g_1080d608 = v;
            GAM_10166440(2, 0x2c, v, 1, 1);
            return 1;
        }
        case 20: {
            unsigned int v = cmd->m_arg[1];
            if (v > 0x5a)
                v = 0x5a;
            else if (v < 5)
                v = 0;
            g_10777f14 = v;
            GAM_10166440(2, 0x2d, v, 1, 1);
            return 1;
        }
        case 21:
            if (cmd->m_arg[1] != g_10777f44) {
                NSP_Server_Close();
                g_10777f44 = cmd->m_arg[1];
                if (g_10777f44)
                    GAM_NSP_ServerInit(0xa0);
                sprintf(buf, "Server Voice chat changed : %s", g_1020bd90[g_10777f44]);
                GAM_10166550(2, 0x17, buf);
                if (!g_1020da84)
                    CNS_AddTxt(buf);
                pkt[0] = (char)0x8c;
                pkt[1] = (char)g_10777f44;
                GAM_1014b800(2, pkt, 2, 1, 0);
                GAM_SrvUpdate(0, 0, 0, 1, 1);
            }
            return 1;
        default:
            return 0;
        }
    }
    if (g_1020da7c == 2) {
        CNS_AddTxt("Voice chat is not available in single player");
        return 1;
    }
    if (g_107776f4) {
        CNS_AddTxt("Voice chat is not available with disabled sounds");
        return 1;
    }
    g_107c0fb8 = cmd->m_arg[1] != 0;
    if (g_107c0fb8)
        CNS_AddTxt("Voice chat is enabled");
    else
        CNS_AddTxt("Voice chat is disabled");
    if (g_107c0fa0 && *g_107c0fa0) {
        NSP_Client_Close();
        if (cmd->m_arg[1])
            ((c_GAM_nspClient *)g_107c0fa0)->Init();
    }
    return 1;
}
