// logs.dll: BES_ReadInfo (header, texts and preview of a .bes file).
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
};

struct s_NOD;

struct s_POS_move {
    c_Vector3 m_pos;            // +0x00
    c_Vector3 m_rot;            // +0x0c
    c_Vector3 m_scale;          // +0x18
};

class c_POS {
public:
    c_POS *m_parent;            // +0x00
    unsigned int m_nLink;       // +0x04
    unsigned long **m_link;     // +0x08
    float m_mat[16];            // +0x0c
    c_Vector3 m_scale;          // +0x4c
    float m_maxScale;           // +0x58
    s_POS_move *m_move;         // +0x5c
    int m_refs;                 // +0x60
    unsigned long m_flags;      // +0x64
    void *m_68;                 // +0x68

    void Release(unsigned long *link); // 0x10008250
    void GetScale(c_Vector3 *out); // 0x10008670
    int IsFlag8(); // 0x10008770
};

extern HANDLE g_110cb9f0;

inline void *BES_Alloc(unsigned int size)
{
    return HeapAlloc(g_110cb9f0, 0, size);
}

#define BES_FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }

void LG(unsigned long level, char *fmt, ...); // 0x10138220
void COM_message(char *fmt, ...); // 0x101383a0


struct s_BES_Info {
    char *m_0;                  // +0x00
    char *m_4;                  // +0x04
    int m_8;                    // +0x08
    int m_w;                    // +0x0c
    int m_h;                    // +0x10
    void *m_preview;            // +0x14
};

struct s_BEShead {
    unsigned long m_0;          // +0x00
    unsigned long m_ver;        // +0x04
    int _08[2];
    char m_preview[0x3000];     // +0x10
};

struct s_BESchunk {
    unsigned long m_id;         // +0x00
    unsigned long m_size;       // +0x04
};

extern int g_101730e0[];
#define g_101730e0 ((unsigned long *)&g_101730e0)

void *BF_FileOpen(char *name, unsigned long mode); // 0x1001a0f0
unsigned long BF_FileRead(void *f, void *buf, unsigned long n); // 0x1001a7a0
unsigned __int64 BF_FileSeek(void *f, unsigned __int64 pos, unsigned long mode); // 0x1001a3b0
void BF_FileClose(void *f); // 0x1001a2c0

// FUNCTION: LOGS 0x10018ce0
s_BES_Info *BES_ReadInfo(char *name, s_BES_Info *out)
{
    s_BESchunk c;
    s_BES_Info *v = out;
    unsigned long n1, n2;
    v->m_0 = 0;
    v->m_4 = 0;
    v->m_8 = 0;
    v->m_w = 0;
    s_BEShead h;
    v->m_h = 0;
    v->m_preview = 0;
    void *f = BF_FileOpen(name, 0);
    if (!f)
        return 0;
    if (sizeof(h) == BF_FileRead(f, &h, sizeof(h))) {
        unsigned int i;
        for (i = 0; i < 6; i++) {
            if (h.m_ver == g_101730e0[i])
                break;
        }
        if (i != 6) {
            if (BF_FileRead(f, &c, sizeof(c)) != sizeof(c)) {
                goto fail;
            }
            do {
                switch (c.m_id) {
                case 0x70:
                    if (BF_FileRead(f, &n1, 4) != 4) {
                        goto fail;
                    }
                    if (BF_FileRead(f, &n2, 4) == 4) {
                        if (BF_FileRead(f, &v->m_8, 4) != 4) {
                            goto fail;
                        }
                        if (n1 > 0) {
                            v->m_0 = (char *)HeapAlloc(g_110cb9f0, 0, n1);
                            if (!v->m_0) {
                                goto fail;
                            }
                            if (n1 != BF_FileRead(f, v->m_0, n1)) {
                                goto fail;
                            }
                            BF_FileSeek(f, 0x40 - n1, 1);
                        }
                        if (0 < n2) {
                            v->m_4 = (char *)HeapAlloc(g_110cb9f0, 0, n2);
                            if (!v->m_4) {
                                goto fail;
                            }
                            if (n2 != BF_FileRead(f, v->m_4, n2)) {
                                goto fail;
                            }
                        }
                        v->m_w = 0x40;
                        v->m_h = 0x40;
                        v->m_preview = HeapAlloc(g_110cb9f0, 0, 0x3000);
                        if (!v->m_preview) {
                            goto fail;
                        }
                        memcpy(v->m_preview, h.m_preview, 0x3000);
                        BF_FileClose(f);
                        return v;
                    }
                    goto fail;
                    break;
                }
                c.m_size -= 8;
                BF_FileSeek(f, c.m_size, 1);
            } while (BF_FileRead(f, &c, sizeof(c)) == sizeof(c));
        fail:
            BES_FREE(v->m_0);
            BES_FREE(v->m_4);
            BES_FREE(v->m_preview);
        }
    }
    BF_FileClose(f);
    return 0;
}
