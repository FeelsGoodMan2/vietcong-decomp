// logs.dll: reader of the skeleton block (0x51) of a .bes model: skeleton, bones, collision spheres, seams.
//
// LOG_1008f8d0 walks over chunks (label, length, data) and calls itself for the chunks inside a skeleton and a bone.
// functions.csv splits it into 0x1008f8d0, 0x1008fa07, 0x1008fa70 and 0x1008fe9e; it is one function up to 0x10091a77.
//
// Left out on purpose: the anti-tamper check that is woven into the original (it sums code bytes, ours are different):
//  - case 0x51, 0x1008f9da-0x1008f9ef: `if (g_10177794 != 1.0f) g_10177794 = 0.1f`;
//  - case 0x51, 0x1008f9fa-0x1008faba: two calls through g_10ef8c40[10] (address of a routine of vietcong.exe, minus a constant),
//    the sums over its code bytes, and g_10ef8c4c = 0 (scale of the skeletons) when a sum is wrong;
//  - case 0x53, 0x1008fe7e-0x1008fec9: junk pushes, the call through g_10efcc74[0] (same kind of routine), the test of its result and
//    g_10177794 = 0.1f when it is wrong.
// The code here goes on where the original goes on after each check. g_10177794 stays 1.0f; its reader in case 0x54 is kept.
#include <windows.h>
#include <string.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    inline void operator*=(float s)
    {
        x *= s;
        y *= s;
        z *= s;
    }
};

class c_Matrix {
public:
    float m[4][4];
    inline void Identity()
    {
        memset(this, 0, sizeof(*this));
        m[3][3] = 1.0f;
        m[2][2] = 1.0f;
        m[1][1] = 1.0f;
        m[0][0] = 1.0f;
    }
};

// collision mesh (skinned part of a render object) of a bone, 0x38 bytes
struct s_ske_coll {
    ulong m_flags;              // +0x00  bit 0 matrix palette, 1 to be removed; high word: index
    unsigned short *m_4;        // +0x04  vertex numbers, sorted
    unsigned short *m_8;        // +0x08  the same as byte steps (12 per vertex)
    c_Vector3 *m_c;             // +0x0c  positions in bone space
    ulong *m_10;                // +0x10  weights (float bits)
    c_Vector3 *m_14;            // +0x14  normals in bone space
    char *m_mem;                // +0x18
    ulong m_1c;                 // +0x1c  number of vertices
    int m_20;                   // +0x20  part of the render object
    c_Vector3 *m_24;            // +0x24  positions of the part
    c_Vector3 *m_28;            // +0x28  normals of the part
    int m_2c;                   // +0x2c
    ulong m_30;                 // +0x30  vertices of the part
    ulong *m_34;                // +0x34  flags of the part

    void Alloc(int n); // 0x10106780
};

class c_ske_bdata {
public:
    ulong m_refs;               // +0x00
    unsigned char *m_types;     // +0x04
    char *m_name;               // +0x08
    ulong m_idx;                // +0x0c
    ulong m_n;                  // +0x10
    s_ske_coll *m_coll;         // +0x14
    c_Matrix m_mat;             // +0x18

    c_ske_bdata(); // 0x101067e0
};

class c_ske_bone {
public:
    ulong m_flags;              // +0x00
    c_ske_bdata *m_data;        // +0x04
    unsigned char m_nChan;      // +0x08
    unsigned short m_ofs;       // +0x0a
    int _0c[4];
    c_Matrix m_mat;             // +0x1c
    c_Vector3 *m_5c;            // +0x5c
    float m_60, m_64, m_68, m_6c; // +0x60
    c_Vector3 m_pos;            // +0x70
    c_Vector3 m_end;            // +0x7c
    c_ske_bone *m_parent;       // +0x88
    struct s_ske_children *m_child; // +0x8c
    int _90[5];
    class c_ske_skelet *m_ske;  // +0xa4

    c_ske_bone(); // 0x10105df0
    void RemoveColl(ulong n); // 0x101059a0
    void AddChild(c_ske_bone *b); // 0x10105b50
    void SetPos(c_Vector3 *p); // 0x10105bf0
    void SetName(char *s); // 0x10105c10
    void SetChannels(unsigned short ofs, unsigned char n, unsigned char *types); // 0x10105c90
    void SetCollCount(ulong n); // 0x10105d00
};

class c_ske_skelet {
public:
    int m_0;                    // +0x00  bit 0 human bones, 1 already scaled, 2 see case 0x54
    c_ske_bone *m_root;         // +0x04
    ulong m_n;                  // +0x08
    void *m_c;                  // +0x0c
    ulong m_size;               // +0x10
    float m_14;                 // +0x14  scale
    ulong m_nBones;             // +0x18
    c_ske_bone **m_bones;       // +0x1c
    struct s_ske_iks *m_iks;    // +0x20

