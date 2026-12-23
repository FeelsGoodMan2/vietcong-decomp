// logs.dll: writing the collision octree to a file.
#include <windows.h>
#include <stdio.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
};

struct c_cface {                // 0x4c bytes
    int _00[19];
};

struct s_OctNode {
    int _00[4];
    unsigned int m_nChild;      // +0x10
    s_OctNode **m_child;        // +0x14
};

struct s_Zmap {
    int _00[12];
};

void COM_CreateDirForFile(char *path); // 0x10138f40
FILE *fopen_safe(const char *name, const char *mode); // 0x10138230
unsigned int fwrite_safe(void *buf, unsigned int size, unsigned int count, FILE *f); // 0x10138300
int fclose_safe(FILE *f); // 0x10138370
void LG(ulong level, char *fmt, ...); // 0x10138220
void COM_INFW_SetText(char *fmt, ...); // 0x10138850

class c_COM_FaceOctTree {
public:
    s_OctNode *m_root;          // +0x00
    c_cface *m_face;            // +0x04
    unsigned int m_n;           // +0x08
    int _0c[7];
    c_Vector3 m_cell;           // +0x28
    c_Vector3 m_min;            // +0x34
    c_Vector3 m_maxv;           // +0x40
    void *m_4c;                 // +0x4c
    int m_50;                   // +0x50
    int m_hasZ;                 // +0x54
    s_Zmap m_z;                 // +0x58

    int Write(char *name, int flag);
    void CountNodes(s_OctNode *n, ulong *cnt); // 0x1003da30
    void CheckSum(float *x, float *y, float *z, ulong *n); // 0x1003d7c0
    void CheckSumPhys(float *x, float *y, float *z, ulong *n); // 0x1003d8e0
    void WriteNode(s_OctNode *n, FILE *f); // 0x1003da70
    void WriteZ(s_Zmap *z, FILE *f); // 0x1003dd90
};

// FUNCTION: LOGS 0x1003c470
int c_COM_FaceOctTree::Write(char *name, int flag)
{
    COM_CreateDirForFile(name);
    SetFileAttributesA(name, FILE_ATTRIBUTE_NORMAL);
    FILE *f = fopen_safe(name, "wb");
    if (!f) {
        LG(11, "c_COM_FaceOctTree::Save(): Can't open file: %s", name);
        return 0;
    }
    ulong nodes = 1;
    s_OctNode *root = m_root;
    for (unsigned int i = 0; i < root->m_nChild; i++)
        CountNodes(root->m_child[i], &nodes);
    float x, y, z;
    ulong flags;
    CheckSum(&x, &y, &z, &flags);
    LG(3, "c_COM_FaceOctTree::Save(): OCT_Save");
    LG(3, "c_COM_FaceOctTree::Save(): nodes: %d", nodes);
    LG(3, "c_COM_FaceOctTree::Save(): x: %f   y: %f   z: %f  flags: %d", x, y, z, flags);
    COM_INFW_SetText("c_COM_FaceOctTree::Save(): Saving Collisions 2...");
    float dx, dy, dz;
    ulong dflags;
    CheckSumPhys(&dx, &dy, &dz, &dflags);
    COM_INFW_SetText("c_COM_FaceOctTree::Save(): Saving Collisions 3...");
    LG(3, "c_COM_FaceOctTree::Save(): dx: %f   dy: %f   dz: %f  dflags: %d", dx, dy, dz, dflags);
    LG(3, "c_COM_FaceOctTree::Save(): OCT_cfaces : %d", m_n);
    LG(3, "c_COM_FaceOctTree::Save(): cfaces size: %d", m_n * sizeof(c_cface));
    ulong magic = 0xff000004;
    fwrite_safe(&magic, 1, 4, f);
    fwrite_safe(&nodes, 1, 4, f);
    fwrite_safe(&m_n, 1, 4, f);
    fwrite_safe(&x, 1, 4, f);
    fwrite_safe(&y, 1, 4, f);
    fwrite_safe(&z, 1, 4, f);
    fwrite_safe(&flags, 1, 4, f);
    if (!flag) {
        fwrite_safe(&dx, 1, 4, f);
        fwrite_safe(&dy, 1, 4, f);
        fwrite_safe(&dz, 1, 4, f);
        fwrite_safe(&dflags, 1, 4, f);
    }
    fwrite_safe(&m_cell, 1, sizeof(c_Vector3), f);
    fwrite_safe(&m_min, 1, sizeof(c_Vector3), f);
    fwrite_safe(&m_maxv, 1, sizeof(c_Vector3), f);
    fwrite_safe(m_face, 1, m_n * sizeof(c_cface), f);
    WriteNode(m_root, f);
    COM_INFW_SetText("c_COM_FaceOctTree::Save(): Saving Collisions...4");
    if (m_hasZ)
        WriteZ(&m_z, f);
    fclose_safe(f);
    COM_INFW_SetText("c_COM_FaceOctTree::Save(): Saving Collisions end...");
    return 1;
}
