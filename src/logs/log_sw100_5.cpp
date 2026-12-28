// logs.dll: c_RenList::Add, frustum test of an object and queueing of its meshes into the render lists.
#include <math.h>

typedef unsigned long ulong;
typedef unsigned int uint;

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};
static inline c_Vector3 operator-(const c_Vector3 &a, c_Vector3 b) { return c_Vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
static inline float LOG_Len(const c_Vector3 &v) { return (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z); }

struct c_Matrix {
    float m[16];
};

class c_LogFlagNode4 {
public:
    c_LogFlagNode4 *m_parent;   // +0x00
    int _04[24];
    unsigned char m_flags;      // +0x64
    int IsFlag4(); // 0x10008790
};

class c_POS {
public:
    c_LogFlagNode4 *m_parent;   // +0x00
    int _04[2];
    c_Matrix m_mat;             // +0x0c
    int _4c[3];
    float m_maxScale;           // +0x58
    int _5c[2];
    unsigned char m_flags;      // +0x64

    c_Matrix GetMatrix(); // 0x100087b0
    void GetScale(c_Vector3 *out); // 0x10008670
};

struct s_RenSphere {
    c_Vector3 m_local;          // +0x00
    c_Vector3 m_world;          // +0x0c
    float m_radius;             // +0x18
    c_POS *m_pos;               // +0x1c
    unsigned char m_flags;      // +0x20
};

struct s_RenMesh {
    int _00;
    uint m_4;                   // +0x04
};

struct s_RenPosRef {
    int _00;
    c_POS *m_pos;               // +0x04
};

struct s_RenAlpha {
    int _00[2];
    unsigned char m_8;          // +0x08
};

class I3D_obj {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06();
    virtual uint GetMeshes(s_RenMesh ***list, int a);   // +0x1c
    virtual void v08(); virtual void v09(); virtual void v10();
    virtual void Set(int what, int val);                // +0x2c

    ulong m_4;                  // +0x04
    s_RenPosRef *m_8;           // +0x08
    s_RenSphere *m_sphere;      // +0x0c
    int _10[6];
    s_RenAlpha *m_28;           // +0x28
};

struct s_RenItem {
    s_RenMesh *m_mesh;          // +0x00
    I3D_obj *m_obj;             // +0x04
    float m_dist;               // +0x08
    uint m_idx;                 // +0x0c
};

struct I3D_CameraProp {
    c_Vector3 m_pos;
};

extern int g_10fa62e0;
extern int g_10ff0a50;
extern c_Vector3 g_10fa69c8[6];
extern float g_10fe6d70[6];
extern struct s_COM_SceneLightFog g_10fa6a18;
#define g_10fa6a34 (*(int *)((char *)&g_10fa6a18 + 0x1c))
extern I3D_CameraProp g_10ff0a10;

void LG(ulong lvl, char *fmt, ...); // 0x10138220
void COM_message(char *fmt, ...); // 0x101383a0
c_Vector3 LOG_10005de0(c_Vector3 *v, float *m); // 0x10005de0

static inline c_Vector3 LOG_MatPos(const c_Matrix *m)
{
    c_Vector3 r;
    if (!m) {
        r.x = 0;
        r.y = 0;
        r.z = 0;
    } else {
        float k = 1.0f / m->m[15];
        r.x = k * m->m[12];
        r.y = k * m->m[13];
        r.z = k * m->m[14];
    }
    return r;
}

static inline float LOG_CamDist(c_POS *pos)
{
    pos->GetMatrix();
    c_Vector3 p = LOG_MatPos(&pos->m_mat);
    c_Vector3 d = p - g_10ff0a10.m_pos;
    return LOG_Len(d);
}

class c_RenList {
public:
    uint m_max;                 // +0x00
    int _04;
    s_RenItem *m_front;         // +0x08
    uint m_total;               // +0x0c
    int _10[3];
    s_RenItem *m_1c;            // +0x1c
    uint m_n1c;                 // +0x20
    uint m_maxSorted;           // +0x24
    uint m_nSorted;             // +0x28
    s_RenItem *m_sorted;        // +0x2c
    int _30[12];
    uint m_maxRefl;             // +0x60
    uint m_nRefl;               // +0x64
    s_RenItem *m_refl;          // +0x68
    int _6c;
    uint m_maxBottom;           // +0x70
    uint m_nBottom;             // +0x74
    s_RenItem *m_bottom;        // +0x78

    void Add(I3D_obj *o, unsigned long flags);
};

static __forceinline bool SphereInPlanes(float r, c_Vector3 *pos, void *normals0, float *dists0, int n)
{
    float *dists = dists0;
    void *normals = normals0;
    bool inside;
    __asm {
        fld r
        fchs
        mov eax, pos
        fld dword ptr [eax + 8]
        fld dword ptr [eax + 4]
        fld dword ptr [eax]
        mov ebx, r
        mov ecx, n
        mov edx, 1
        mov esi, dists
        mov edi, normals
        push eax
    plane:
        fld dword ptr [edi]
        fmul st(0), st(1)
        fld dword ptr [edi + 4]
        fmul st(0), st(3)
        faddp st(1), st(0)
        fld dword ptr [edi + 8]
        fmul st(0), st(4)
        add edi, 12
        faddp st(1), st(0)
        fadd dword ptr [esi]
        fcom st(4)
        add esi, 4
        fstp dword ptr [esp]
        cmp [esp], ebx                  // compares the bits of the two floats
        jge outside
        dec ecx
        jnz plane
        _emit 0x3d                      // cmp eax, imm32: swallows the next instruction
        _emit 0
        _emit 0
    outside:
        mov dl, 0
        fstp dword ptr [esp]
        fstp dword ptr [esp]
        fstp dword ptr [esp]
        fstp dword ptr [esp]
        pop eax
        mov inside, dl
    }
    return inside;
}

// STUB: LOGS 0x100e4a80 asm plane test written; registers differ in the C++ part
void c_RenList::Add(I3D_obj *o, unsigned long flags)
{
    if (g_10fa62e0 & 1)
        o->Set(5, 0);

    s_RenSphere *s = o->m_sphere;
    if ((s->m_flags & 4) || (s->m_pos->m_flags & 4) || (s->m_pos->m_parent && s->m_pos->m_parent->IsFlag4())) {
        s->m_flags &= ~4;
        c_POS *pos = s->m_pos;
        pos->GetMatrix();
        s->m_world = LOG_10005de0(&s->m_local, pos->m_mat.m);
    }

    c_Vector3 center = o->m_sphere->m_world;
    s = o->m_sphere;
    c_POS *pos = s->m_pos;
    pos->GetScale(0);
    float radius = pos->m_maxScale * s->m_radius;
    uint bottomFlag = flags & 0x100000;
    int planes = bottomFlag ? 5 : 6;
    g_10ff0a50++;

    if (!SphereInPlanes(radius, &center, g_10fa69c8, g_10fe6d70, planes))
        return;

    s_RenMesh **list;
    uint n = o->GetMeshes(&list, 1);
    if (m_total + n > m_max) {
        LG(1, "c_RenderBuffer::AddObj: Too many items");
        return;
    }

    uint type = (o->m_4 >> 24) & 0xf;
    if (type == 2)
        o->m_28->m_8 = 0x80;

    uint i;
    if (flags & 0x100) {
        o->Set(3, g_10fa6a34);
        for (i = 0; i < n; i++) {
            m_1c->m_mesh = *list;
            m_1c->m_idx = i;
            m_1c->m_obj = o;
            m_1c++;
            list++;
        }
        m_n1c += n;
        return;
    }

    if (bottomFlag) {
        float dist = LOG_CamDist(o->m_8->m_pos);
        for (i = 0; i < n; i++) {
            if (m_nSorted >= m_maxSorted)
                return;
            m_sorted[m_nSorted].m_mesh = *list;
            m_sorted[m_nSorted].m_obj = o;
            m_sorted[m_nSorted].m_idx = i;
            m_sorted[m_nSorted].m_dist = dist;
            m_nSorted++;
            for (uint j = m_nSorted - 1; j > 0; j--) {
                if (m_sorted[j - 1].m_dist > m_sorted[j].m_dist)
                    break;
                s_RenItem t = m_sorted[j - 1];
                m_sorted[j - 1] = m_sorted[j];
                m_sorted[j] = t;
            }
            list++;
        }
        return;
    }

    for (i = 0; i < n; i++, list++) {
        m_front->m_dist = 0;
        if ((o->m_28 && o->m_28->m_8 < 0xff) || (*list && (*list)->m_4 > 2) || type == 2) {
            switch (type) {
            case 2:
                if (m_nBottom < m_maxBottom) {
                    m_bottom[m_nBottom].m_mesh = *list;
                    m_bottom[m_nBottom].m_obj = o;
                    m_bottom[m_nBottom].m_idx = i;
                    float dist = LOG_CamDist(o->m_8->m_pos);
                    m_bottom[m_nBottom].m_dist = dist;
                    m_nBottom++;
                } else
                    LG(2, "this->bottom_nrs");
                continue;
            case 3:
                if (m_nRefl < m_maxRefl) {
                    m_refl[m_nRefl].m_mesh = *list;
                    m_refl[m_nRefl].m_obj = o;
                    m_refl[m_nRefl].m_idx = i;
                    float dist = LOG_CamDist(o->m_8->m_pos);
                    m_refl[m_nRefl].m_dist = dist;
                    m_nRefl++;
                } else
                    LG(2, "this->refl_nrs");
                continue;
            default:
                float dist = LOG_CamDist(o->m_8->m_pos);
                m_front->m_dist = dist;
                break;
            }
        }
        m_front->m_mesh = *list;
        m_front->m_idx = i;
        m_front->m_obj = o;
        m_front++;
    }
    m_total += n;
    if (m_total >= m_max)
        COM_message("too many items");
}