    c_ske_skelet(); // 0x10106b90
    void Release(); // 0x101068f0
    void AllocPose(); // 0x10106910
};

class c_ISKE_COL;
struct s_NOD_n;

struct s_robjPart {
    int m_id;                   // +0x00
    ulong m_nVtx;               // +0x04
    int m_8;                    // +0x08
    c_Vector3 *m_pos;           // +0x0c
    c_Vector3 *m_norm;          // +0x10
    ulong *m_flags;             // +0x14
    int m_18;                   // +0x18
};

class c_Robj {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10();
    virtual void v14(); virtual void v18(); virtual void v1c();
    virtual int GetPart(s_robjPart *p); // +0x20
    virtual void PartChanged(int id); // +0x24
};

struct s_NOD_n {
    int _00[26];
    unsigned int m_n;           // +0x68
    s_NOD_n **m_child;          // +0x6c
    int _70[4];
    c_Robj *m_data;             // +0x80
};

struct s_SKE_ctx {
    c_ske_skelet **m_0;         // +0x00
    s_NOD_n *m_4;               // +0x04
    unsigned int m_n;           // +0x08  bones
    unsigned int m_flags;       // +0x0c  1 a bone with an unknown name, 2 a known one
};

class c_RenDev {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c(); virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual HWND GetWnd(); // +0x60
    virtual void v64(); virtual void v68(); virtual void v6c(); virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7c();
    virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8c(); virtual void v90();
    virtual unsigned int GetMaxMatrix(); // +0x94
};

extern c_RenDev *g_1036f8a0;
extern c_ISKE_COL *g_10efcc70;  // collision set of the last block 0x53
extern float g_10177794;        // 1.0f
extern struct s_SKE_metrics g_10ef8c40;
#define g_10ef8c4c (*(float *)((char *)&g_10ef8c40 + 0xc)) // scale from SKE_InitializeMetrics
extern int g_10efcdf4;          // skeletons are scaled

c_ISKE_COL *LOG_1006b7d0(unsigned int n); // 0x1006b7d0
void LOG_1008e680(c_Matrix *m, c_Matrix *out); // 0x1008e680
void LOG_1008e730(float *a, float *b, float *r); // 0x1008e730
unsigned int LOG_1008e950(unsigned int a, unsigned int b, unsigned int c, unsigned int d, unsigned int e, unsigned int f, int *which); // 0x1008e950
s_NOD_n *LOG_1008eaa0(s_NOD_n *n, int *i); // 0x1008eaa0
int LOG_1008eaf0(char *a, char *b); // 0x1008eaf0
void LOG_1008eb60(int *data, c_ske_bone *bone); // 0x1008eb60
void LOG_1008ec80(c_Vector3 *v, c_Vector3 *out, c_Matrix *mat); // 0x1008ec80
void LOG_1008ed20(c_Vector3 *v, c_Vector3 *out, c_Matrix *mat); // 0x1008ed20
void LOG_1008eed0(s_SKE_ctx *c); // 0x1008eed0
int LOG_1008eff0(class c_ske_axes ***a, int *data); // 0x1008eff0
void LOG_1008f820(c_ske_skelet *s); // 0x1008f820

struct s_SkeChunk {
    int m_label;                // +0x00
    unsigned int m_len;         // +0x04  with these 8 bytes
    int m_data;                 // +0x08
};

// next n bytes; the size left never goes below 0
#define ADV(n) \
    buf += (n); \
    pos += (n); \
    if (size > (n)) \
        size -= (n); \
    else \
        size = 0; \
    done += (n); \
    len -= (n);

#define NAME(s) LOG_1008eaf0(bone->m_data->m_name, s)

// the original of this function is not optimised
#pragma optimize("", off)

