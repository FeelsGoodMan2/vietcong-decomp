// Mixed functions, part 8: grow types, saved static objects, slot highlighting, joining a local game.
#include <windows.h>
#include <string.h>

extern HANDLE g_heap;

class c_GAM_w8 {
public:
    void SetFlag(unsigned int f);                   // 0x100018f0
    void ClrFlag(unsigned int f);                   // 0x10001950
};
struct s_GAM_slot8 {
    void Clr(unsigned int f)
    {
        m_w->ClrFlag(f);
    }
    int _00[2];
    c_GAM_w8 *m_w;
};
struct s_GAM_slots8 {
    s_GAM_slot8 *Get(unsigned int i)
    {
        if (i >= m_num)
            return 0;
        return m_arr[i];
    }
    s_GAM_slot8 *GetCur()
    {
        if (m_other && m_cur < m_other->m_num)
            return m_other->m_arr[m_cur];
        return 0;
    }
    s_GAM_slots8 *m_other;
    unsigned int m_cur;
    s_GAM_slot8 **m_arr;
    int _0c;
    unsigned int m_num;
};
class c_GAM_slotWnd8 {
public:
    void Highlight(int on);                         // 0x100ea0f0

    int _00[24];
    s_GAM_slots8 *m_slots;          // +0x60
};

// FUNCTION: GAME 0x100ea0f0
void c_GAM_slotWnd8::Highlight(int on)
{
    s_GAM_slots8 *l = m_slots;
    for (unsigned int i = 0; i < l->m_num; i++) {
        if (i < l->m_num) {
            if (on) {
                l->Get(i)->m_w->SetFlag(0x20);
                l->Get(i)->m_w->ClrFlag(0x400);
            } else {
                l->Get(i)->m_w->ClrFlag(0x20);
                l->Get(i)->m_w->ClrFlag(0x400);
            }
        }
    }
    m_slots->GetCur()->m_w->ClrFlag(0x20);
}

class c_Vector3 {
public:
    float x, y, z;
};
__declspec(dllimport) void COM_SHM_InitPos(c_Vector3 *p);
__declspec(dllimport) float COM_SHM_IsLightActive(unsigned char n);

struct s_GAM_growPt {
    c_Vector3 m_pos;
    int m_0c;
    int m_10;
    float m_light;
};
class c_GAM_growSet {
public:
    void Load(int id, char *buf, unsigned int *pos); // 0x100dc170
    int m_id;
    unsigned int m_num;
    s_GAM_growPt *m_pts;
};

// STUB: GAME 0x100dc170 scratch register rotation in the light sample copy
void c_GAM_growSet::Load(int id, char *buf, unsigned int *pos)
{
    m_id = id;
    m_num = *(unsigned int *)(buf + *pos);
    *pos += 4;
    m_pts = (s_GAM_growPt *)HeapAlloc(g_heap, 0, m_num * sizeof(s_GAM_growPt));
    for (unsigned int i = 0; i < m_num; i++) {
        m_pts[i].m_pos = *(c_Vector3 *)(buf + *pos);
        *pos += 12;
        m_pts[i].m_0c = *(int *)(buf + *pos);
        *pos += 4;
        m_pts[i].m_10 = *(int *)(buf + *pos);
        *pos += 4;
        float f = *(float *)(buf + *pos);
        *pos += 4;
        if (f < 0.0f) {
            s_GAM_growPt *q = &m_pts[i];
            c_Vector3 v = q->m_pos;
            v.z += 1.2f;
            COM_SHM_InitPos(&v);
            f = COM_SHM_IsLightActive(0xff);
        }
        m_pts[i].m_light = f;
    }
}

struct s_COM_GROW_type;
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) void *BF_FileOpen(char *name, unsigned long mode);
__declspec(dllimport) unsigned __int64 BF_FileSize(void *f);
__declspec(dllimport) unsigned long BF_FileRead(void *f, void *buf, unsigned long n);
__declspec(dllimport) void BF_FileClose(void *f);
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_GROW_LoadTypes(unsigned long n, char *buf, unsigned long &pos);
__declspec(dllimport) s_COM_GROW_type *COM_GROW_GetType(unsigned long i);

