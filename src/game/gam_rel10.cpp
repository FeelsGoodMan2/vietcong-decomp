// Mixed functions, part 10: download state reset, message queue, name list removal, tree items, reloading.
#include <windows.h>
#include <stdio.h>
#include <string.h>

extern HANDLE g_heap;
void GAM_CopyMem(void *dst, const void *src, unsigned int n); // 0x100231b0
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int ED_StrICmp(const char *a, const char *b);       // 0x101d6700
int GAM_FClose(void *f);                            // 0x101d5cc2
__declspec(dllimport) void COM_LDR_Download_Release();
__declspec(dllimport) void BF_FileClose(void *f);

#define GAM_FREE(p) \
    if (p) { \
        HeapFree(g_heap, 0, p); \
        p = 0; \
    }

class c_GAM_download {
public:
    void Reset();                                   // 0x1016c090
    void DeletePartial();                           // 0x1016cfb0

    int m_00;
    int _04[2];
    int m_0c;
    int m_10;
    void *m_14;
    int m_18;
    int m_1c;
    int _20[4];
    void **m_30;
    void **m_34;
    void *m_38;
    void *m_3c;
    unsigned int m_40;
    unsigned int m_44;
    void *m_48;
    int _4c[2];
    void *m_54;
    void (*m_58)(int, int);
};

// FUNCTION: GAME 0x1016c090
void c_GAM_download::Reset()
{
    if (!m_00)
        COM_LDR_Download_Release();
    if (m_58) {
        m_58(m_0c, 0);
        m_58 = 0;
    }
    if (m_48) {
        BF_FileClose(m_48);
        m_48 = 0;
    }
    if (m_54) {
        GAM_FClose(m_54);
        m_54 = 0;
        if (m_44 < m_40)
            DeletePartial();
    }
    m_10 = 0;
    m_0c = 0;
    GAM_FREE(m_14)
    m_18 = 0;
    m_1c = 0;
    for (unsigned int i = 0; i < m_40; i++) {
        GAM_FREE(m_30[i])
        GAM_FREE(m_34[i])
    }
    GAM_FREE(m_30)
    GAM_FREE(m_34)
    GAM_FREE(m_38)
    GAM_FREE(m_3c)
}

struct s_GAM_msgEnt {
    unsigned int m_size;
    int m_04;
    int m_08;
    unsigned int m_pos;
    int _10;
};
class c_GAM_msgQueue {
public:
    void Add(void *data, unsigned int size, int a, int b); // 0x1016de90

    int _00[4];
    char *m_buf;                    // +0x10
    unsigned int m_max;
    unsigned int m_len;
    s_GAM_msgEnt *m_ent;
    unsigned int m_maxEnt;
    unsigned int m_num;
};

// FUNCTION: GAME 0x1016de90
void c_GAM_msgQueue::Add(void *data, unsigned int size, int a, int b)
{
    unsigned int n = size + m_len;
    if (n > m_max) {
        if (n & 0xfff)
            n = (n & 0xfffff000) + 0x1000;
        m_max = n;
        char *p = (char *)HeapAlloc(g_heap, 0, n);
        GAM_CopyMem(p, m_buf, m_len);
        GAM_FREE(m_buf)
        m_buf = p;
    }
    if (m_num >= m_maxEnt) {
        m_maxEnt += 10;
        s_GAM_msgEnt *p = (s_GAM_msgEnt *)HeapAlloc(g_heap, 0, m_maxEnt * sizeof(s_GAM_msgEnt));
        GAM_CopyMem(p, m_ent, (m_maxEnt - 10) * sizeof(s_GAM_msgEnt));
        GAM_FREE(m_ent)
        m_ent = p;
    }
    s_GAM_msgEnt *e = &m_ent[m_num];
    GAM_ZeroMem(e, sizeof(s_GAM_msgEnt));
    e->m_04 = a;
    e->m_08 = b;
    e->m_pos = m_len;
    e->m_size = size;
    GAM_CopyMem(m_buf + e->m_pos, data, size);
    m_num++;
    m_len += size;
}

struct s_GAM_nameSet {
    int m_id;
    int _04[2];
    int m_num;
    char **m_names;
};
class c_GAM_nameSets {
public:
    int Remove(char *name);                         // 0x100a5210

    int m_dirty;
    int _04[0x100];
    int m_404;
    int _408[0x11f];
    int m_884;
    int _888;
    s_GAM_nameSet *m_88c;
};

