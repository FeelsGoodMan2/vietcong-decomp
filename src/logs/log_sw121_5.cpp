// logs.dll: loading of the facial animation data (.sxd) of a mesh.
#include <windows.h>
#include <string.h>

typedef unsigned long ulong;

extern HANDLE g_110cb9f0;

struct s_vec3 {
    float x, y, z;
};

struct s_MSHDEF_lod {           // 0x38 bytes
    int _00;
    unsigned short *m_4;        // +0x04 vertex indices
    int _08;
    s_vec3 *m_c;                // +0x0c vertices
    int _10[3];
    ulong m_1c;                 // +0x1c number of vertices
    int _20[6];
};

struct s_MSHDEF_mesh {
    int _00[4];
    ulong m_10;                 // +0x10 number of lods
    s_MSHDEF_lod *m_14;         // +0x14
};

struct s_MSHDEF_skin {
    int _00;
    s_MSHDEF_mesh *m_4;
};

struct s_MSHDEF_model {
    int _00[24];
    s_MSHDEF_skin *m_60;        // +0x60
};

class c_ske_skelet {
public:
    int _00[7];
    s_MSHDEF_model *m_1c;       // +0x1c
};

struct s_SXD_frame {
    int m_0, m_4;
    ulong m_n;                  // +0x08
    int m_c;
};

struct s_SXD_group {
    int m_0;
    ulong m_n;                  // +0x04
    int m_8;
};

struct s_SXD {                  // 0x20 bytes
    ulong m_0;                  // +0x00 number of frames
    ulong m_4;                  // +0x04 size of the script data
    ulong m_8;                  // +0x08
    ulong m_c;                  // +0x0c
    ulong m_10;                 // +0x10 biggest lod
    ulong m_14;                 // +0x14 second biggest lod
    char *m_18;                 // +0x18 script data
    char *m_1c;                 // +0x1c vertex data

    s_SXD() { memset(this, 0, sizeof(*this)); }
};

void *BF_FileOpen(char *name, ulong mode); // 0x1001a0f0
ulong BF_FileRead(void *f, void *buf, ulong n); // 0x1001a7a0
void BF_FileClose(void *f); // 0x1001a2c0

static __forceinline ulong FindVert(s_MSHDEF_lod *lod, ulong want)
{
    for (ulong k = 0; k < lod->m_1c; k++)
        if (lod->m_4[k] == want)
            return k;
    return 0;
}

// STUB: LOGS 0x1008f100 register allocation
void *COM_MSHDEF_XLoadData(c_ske_skelet *ske, char *name)
{
    void *f = BF_FileOpen(name, 0x80000000);
    if (f == (void *)-1)
        return 0;
    ulong magic;
    BF_FileRead(f, &magic, 4);
    if (magic != 0x54445853) {
        BF_FileClose(f);
        return 0;
    }
    ulong ver;
    BF_FileRead(f, &ver, 4);
    if (ver > 1) {
        BF_FileClose(f);
        return 0;
    }
    s_SXD *d = new s_SXD;
    BF_FileRead(f, &d->m_0, 4);
    BF_FileRead(f, &d->m_4, 4);
    d->m_18 = (char *)HeapAlloc(g_110cb9f0, 0, d->m_4);
    BF_FileRead(f, d->m_18, d->m_4);
    BF_FileRead(f, &d->m_8, 4);
    BF_FileRead(f, &d->m_c, 4);
    d->m_1c = (char *)HeapAlloc(g_110cb9f0, 0, d->m_8 * d->m_c);
    BF_FileRead(f, d->m_1c, d->m_8 * d->m_c);

    s_MSHDEF_mesh *mesh = ske->m_1c->m_60->m_4;
    ulong best = 0;
    ulong bestn = 0;
    ulong i;
    for (i = 0; i < mesh->m_10; i++)
        if (mesh->m_14[i].m_1c > bestn) {
            best = i;
            bestn = mesh->m_14[i].m_1c;
        }
    d->m_10 = best;
    best = 0;
    bestn = 0;
    s_MSHDEF_skin *skin = ske->m_1c->m_60;
    for (i = 0; i < skin->m_4->m_10; i++)
        if (i != d->m_10 && skin->m_4->m_14[i].m_1c > bestn) {
            best = i;
            bestn = skin->m_4->m_14[i].m_1c;
        }
    d->m_14 = best;

    s_vec3 *dst = (s_vec3 *)d->m_1c;
    char *p = d->m_18;
    s_MSHDEF_lod *lod = &skin->m_4->m_14[d->m_10];
    for (i = 0; i < d->m_0; i++) {
        p += 8;
        ulong ng = *(ulong *)p;
        p += 8;
        for (ulong g = 0; g < ng; g++) {
            p += 4;
            ulong nv = *(ulong *)p;
            p += 8;
            for (ulong v = 0; v < nv; v++) {
                ulong want = *(ulong *)p;
                ulong k = FindVert(lod, want);
                *(ulong *)p = k;
                p += 4;
                *dst++ = lod->m_c[k];
            }
        }
    }
    BF_FileClose(f);
    if (d->m_18 && d->m_1c)
        return d;
    if (d->m_1c) {
        HeapFree(g_110cb9f0, 0, d->m_1c);
        d->m_1c = 0;
    }
    if (d->m_18) {
        HeapFree(g_110cb9f0, 0, d->m_18);
        d->m_18 = 0;
    }
    if (d)
        delete d;
    return 0;
}
