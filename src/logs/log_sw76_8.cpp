// logs.dll: reading a saved collision octree.
#include <windows.h>
#include <math.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
};

struct c_cface {
    c_Vector3 m_v[3];           // +0x00
    int _24[10];
};

struct s_OctNode {
    c_Vector3 m_pos;            // +0x00
    float m_r;                  // +0x0c
    unsigned int m_nChild;      // +0x10
    s_OctNode **m_child;        // +0x14
    unsigned int m_nFace;       // +0x18
    c_cface **m_face;           // +0x1c
};

struct s_Zmap {
    int _00[12];
};

class c_COM_FaceOctTree {
public:
    s_OctNode *m_root;          // +0x00
    c_cface *m_face;            // +0x04
    unsigned int m_n;           // +0x08
    unsigned int m_max;         // +0x0c
    s_OctNode *m_10;            // +0x10
    int m_14;                   // +0x14
    s_OctNode **m_18;           // +0x18
    unsigned int m_1c;          // +0x1c
    c_cface **m_20;             // +0x20
    unsigned int m_24;          // +0x24
    c_Vector3 m_cell;           // +0x28
    c_Vector3 m_min;            // +0x34
    c_Vector3 m_maxv;           // +0x40
    void *m_4c;                 // +0x4c
    int m_50;                   // +0x50
    int m_hasZ;                 // +0x54
    s_Zmap m_z;                 // +0x58

    int Read(char *name, int a, int flag); // 0x1003bfe0
    void CheckSum(float *x, float *y, float *z, ulong *n); // 0x1003d7c0
    int ReadZ(s_Zmap *z, void *f); // 0x1003dc10
};

extern HANDLE g_110cb9f0;

#define FREE(p) if (p) { HeapFree(g_110cb9f0, 0, p); p = 0; }
#define NEW(n) HeapAlloc(g_110cb9f0, 0, n)

void COM_INFW_SetText(char *fmt, ...); // 0x10138850
void LG(unsigned long level, char *fmt, ...); // 0x10138220
int BF_FileExist(char *name); // 0x1001c750
void *BF_FileOpen(char *name, unsigned long mode); // 0x1001a0f0
void BF_FileClose(void *f); // 0x1001a2c0
unsigned long BF_FileRead(void *f, void *buf, unsigned long n); // 0x1001a7a0

static __forceinline void OctNewNodes(c_COM_FaceOctTree *t, ulong n)
{
    FREE(t->m_10);
    t->m_10 = (s_OctNode *)NEW(n * sizeof(s_OctNode));
    t->m_14 = 0;
}

static __forceinline void OctNewChildren(c_COM_FaceOctTree *t, ulong n)
{
    FREE(t->m_18);
    t->m_18 = (s_OctNode **)NEW(n * 4);
    t->m_1c = 0;
}

static __forceinline void OctNewFaces(c_COM_FaceOctTree *t, ulong n)
{
    FREE(t->m_20);
    t->m_20 = (c_cface **)NEW(n * 4);
    t->m_24 = 0;
}

// FUNCTION: LOGS 0x1003bfe0
int c_COM_FaceOctTree::Read(char *name, int a, int flag)
{
    if (!BF_FileExist(name))
        return 0;
    COM_INFW_SetText("c_COM_FaceOctTree::Load(): Loading Collisions: %s", name);
    void *f = BF_FileOpen(name, 0);
    ulong ver;
    BF_FileRead(f, &ver, 4);
    if (ver != 0xff000004) {
        LG(3, "c_COM_FaceOctTree::Load(): Different versions (%x != %x)", ver, 0xff000004);
        BF_FileClose(f);
        return 0;
    }
    ulong nNode, nFace;
    BF_FileRead(f, &nNode, 4);
    BF_FileRead(f, &nFace, 4);
    COM_INFW_SetText("c_COM_FaceOctTree::Load(): Loading Collisions: %s [1]", name);
    float x, y, z;
    ulong n;
    CheckSum(&x, &y, &z, &n);
    float fx, fy, fz;
    ulong fn;
    BF_FileRead(f, &fx, 4);
    BF_FileRead(f, &fy, 4);
    BF_FileRead(f, &fz, 4);
    BF_FileRead(f, &fn, 4);
    if (a) {
        if ((float)fabs(x - fx) > 0.01f || (float)fabs(y - fy) > 0.01f || (float)fabs(z - fz) > 0.01f || n != fn) {
            LG(3, "COL_OCT_Load: checksum no valid");
            BF_FileClose(f);
            return 0;
        }
    }
    if (!flag) {
        BF_FileRead(f, &fx, 4);
        BF_FileRead(f, &fy, 4);
        BF_FileRead(f, &fz, 4);
        BF_FileRead(f, &fn, 4);
    }
    COM_INFW_SetText("c_COM_FaceOctTree::Load(): Loading Collisions: %s [3]", name);
    m_n = nFace;
    BF_FileRead(f, &m_cell, 0xc);
    BF_FileRead(f, &m_min, 0xc);
    BF_FileRead(f, &m_maxv, 0xc);
    FREE(m_face);
    m_face = (c_cface *)NEW(m_n * sizeof(c_cface));
    BF_FileRead(f, m_face, m_n * sizeof(c_cface));
    OctNewNodes(this, nNode);
    OctNewChildren(this, nNode);
    OctNewFaces(this, m_n);

    s_OctNode *stk[100];
    int left[100];
    int sp = 0;
    stk[0] = 0;
    left[0] = 0;
    for (ulong i = 0; i < nNode; i++) {
        s_OctNode *o = &m_10[m_14++];
        if (left[sp]) {
            stk[sp]->m_child[--left[sp]] = o;
            if (!left[sp])
                sp--;
        }
        BF_FileRead(f, &o->m_pos, 0xc);
        BF_FileRead(f, &o->m_r, 4);
        BF_FileRead(f, &o->m_nChild, 4);
        BF_FileRead(f, &o->m_nFace, 4);
        if (o->m_nFace > 0) {
            o->m_face = m_20 + m_24;
            m_24 += o->m_nFace;
        } else
            o->m_face = 0;
        if (o->m_nChild > 0) {
            o->m_child = m_18 + m_1c;
            m_1c += o->m_nChild;
            sp++;
            left[sp] = o->m_nChild;
            stk[sp] = o;
        } else
            o->m_child = 0;
        for (unsigned int k = 0; k < o->m_nFace; k++) {
            ulong id;
            BF_FileRead(f, &id, 4);
            o->m_face[k] = &m_face[id];
        }
    }
    m_hasZ = ReadZ(&m_z, f);
    BF_FileClose(f);
    m_root = m_10;
    COM_INFW_SetText("c_COM_FaceOctTree::Load(): Loading Collisions: Done");
    return 1;
}