// Returns the number of bytes read (blocks 0x53 and 0x54: their length; 0x51: the collision set).
// STUB: LOGS 0x1008f8d0 anti-tamper check left out, complete logic otherwise; functions.csv has only the first 311 bytes
int LOG_1008f8d0(s_SKE_ctx *s, char *buf, unsigned int pos, unsigned int size, c_ske_bone *parent, c_Matrix *mat)
{
    unsigned int done = 0;

    while (size) {
        s_SkeChunk *chunk = (s_SkeChunk *)buf;
        unsigned int len = chunk->m_len;

        switch (chunk->m_label) {
        case 0x55:              // seams between bones
            ADV(4);
            ADV(4);
            done += LOG_1008eff0((c_ske_axes ***)s, (int *)buf);
            break;

        case 0x51: {            // skeleton
            unsigned int nRoot, nName, i, n;
            // (check left out)
            g_10efcc70 = 0;
            // (check left out)
            s->m_n = 0;
            s->m_flags = 0;
            *s->m_0 = new c_ske_skelet;
            ADV(4);
            ADV(4);
            nRoot = *(unsigned int *)buf;
            ADV(4);
            nName = *(unsigned int *)buf;
            ADV(4);
            if (nName > 1) {
                ADV(nName);
            } else {
                ADV(1);
            }
            (*s->m_0)->m_14 = *(float *)buf;
            ADV(4);
            (*s->m_0)->m_n = *(unsigned short *)buf;
            ADV(4);
            for (i = 0; i < nRoot; i++) {
                n = LOG_1008f8d0(s, buf, pos, size, 0, mat);
                ADV(n);
            }
            if ((*s->m_0)->m_root) {
                unsigned int rest = len;
                while (rest)
                    rest -= LOG_1008f8d0(s, buf, pos, rest, 0, mat);
                (*s->m_0)->AllocPose();
                LOG_1008eed0(s);
                if (g_1036f8a0->GetWnd() && (*s->m_0)->m_iks)
                    LOG_1008f820(*s->m_0);
            } else
                (*s->m_0)->Release();
            return (int)g_10efcc70;
        }

        case 0x53: {            // collision set: number of spheres
            s_SkeChunk *c = chunk;
            g_10efcc70 = LOG_1006b7d0(c->m_data);
            // (check left out)
            return chunk->m_len;
        }

        case 0x54:              // collision spheres of a bone
            if (g_10efcc70) {
                LOG_1008eb60((int *)buf, parent);
                if (g_10177794 != 1.0f)
                    (*s->m_0)->m_0 |= 4;
            }
            return chunk->m_len;

        case 0x52: {            // bone
            if (!s->m_0 || !*s->m_0)
                break;
            c_ske_bone *bone;
            unsigned int nChild, nName, nMesh, i, j, k, n, ofs, bytes, nDel, nPal;
            unsigned short a, b, c, d, e, f, order[6], last, best;
            unsigned char types[6], nChan;
            int sel, rot, bad;
            c_Vector3 v;
            c_Matrix m1, m2, inv1, inv2, local;
            s_ske_coll *coll;

            bone = new c_ske_bone;
            bone->m_ske = *s->m_0;
            bone->m_data = new c_ske_bdata;
            ADV(4);
            ADV(4);
            nChild = *(unsigned int *)buf;
            ADV(4);
            if (!(*s->m_0)->m_root)
                (*s->m_0)->m_root = bone;
            if (parent)
                parent->AddChild(bone);
            nName = *(unsigned int *)buf;
            ADV(4);
            if (nName > 1) {
                bone->SetName(buf);
                ADV(nName);
                if (NAME("Hips")) {
                    if (g_10efcdf4) {
                        (*s->m_0)->m_14 = 0.1909585f * g_10ef8c4c * (*s->m_0)->m_14;
                        (*s->m_0)->m_0 |= 2;
                    }
                    bone->m_data->m_idx = 0;
                } else if (NAME("LeftHip"))
                    bone->m_data->m_idx = 1;
                else if (NAME("LeftKnee"))
                    bone->m_data->m_idx = 2;
                else if (NAME("LeftAnkle"))
                    bone->m_data->m_idx = 3;
                else if (NAME("LFoot"))
                    bone->m_data->m_idx = 4;
                else if (NAME("RightHip"))
                    bone->m_data->m_idx = 6;
                else if (NAME("RightKnee"))
                    bone->m_data->m_idx = 7;
                else if (NAME("RightAnkle"))
                    bone->m_data->m_idx = 8;
                else if (NAME("RFoot"))
                    bone->m_data->m_idx = 9;
                else if (NAME("Chest"))
                    bone->m_data->m_idx = 0xb;
                else if (NAME("LeftCollar"))
                    bone->m_data->m_idx = 0xc;
                else if (NAME("LeftShoulder"))
                    bone->m_data->m_idx = 0xd;
                else if (NAME("LeftElbow"))
                    bone->m_data->m_idx = 0xe;
                else if (NAME("LeftWrist"))
                    bone->m_data->m_idx = 0xf;
                else if (NAME("RightCollar"))
                    bone->m_data->m_idx = 0x11;
                else if (NAME("RightShoulder"))
                    bone->m_data->m_idx = 0x12;
                else if (NAME("RightElbow"))
                    bone->m_data->m_idx = 0x13;
                else if (NAME("RightWrist"))
                    bone->m_data->m_idx = 0x14;
                else if (NAME("Neck"))
                    bone->m_data->m_idx = 0x16;
                else if (NAME("Head"))
                    bone->m_data->m_idx = 0x17;
                else if (NAME("Weapon"))
                    bone->m_data->m_idx = 0x19;
                else if (bone->m_parent) {
                    // end of a chain
                    switch (bone->m_parent->m_data->m_idx) {
                    case 4:
                        bone->m_data->m_idx = 5;
                        break;
                    case 9:
                        bone->m_data->m_idx = 0xa;
                        break;
                    case 0xf:
                        bone->m_data->m_idx = 0x10;
                        break;
                    case 0x14:
                        bone->m_data->m_idx = 0x15;
                        break;
                    case 0x17:
                        bone->m_data->m_idx = 0x18;
                        break;
                    case 0x19:
                        bone->m_data->m_idx = 0x1a;
                        break;
                    default:
                        bone->m_data->m_idx = 0x1b;
                        break;
                    }
                } else
                    bone->m_data->m_idx = 0x1b;
            } else {
                bone->SetName(0);
                ADV(1);
                bone->m_data->m_idx = 0x1b;
            }
            if (bone->m_data->m_idx == 0x1b)
                s->m_flags |= 1;
            else
                s->m_flags |= 2;
            s->m_n++;

            nMesh = *(unsigned int *)buf;
            ADV(4);
            v = *(c_Vector3 *)buf;
            ADV(sizeof(c_Vector3));
            v *= (*s->m_0)->m_14;
            bone->SetPos(&v);

            // animation channels: place of x, y, z and of the three rotations (1..., 0 = none)
            a = *(unsigned short *)buf;
            ADV(4);
            b = *(unsigned short *)buf;
            ADV(4);
            c = *(unsigned short *)buf;
            ADV(4);
            d = *(unsigned short *)buf;
            ADV(4);
            e = *(unsigned short *)buf;
            ADV(4);
            f = *(unsigned short *)buf;
            ADV(4);
            order[0] = a;
            order[1] = b;
            order[2] = c;
            order[3] = d;
            order[4] = e;
            order[5] = f;
            last = 0;
            nChan = 0;
            rot = 0;
            for (i = 0; i < 6; i++) {
                sel = 0;
                best = 0xffff;
                if (order[i]) {
                    for (j = 0; j < 6; j++) {
                        if (order[j] && order[j] > last && order[j] < best) {
                            best = order[j];
                            sel = j;
                        }
                    }
                    last = best;
                    switch (sel) {
                    case 0:
                        types[nChan] = 0;
                        nChan++;
                        break;
                    case 1:
                        types[nChan] = 1;
                        nChan++;
                        break;
                    case 2:
                        types[nChan] = 2;
                        nChan++;
                        break;
                    case 3:
                        if (!rot) {
                            rot = 1;
                            types[nChan] = 6;
                            nChan++;
                        }
                        break;
                    case 4:
                        if (!rot) {
                            rot = 1;
                            types[nChan] = 6;
                            nChan++;
                        }
                        break;
                    case 5:
                        if (!rot) {
                            rot = 1;
                            types[nChan] = 6;
                            nChan++;
                        }
                        break;
                    }
                }
            }
            ofs = LOG_1008e950(a, b, c, d, e, f, 0) - 1;
            if (ofs >= 3)
                ofs = (ofs - 3) / 3 * 16 + 12;
            else
                ofs = ofs * 4;
            bone->SetChannels((unsigned short)ofs, nChan, types);

            m1 = *(c_Matrix *)buf;
            ADV(sizeof(c_Matrix));
            m2 = *(c_Matrix *)buf;
            ADV(sizeof(c_Matrix));
            LOG_1008e680(&m2, &inv2);
            LOG_1008e680(&m1, &inv1);
            LOG_1008e730(inv2.m[0], inv1.m[0], local.m[0]);

            bone->SetCollCount(nMesh);
            coll = bone->m_data->m_coll;
            nDel = 0;
            nPal = 0;
            if (mat)
                bone->m_data->m_mat = *mat;
            else
                bone->m_data->m_mat.Identity();

            for (i = 0; i < nMesh; i++) {
                int nod, part;
                s_NOD_n *o;
                s_robjPart p;
                c_Robj *robj;

                nod = *(int *)buf;
                ADV(4);
                part = *(int *)buf;
                coll->m_20 = part;
                ADV(4);
                if (part == -1)
                    o = 0;
                else {
                    p.m_id = part;
                    o = s->m_4;
                    nod++;
                }
                if (o)
                    o = LOG_1008eaa0(o, &nod);
                bad = 1;
                coll->m_30 = 0;
                coll->m_28 = 0;
                if (!o)
                    goto skip;
                robj = o->m_data;
                if (robj->GetPart(&p)) {
                    bad = 0;
                    if (*p.m_flags & 2) {
                        memset(coll, 0, sizeof(*coll));
                        n = *(unsigned int *)buf;
                        ADV(4);
                        bytes = n * 4;
                        ADV(bytes);
                        ADV(bytes);
                    } else {
                        ulong *w1, *w2;
                        unsigned short *q1, *q2;

                        coll->m_24 = p.m_pos;
                        coll->m_1c = *(ulong *)buf;
                        ADV(4);
                        if (coll->m_1c & 0x80000000) {
                            if (g_1036f8a0->GetMaxMatrix() >= 0x40)
                                coll->m_flags |= 1;
                            coll->m_1c -= 0x80000000;
                        }
                        coll->m_30 = p.m_nVtx;
                        coll->m_28 = p.m_norm;
                        coll->m_34 = p.m_flags;
                        coll->m_2c = p.m_18;
                        bytes = coll->m_1c * 4;
                        if (!(coll->m_flags & 1)) {
                            int *src;
                            ulong *srcw;
                            coll->Alloc(coll->m_1c);
                            src = (int *)buf;
                            srcw = (ulong *)(buf + bytes);
                            for (j = 0; j < coll->m_1c; j++) {
                                coll->m_8[j] = *(unsigned short *)src;
                                coll->m_10[j] = *srcw;
                                src++;
                                srcw++;
                            }
                        }
                        ADV(bytes);
                        ADV(bytes);
                        w1 = coll->m_10;
                        q1 = coll->m_8;
                        if (coll->m_flags & 1) {
                            coll->m_flags |= 2;
                            nPal++;
                        } else if (coll->m_1c) {
                            unsigned int prev, x;
                            char *vp, *vn;

                            // sort by vertex number
                            for (j = 0; j < coll->m_1c - 1; j++) {
                                w2 = &coll->m_10[j + 1];
                                q2 = &coll->m_8[j + 1];
                                for (k = j + 1; k < coll->m_1c; k++) {
                                    if (*q1 > *q2) {
                                        unsigned short tq = *q2;
                                        *q2 = *q1;
                                        *q1 = tq;
                                        ulong tw = *w2;
                                        *w2 = *w1;
                                        *w1 = tw;
                                    }
                                    q2++;
                                    w2++;
                                }
                                q1++;
                                w1++;
                            }
                            memcpy(coll->m_4, coll->m_8, coll->m_1c * 2);
                            prev = 0;
                            vp = (char *)coll->m_24;
                            vn = (char *)coll->m_28;
                            for (j = 0; j < coll->m_1c; j++) {
                                x = coll->m_8[j];
                                if (x >= p.m_nVtx) {
                                    bad = 1;
                                    break;
                                }
                                coll->m_8[j] = (unsigned short)((x - prev) * sizeof(c_Vector3));
                                prev = x;
                                x *= sizeof(c_Vector3);
                                LOG_1008ec80((c_Vector3 *)(vp + x), &coll->m_c[j], mat);
                                LOG_1008ed20((c_Vector3 *)(vn + x), &coll->m_14[j], mat);
                            }
                        } else {
                            // no weights: the whole part moves with the bone
                            c_Vector3 *vp = p.m_pos;
                            c_Vector3 *vn = p.m_norm;
                            for (j = 0; j < coll->m_30; j++) {
                                LOG_1008ec80(vp, vp, mat);
                                LOG_1008ed20(vn, vn, mat);
                                vn++;
                                vp++;
                            }
                            robj->PartChanged(p.m_id);
                        }
                    }
                    if (bad) {
                        bad = 0;
                        coll->m_flags |= 2;
                        nDel++;
                    }
                    coll->m_flags &= 0xffff;
                    coll->m_flags |= i << 16;
                    coll++;
                } else {
                skip:
                    n = *(unsigned int *)buf;
                    ADV(4);
                    bytes = n * 4;
                    ADV(bytes);
                    ADV(bytes);
                    nDel++;
                }
            }
            bone->RemoveColl(nDel + nPal);
            for (i = 0; i < nChild; i++) {
                n = LOG_1008f8d0(s, buf, pos, size, bone, &local);
                ADV(n);
            }
            break;
        }
        }

        // the rest of the block
        buf += len;
        pos += len;
        if (size > len)
            size -= len;
        else
            size = 0;
        if (!len)
            break;
    }
    return done;
}

#pragma optimize("", on)