// FUNCTION: GAME 0x100a5210
int c_GAM_nameSets::Remove(char *name)
{
    if (name) {
        for (int i = 0; i < m_884; i++) {
            if (m_88c[i].m_id == m_404) {
                for (int j = 0; j < m_88c[i].m_num; j++) {
                    if (!ED_StrICmp(name, m_88c[i].m_names[j])) {
                        GAM_FREE(m_88c[i].m_names[j])
                        if (j < m_88c[i].m_num - 1)
                            m_88c[i].m_names[j] = m_88c[i].m_names[m_88c[i].m_num - 1];
                        m_88c[i].m_num--;
                        m_dirty = 1;
                        return 0;
                    }
                }
            }
        }
    }
    return 0;
}

struct _collision_design_template;
struct s_SPO_Location;
__declspec(dllimport) void *COM_SPO_InsertItem(void *it, void *o, _collision_design_template *t, s_SPO_Location *l);

class c_GAM_iface {
public:
    virtual void v000();
    virtual void v004();
    virtual void v008();
    virtual void v00c();
    virtual void v010();
    virtual void v014();
    virtual void v018();
    virtual void v01c();
    virtual void v020();
    virtual void v024();
    virtual void v028();
    virtual void v02c();
    virtual void v030();
    virtual void v034();
    virtual void v038();
    virtual void v03c();
    virtual void v040();
    virtual void v044();
    virtual void v048();
    virtual void v04c();
    virtual void v050();
    virtual void v054();
    virtual void v058();
    virtual void v05c();
    virtual void v060();
    virtual void v064();
    virtual void v068();
    virtual void v06c();
    virtual void v070();
    virtual void v074();
    virtual void v078();
    virtual void v07c();
    virtual void v080();
    virtual void v084();
    virtual void v088();
    virtual void v08c();
    virtual void v090();
    virtual void v094();
    virtual void v098();
    virtual void v09c();
    virtual void v0a0();
    virtual void v0a4();
    virtual void v0a8();
    virtual void v0ac();
    virtual void v0b0();
    virtual void v0b4();
    virtual void v0b8();
    virtual void v0bc();
    virtual void v0c0();
    virtual void v0c4();
    virtual void v0c8();
    virtual void v0cc();
    virtual void v0d0();
    virtual void v0d4();
    virtual void v0d8();
    virtual void v0dc();
    virtual void v0e0();
    virtual void v0e4();
    virtual void v0e8();
    virtual void v0ec();
    virtual void v0f0();
    virtual void v0f4();
    virtual void v0f8();
    virtual void v0fc();
    virtual void v100();
    virtual void v104();
    virtual void v108();
    virtual void v10c();
    virtual void v110();
    virtual void v114();
    virtual void v118();
    virtual void v11c();
    virtual void v120();
    virtual void v124();
    virtual void v128();
    virtual void v12c();
    virtual void v130();
    virtual void v134();
    virtual void v138();
    virtual void v13c();
    virtual void v140();
    virtual void v144();
    virtual void v148();
    virtual void v14c();
    virtual void v150();
    virtual void v154();
    virtual void v158();
    virtual void v15c();
    virtual void v160();
    virtual void v164();
    virtual void v168();
    virtual void v16c();
    virtual void v170();
    virtual void v174();
    virtual void v178();
    virtual void v17c();
    virtual void v180();
    virtual void v184();
    virtual void v188();
    virtual void v18c();
    virtual void v190();
    virtual void v194();
    virtual void v198();
    virtual void v19c();
    virtual void v1a0();
    virtual void v1a4();
    virtual void v1a8();
    virtual void v1ac();
    virtual void v1b0();
    virtual void v1b4();
    virtual void v1b8();
    virtual void v1bc();
    virtual void v1c0();
    virtual void v1c4();
    virtual void v1c8();
    virtual void v1cc();
    virtual void v1d0();
    virtual void v1d4();
    virtual void v1d8();
    virtual void v1dc();
    virtual void v1e0();
    virtual void v1e4();
    virtual void v1e8();
    virtual void v1ec();
    virtual void v1f0();
    virtual void v1f4();
    virtual void v1f8();
    virtual void v1fc();
    virtual void v200();
    virtual void v204();
    virtual void v208();
    virtual void v20c();
    virtual void v210();
    virtual void v214();
    virtual void v218();
    virtual void v21c();
    virtual void v220();
    virtual void v224();
    virtual void v228();
    virtual void v22c();
    virtual void v230();
    virtual void v234();
    virtual void v238();
    virtual void v23c();
    virtual void v240();
    virtual void v244();
    virtual void v248();
    virtual void v24c();
    virtual void v250();
    virtual void v254();
    virtual void v258();
    virtual void v25c();
    virtual void v260();
    virtual void v264();
    virtual void v268();
    virtual void v26c();
    virtual void v270();
    virtual void v274();
    virtual void v278();
    virtual void v27c();
    virtual void v280();
    virtual void v284();
    virtual void v288();
    virtual void v28c();
    virtual void v290();
    virtual void v294();
    virtual void v298();
    virtual void v29c();
    virtual void v2a0();
    virtual void v2a4();
    virtual void v2a8();
    virtual void v2ac();
    virtual void v2b0();
    virtual void v2b4();
    virtual void v2b8();
    virtual void v2bc();
    virtual void v2c0();
    virtual void v2c4();
    virtual void v2c8();
    virtual void v2cc();
    virtual void v2d0();
    virtual void v2d4();
    virtual void v2d8();
    virtual void v2dc();
    virtual void v2e0();
    virtual void v2e4();
    virtual void v2e8();
    virtual void AddItem(void *o, void *it);        // +0x2ec
    virtual void v2f0();
    virtual void Enable(void *o, int on);           // +0x2f4
};
extern c_GAM_iface *g_1077748c;