class s_GAM_ent40c {
public:
    unsigned int Load(s_COM_GROW_type *t, char *buf, unsigned long *pos); // 0x100dbd00
    int _00[16];
};
extern unsigned int g_1071ba88;
extern s_GAM_ent40c g_106c91e8[1];

// FUNCTION: GAME 0x100dbbe0
unsigned int GAM_LoadGrow(char *name)
{
    unsigned long pos;
    unsigned int r;
    if (!BF_FileExist(name))
        return 1;
    void *f = BF_FileOpen(name, 0);
    unsigned int size = (unsigned int)BF_FileSize(f);
    char *buf = (char *)HeapAlloc(g_heap, 0, size);
    BF_FileRead(f, buf, size);
    BF_FileClose(f);
    pos = 0;
    r = 1;
    if (*(unsigned int *)buf != r) {
        LG(3, "Grow.dat different version: %d ( current: %d)", *(int *)buf, r);
    } else {
        pos += 4;
        g_1071ba88 = *(unsigned int *)(buf + pos);
        pos += 4;
        COM_GROW_LoadTypes(g_1071ba88, buf, pos);
        for (unsigned int i = 0; i < g_1071ba88; i++) {
            r = g_106c91e8[i].Load(COM_GROW_GetType(i), buf, &pos);
            if (r > 0 && r <= 2)
                goto end;
        }
        if (size != pos)
            COM_message("Grow Load error, contact Erik");
        r = 0;
    }
end:
    if (buf)
        HeapFree(g_heap, 0, buf);
    return r;
}

struct s_PHS_do_static {
    int m_00;
    int _04[6];
};
struct s_PHS_body8 {
    int _00;
    int m_04;
    float m_08;
    float m_0c;
    s_PHS_do_static m_cur;          // +0x10
    s_PHS_do_static m_new;          // +0x2c
};
class c_PHS_do {
public:
    int _00[3];
    s_PHS_body8 *m_body;
};
__declspec(dllimport) void PHS_GetObjectStatic(c_PHS_do *o, s_PHS_do_static *s);
__declspec(dllimport) void PHS_SetObjectStatic(c_PHS_do *o, s_PHS_do_static *a, s_PHS_do_static *b, float t);

struct s_GAM_2a8e {
    int m_00;
    int m_04;
    int m_08;
    int _0c[3];
    c_PHS_do *m_do;                 // +0x18
    int _1c[4];
    unsigned int m_size;            // +0x2c
    void *m_data;
    int m_34;
    int m_38;
};
extern s_GAM_2a8e **g_106ad2a8;
extern unsigned int g_106aff10;
s_GAM_2a8e *GAM_AddObject8(int a, int b, int c, int d, void *e, int f, int g, int h, int i, int j, int k, int l,
                           int m, int n);           // 0x100cc2c0

// FUNCTION: GAME 0x100cf700
void GAM_SaveStatics(char *buf, unsigned int *num, unsigned int *size)
{
    unsigned int pos = 0;
    unsigned int n = 0;
    for (unsigned int i = 0; i < g_106aff10; i++) {
        if (g_106ad2a8[i]->m_34)
            continue;
        n++;
        *(int *)(buf + pos) = g_106ad2a8[i]->m_04;
        pos += 4;
        *(int *)(buf + pos) = g_106ad2a8[i]->m_08;
        pos += 4;
        *(int *)(buf + pos) = g_106ad2a8[i]->m_00;
        pos += 4;
        *(int *)(buf + pos) = g_106ad2a8[i]->m_size;
        pos += 4;
        if (g_106ad2a8[i]->m_size > 0) {
            memcpy(buf + pos, g_106ad2a8[i]->m_data, g_106ad2a8[i]->m_size);
            pos += g_106ad2a8[i]->m_size;
        }
        s_PHS_do_static s;
        PHS_GetObjectStatic(g_106ad2a8[i]->m_do, &s);
        s.m_00 = g_106ad2a8[i]->m_do->m_body->m_04;
        *(s_PHS_do_static *)(buf + pos) = s;
        pos += sizeof(s_PHS_do_static);
    }
    *size = pos;
    *num = n;
}

