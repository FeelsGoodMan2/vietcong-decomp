#include <windows.h>

void GAM_CopyMem(void *dst, const void *src, unsigned int n); // 0x100231b0
int GAM_StrCpy(char *dst, const char *src);         // 0x10023210
int GAM_StrCmpI(const char *a, const char *b);      // 0x10023250
int GAM_StrLen(const char *s);                      // 0x10023340
int GAM_StrUpr(char *s);                            // 0x10023580
struct s_GAM_mapDef {
    int _00[2];
    char *m_8;                      // +0x08 name
    int _0c[7];
    char *m_28;                     // +0x28 mod
    int _2c[11];
    int m_58;                       // +0x58 mode mask
};
struct s_GAM_mapGrp { int _00[2]; void *m_8; };
int GAM_10023b60(void *h, int key, s_GAM_mapDef **out);     // 0x10023b60
int GAM_10023b80(void *h, unsigned int i, int *key, s_GAM_mapDef **out); // 0x10023b80
int GAM_10023ba0(void *h, int key);                 // 0x10023ba0
int GAM_MutexRead(void *m, unsigned int *out);      // 0x10023be0
int GAM_10023c40(void *h, int **keys, unsigned int *n); // 0x10023c40
int GAM_Delete(void *p);                            // 0x10023c60

extern HANDLE g_1077774c;
extern void *g_1071cba4;
extern int g_1071cbac;

struct s_GAM_mapEnt { int m_a, m_b, m_c, m_d; };

class c_GAM_mapList {
public:
    int Add(unsigned int i, char *map, int kind, int num);  // 0x10102840
    int FixNum(s_GAM_mapDef *m, int kind, int num); // 0x10102e10

    s_GAM_mapEnt *m_ent;
    unsigned int m_num;
    unsigned int m_cap;
    int _0c;
    void *m_hash;
};

// STUB: GAME 0x10102840 register allocation
int c_GAM_mapList::Add(unsigned int idx, char *map, int kind, int num)
{
    if (idx >= m_num)
        return 0xd;
    unsigned int n;
    GAM_MutexRead(m_hash, &n);
    char *name = (char *)HeapAlloc(g_1077774c, 0, GAM_StrLen(map) + 1);
    GAM_StrCpy(name, map);
    GAM_StrUpr(name);
    for (unsigned int i = 0; i < n; i++) {
        int key;
        s_GAM_mapDef *grp;
        if (!GAM_10023b80(m_hash, i, &key, &grp)) {
            unsigned int m;
            GAM_MutexRead(grp->m_8, &m);
            for (unsigned int j = 0; j < m; j++) {
                int key2;
                s_GAM_mapDef *def;
                if (!GAM_10023b80(grp->m_8, j, &key2, &def)) {
                    if (!GAM_StrCmpI(def->m_8, name)) {
                        if (!(def->m_58 & kind)) {
                            GAM_10023ba0(m_hash, key);
                            GAM_10023ba0(grp->m_8, key2);
                            return 5;
                        }
                        s_GAM_mapEnt *e = &m_ent[idx];
                        e->m_a = key;
                        e->m_b = key2;
                        e->m_c = kind;
                        e->m_d = FixNum(def, kind, num);
                        GAM_10023ba0(m_hash, key);
                        GAM_10023ba0(grp->m_8, key2);
                        if (name)
                            HeapFree(g_1077774c, 0, name);
                        return 0;
                    }
                    GAM_10023ba0(grp->m_8, key2);
                }
            }
            GAM_10023ba0(m_hash, key);
        }
    }
    if (name)
        HeapFree(g_1077774c, 0, name);
    return 0xe;
}

class c_GAM_srvHost {
public:
    int Kick(char *map, int kind, int num);         // 0x10102ab0
    int FixNum(s_GAM_mapDef *m, int kind, int num); // 0x10102e10

    s_GAM_mapEnt *m_ent;
    unsigned int m_num;
    unsigned int m_cap;
    int _0c;
    void *m_hash;
};