struct s_GAM_itemLink {
    void *m_it;
    s_GAM_itemLink *m_next;
};
struct s_GAM_spo {
    int _00;
    void *m_04;
    _collision_design_template *m_08;
    int m_0c;
};
struct s_GAM_treeObj {
    int _00[15];
    s_GAM_itemLink *m_3c;
    s_GAM_spo *m_40;
};
struct s_GAM_treeNod {
    int _00[26];
    unsigned int m_68;
    s_GAM_treeNod **m_6c;
    int _70[3];
    int m_7c;
    s_GAM_treeObj *m_80;
};

// FUNCTION: GAME 0x1004b760
void GAM_TreeAddItem(s_GAM_treeNod *n, void *it)
{
    if (n->m_7c == 1) {
        s_GAM_treeObj *o = n->m_80;
        if (o) {
            s_GAM_itemLink *l;
            for (l = o->m_3c; l; l = l->m_next)
                if (l->m_it == it)
                    break;
            if (!l) {
                if (o->m_40)
                    o->m_40->m_04 = COM_SPO_InsertItem(it, o, o->m_40->m_08, (s_SPO_Location *)&o->m_40->m_0c);
                l = (s_GAM_itemLink *)HeapAlloc(g_heap, 0, sizeof(s_GAM_itemLink));
                l->m_it = it;
                l->m_next = o->m_3c;
                o->m_3c = l;
            }
        }
    } else if (n->m_7c == 7) {
        if (n->m_80) {
            g_1077748c->Enable(n->m_80, 1);
            g_1077748c->AddItem(n->m_80, it);
        }
    }
    for (unsigned int i = 0; i < n->m_68; i++)
        GAM_TreeAddItem(n->m_6c[i], it);
}

class c_GAM_ammoPl {
public:
    void RemoveAmmo(short type, short count);        // 0x10188360
    short GetAmmo(short type);                      // 0x101883a0
};
struct s_GAM_wpnDef10 {
    int _00[4];
    short m_slot;
    short _12;
    int _14[44];
};
struct s_GAM_magDef {
    short m_size;
    short m_type;
    int _04[12];
};
struct s_GAM_wpnInfo {
    int _00[42];
    s_GAM_magDef m_a8[2];
    int _110;
    s_GAM_wpnDef10 *m_114;
};
class c_GAM_wpn10 {
public:
    void Reload(unsigned int n);                    // 0x101c9920

    s_GAM_wpnInfo *m_00;
    c_GAM_ammoPl *m_04;
    int _08[9];
    int m_2c;
    int _30[3];
    short m_3c[4];
};

// FUNCTION: GAME 0x101c9920
void c_GAM_wpn10::Reload(unsigned int n)
{
    int slot = m_00->m_114[m_2c].m_slot;
    short k = m_00->m_a8[slot].m_size - m_3c[slot];
    if (n > 0 && k > (short)n)
        k = (short)n;
    short type = m_00->m_a8[slot].m_type;
    if (m_04) {
        if (m_04->GetAmmo(type) < k)
            k = m_04->GetAmmo(type);
        m_04->RemoveAmmo(type, k);
    }
    m_3c[slot] += k;
}