// STUB: GAME 0x100cf820 data pointer computed before the test of the second argument in the original
int GAM_LoadStatics(char *buf, s_GAM_2a8e *old)
{
    char *start = buf;
    unsigned int n = *(unsigned int *)(buf + 1);
    buf += 5;
    for (unsigned int i = 0; i < n; i++) {
        int a = *(int *)buf;
        buf += 4;
        int b = *(int *)buf;
        buf += 4;
        int c = *(int *)buf;
        buf += 4;
        int size = *(int *)buf;
        buf += 4;
        s_GAM_2a8e *o = old;
        char *data;
        if (size)
            data = buf;
        else
            data = 0;
        if (!o) {
            o = GAM_AddObject8(b, a, 0, size, data, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            o->m_00 = c;
            o->m_do->m_body->m_08 = 10.0f;
            o->m_do->m_body->m_0c = 1.0f;
            buf += size;
            s_PHS_do_static *st = &o->m_do->m_body->m_new;
            *st = *(s_PHS_do_static *)buf;
            o->m_do->m_body->m_cur = *st;
            PHS_SetObjectStatic(o->m_do, (s_PHS_do_static *)buf, (s_PHS_do_static *)buf, 1.0f);
            o->m_38 = 1;
        } else
            buf += size;
        buf += sizeof(s_PHS_do_static);
    }
    return buf - start;
}

struct t_NetGameInit {
    int _00[3];
    char *m_name;
};
struct s_GAM_netcfg {
    int _00[5];
    int m_14;
    int _18[8];
};
__declspec(dllimport) unsigned int NET_JoinGameLocal(void *net, t_NetGameInit *g);
__declspec(dllimport) void COM_INFW_SetText(char *fmt, ...);
void GAM_1010b640(s_GAM_netcfg *c);                 // 0x1010b640
int GAM_NetStart8(int kind);                        // 0x1014caa0
extern int g_1020da7c;
extern int g_107c0f40[0x1f];
extern int g_107bddf4;
extern int g_107c0f58;
extern int *g_107c0fa0;
extern void *g_1020da84;
extern unsigned int g_107ae998;
extern int g_10777d28;
// GLOBAL: GAME 0x1079e1f4
int g_1079e1f4[0x100];
// GLOBAL: GAME 0x107c0f60
char g_107c0f60;
// GLOBAL: GAME 0x107c0fb8
int g_107c0fb8;

// FUNCTION: GAME 0x1014d1c0
int GAM_JoinLocal(t_NetGameInit *g)
{
    s_GAM_netcfg c;
    if (!GAM_NetStart8(g_1020da7c))
        return 0;
    memset(g_107c0f40, 0, sizeof(g_107c0f40));
    memset(g_1079e1f4, 0, sizeof(g_1079e1f4));
    g_107c0f58 = g_107bddf4 ? 11 : 1;
    g_107c0f60 = 0;
    g_107c0fa0 = 0;
    memset(&c, 0, sizeof(c));
    GAM_1010b640(&c);
    g_107c0fb8 = c.m_14;
    if (g->m_name) {
        HeapFree(g_heap, 0, g->m_name);
        g->m_name = 0;
    }
    g->m_name = "client";
    COM_INFW_SetText("Joining game");
    g_107ae998 = NET_JoinGameLocal(g_1020da84, g);
    g->m_name = 0;
    if (g_107ae998 != 0 && g_107ae998 != 0x10b && g_107ae998 != 10) {
        LG(1, "NET_JoinGameLocal");
        return 0;
    }
    if (!g_10777d28)
        g_107c0f58 = 8;
    LG(13, "NET_JoinGameLocal ok");
    return 1;
}