// STUB: GAME 0x10102ab0 register allocation
int c_GAM_srvHost::Kick(char *map, int kind, int num)
{
    unsigned int n;
    GAM_MutexRead(m_hash, &n);
    char *name = (char *)HeapAlloc(g_1077774c, 0, GAM_StrLen(map) + 1);
    GAM_StrCpy(name, map);
    GAM_StrUpr(name);
    for (unsigned int i = 0; i < n; i++) {
        int key;
        s_GAM_mapDef *grp;
        if (!GAM_10023b80(m_hash, i, &key, &grp)) {
            unsigned int m;
            GAM_MutexRead(grp->m_8, &m);
            for (unsigned int j = 0; j < m; j++) {
                int key2;
                s_GAM_mapDef *def;
                if (!GAM_10023b80(grp->m_8, j, &key2, &def)) {
                    if (!GAM_StrCmpI(def->m_8, name)) {
                        if (!(def->m_58 & kind)) {
                            GAM_10023ba0(m_hash, key);
                            GAM_10023ba0(grp->m_8, key2);
                            return 5;
                        }
                        s_GAM_mapEnt *e;
                        if (++m_num > m_cap) {
                            s_GAM_mapEnt *p = (s_GAM_mapEnt *)HeapAlloc(g_1077774c, 0, m_num * sizeof(s_GAM_mapEnt));
                            GAM_CopyMem(p, m_ent, (m_num - 1) * sizeof(s_GAM_mapEnt));
                            if (m_ent) {
                                HeapFree(g_1077774c, 0, m_ent);
                                m_ent = 0;
                            }
                            m_ent = p;
                            e = p + m_cap;
                            m_cap++;
                        } else {
                            e = &m_ent[m_num - 1];
                        }
                        e->m_a = key;
                        e->m_b = key2;
                        e->m_c = kind;
                        e->m_d = FixNum(def, kind, num);
                        GAM_10023ba0(m_hash, key);
                        GAM_10023ba0(grp->m_8, key2);
                        if (name)
                            HeapFree(g_1077774c, 0, name);
                        return 0;
                    }
                    GAM_10023ba0(grp->m_8, key2);
                }
            }
            GAM_10023ba0(m_hash, key);
        }
    }
    if (name)
        HeapFree(g_1077774c, 0, name);
    return 0xe;
}

struct s_GAM_mapRec12;
// STUB: GAME 0x101023a0 register allocation
int GAM_FindMap(char *map, s_GAM_mapRec12 **out, char *mod)
{
    if (!g_1071cbac)
        return 9;
    int *keys;
    unsigned int n;
    int r = GAM_10023c40(g_1071cba4, &keys, &n);
    if (r)
        return r;
    if (!n)
        return 0xc;
    char *name = (char *)HeapAlloc(g_1077774c, 0, GAM_StrLen(map) + 1);
    GAM_StrCpy(name, map);
    GAM_StrUpr(name);
    for (unsigned int i = 0; i < n; i++) {
        s_GAM_mapDef *grp;
        if (!GAM_10023b60(g_1071cba4, keys[i], &grp)) {
            int *keys2;
            unsigned int m;
            if (!GAM_10023c40(grp->m_8, &keys2, &m) && m) {
                for (unsigned int j = 0; j < m; j++) {
                    s_GAM_mapDef *def;
                    if (!GAM_10023b60(grp->m_8, keys2[j], &def)) {
                        if (!GAM_StrCmpI(def->m_8, name)) {
                            GAM_10023ba0(grp->m_8, keys2[j]);
                            GAM_10023ba0(g_1071cba4, keys[i]);
                            GAM_Delete(keys2);
                            GAM_Delete(keys);
                            if (name)
                                HeapFree(g_1077774c, 0, name);
                            if (mod && GAM_StrCmpI(def->m_28, mod))
                                return 0x13;
                            *out = (s_GAM_mapRec12 *)def;
                            return 0;
                        }
                        GAM_10023ba0(grp->m_8, keys2[j]);
                    }
                }
                GAM_Delete(keys2);
            }
            GAM_10023ba0(g_1071cba4, keys[i]);
        }
    }
    GAM_Delete(keys);
    if (name)
        HeapFree(g_1077774c, 0, name);
    return 0xe;
}
