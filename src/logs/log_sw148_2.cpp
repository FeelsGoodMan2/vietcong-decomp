// logs.dll: SKE_* skeleton: pose update with an added animation, bone release, hand targets, one tick.
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
};

struct s_quat {
    float w, x, y, z;
};

struct s_ske_quat {
    float x, y, z, w;
};

class c_Matrix {
public:
    float m[4][4];
};

class c_ske_quats {
public:
    int m_0;                    // +0x00
    ulong m_n;                  // +0x04
    ulong m_8;                  // +0x08
    ulong m_nFrames;            // +0x0c
    ulong *m_ids;               // +0x10
    s_ske_quat *m_q;            // +0x14
    c_Vector3 *m_pos;           // +0x18
    float m_fps;                // +0x1c

    int Get(float t, ulong id, s_ske_quat *out); // 0x101084d0
};

// animation added on top of the pose
struct s_SKE_add {
    float m_time;               // +0x00
    float m_frame;              // +0x04
    c_ske_quats *m_quats;       // +0x08
    ulong m_idx;                // +0x0c
};

struct s_SKE_frame {
    char *m_data;               // +0x00
    float m_scale;              // +0x04
    c_Vector3 *m_pos;           // +0x08
    s_quat *m_quat;             // +0x0c
    int _10;
    c_Vector3 *m_rot;           // +0x14
    s_SKE_add *m_add;           // +0x18
};

class c_ske_bone;

struct s_ske_children {
    ulong m_n;                  // +0x00
    c_ske_bone *m_b[1];         // +0x04
};

class c_ske_bdata {
public:
    ulong m_refs;               // +0x00
    signed char *m_types;       // +0x04
    char *m_name;               // +0x08
    ulong m_idx;                // +0x0c

    void Release(); // 0x10106820
};

class c_ske_skelet;

class c_ske_bone {
public:
    ulong m_flags;              // +0x00
    c_ske_bdata *m_data;        // +0x04
    unsigned char m_nChan;      // +0x08
    unsigned short m_ofs;       // +0x0a
    s_quat m_q;                 // +0x0c
    c_Matrix m_mat;             // +0x1c
    c_Vector3 *m_5c;            // +0x5c
    c_Vector3 m_axis;           // +0x60
    float m_angle;              // +0x6c
    c_Vector3 m_pos;            // +0x70
    c_Vector3 m_end;            // +0x7c
    c_ske_bone *m_parent;       // +0x88
    s_ske_children *m_child;    // +0x8c
    s_quat m_90;                // +0x90
    int _a0;
    c_ske_skelet *m_ske;        // +0xa4

    void M_10105ea0(s_SKE_frame *f); // 0x10105ea0
    void M_10106390(s_SKE_frame *f); // 0x10106390
    void *M_10106b00(ulong flags); // 0x10106b00
};

// one stream played on the skeleton
class c_ske_play {
public:
    struct c_ske_stream *m_s;   // +0x00
    float m_time;               // +0x04
    float m_w;                  // +0x08

    void Pose(float *out, c_ske_skelet *sk); // 0x10105650
    void Blend(float *out, float k, c_ske_skelet *sk); // 0x101057b0
};

struct s_ske_adata {
    ulong m_refs;               // +0x00
    ulong m_stride;             // +0x04
    float m_fps;                // +0x08
    ulong m_nFrames;            // +0x0c
};

struct c_ske_stream {
    s_ske_adata *m_a;           // +0x00
};

class c_SKE_DTH {
public:
    ulong m_flags;              // +0x00
    float m_end;                // +0x04
    int _08[15];
    ulong m_size;               // +0x44
    char *m_data;               // +0x48

    void M_1005aed0(int a); // 0x1005aed0
    int M_1005a740(float dt); // 0x1005a740
};

struct s_SKE_skelet_Set {
    int m_0;                    // +0x00
    ulong m_n;                  // +0x04
    c_ske_play *m_play;         // +0x08
    c_Vector3 *m_pos;           // +0x0c
    c_Vector3 *m_ang;           // +0x10
    c_Vector3 *m_rot;           // +0x14
    s_SKE_add *m_add;           // +0x18
    c_Vector3 *m_pts;           // +0x1c
    c_Vector3 m_20;             // +0x20
    c_SKE_DTH *m_dth;           // +0x2c
    float m_dt;                 // +0x30
};

class c_ske_skelet {
public:
    int m_0;                    // +0x00
    c_ske_bone *m_root;         // +0x04
    ulong m_n;                  // +0x08
    char *m_c;                  // +0x0c
    ulong m_size;               // +0x10
    float m_14;                 // +0x14
    ulong m_nBones;             // +0x18
    c_ske_bone **m_bones;       // +0x1c

    void M_10106da0(c_Vector3 *pts, c_Vector3 *n, s_SKE_frame *f); // 0x10106da0
    void Set(s_SKE_skelet_Set *s); // 0x10107130
};

class c_ske_quats;

extern HANDLE g_110cb9f0;
extern ulong g_10ff7a3c;
extern int g_10ff7a40;
extern c_ske_quats *g_10ff7a28[5];

c_ske_quats *LOG_10106bc0(char *name); // 0x10106bc0
void LOG_1008cfd0(s_quat *q, float *m); // 0x1008cfd0
void LOG_1008d0f0(s_quat *q); // 0x1008d0f0
void LOG_1008d150(s_quat *a, s_quat *b, s_quat *r); // 0x1008d150
void LOG_1008d1e0(c_Vector3 *v, s_quat *q); // 0x1008d1e0
void LOG_1008d3f0(c_Vector3 *v, s_quat *q, c_Vector3 *r); // 0x1008d3f0

static inline void SKE_AxisQuat(s_quat *q, const c_Vector3 &ax, float angle)
{
    float half = angle * 0.5f;
    float inv = 1.0f / (float)sqrt(ax.x * ax.x + ax.y * ax.y + ax.z * ax.z);
    float sn = (float)sin(half) * inv;
    q->x = sn * ax.x;
    q->y = sn * ax.y;
    q->z = sn * ax.z;
    q->w = (float)cos(half);
}

static inline void SKE_Rotate(s_quat *d, s_quat *q)
{
    s_quat r;
    LOG_1008d150(d, q, &r);
    *d = r;
}

// STUB: LOGS 0x10106390 written from the disassembly
void c_ske_bone::M_10106390(s_SKE_frame *f)
{
    float *p = (float *)(f->m_data + m_ofs);
    float *pq = p;
    c_Vector3 v = m_pos;
    float scale = f->m_scale;
    s_quat *q = &m_q;
    if (!m_parent)
        *q = *f->m_quat;
    else
        *q = m_parent->m_q;
    s_quat rot;

    if (m_nChan && p) {
        for (ulong i = 0; i < m_nChan; i++) {
            switch (m_data->m_types[i]) {
            case 0:
                v.x += *p++ * scale;
                pq++;
                break;
            case 1:
                v.z += *p++ * scale;
                pq++;
                break;
            case 2:
                v.y -= *p++ * scale;
                pq++;
                break;
            case 6:
                LOG_1008d3f0(&v, q, &m_end);
                LOG_1008d150((s_quat *)pq, q, &rot);
                pq += 4;
                break;
            }
        }
        if (!f->m_rot || (f->m_rot[m_data->m_idx].x == 0.0f && f->m_rot[m_data->m_idx].y == 0.0f
                          && f->m_rot[m_data->m_idx].z == 0.0f)) {
            *q = rot;
        } else {
            s_quat e;
            LOG_1008d1e0(&f->m_rot[m_data->m_idx], &e);
            LOG_1008d150(&e, &rot, q);
        }
    } else {
        LOG_1008d3f0(&v, q, &m_end);
        if (f->m_rot && !(f->m_rot[m_data->m_idx].x == 0.0f && f->m_rot[m_data->m_idx].y == 0.0f
                          && f->m_rot[m_data->m_idx].z == 0.0f)) {
            s_quat e;
            LOG_1008d1e0(&f->m_rot[m_data->m_idx], &e);
            LOG_1008d150(q, &e, q);
        }
    }

    s_quat g;
    if (f->m_add->m_quats->Get(f->m_add->m_frame, m_data->m_idx, (s_ske_quat *)&g)) {
        s_quat t = *q;
        LOG_1008d150(&g, &t, q);
    }

    if (m_flags & 1) {
        s_quat c;
        c.w = q->w;
        c.x = -q->x;
        c.y = -q->y;
        c.z = -q->z;
        c_Vector3 ax;
        LOG_1008d3f0(&m_axis, &c, &ax);
        s_quat a;
        SKE_AxisQuat(&a, ax, m_angle);
        LOG_1008d150(&a, q, &rot);
        *q = rot;
        m_flags &= ~1;
    }
    LOG_1008d0f0(q);
    LOG_1008cfd0(q, &m_mat.m[0][0]);
    m_end.x += m_5c->x;
    m_end.y += m_5c->y;
    m_end.z += m_5c->z;
    m_mat.m[3][0] = f->m_pos->x + m_end.x;
    m_mat.m[3][1] = f->m_pos->y + m_end.y;
    m_mat.m[3][2] = f->m_pos->z + m_end.z;
    if (m_child) {
        for (ulong i = 0; i < m_child->m_n; i++)
            m_child->m_b[i]->M_10106390(f);
    }
}

// FUNCTION: LOGS 0x10106b00
void *c_ske_bone::M_10106b00(ulong flags)
{
    if (m_child) {
        for (ulong i = 0; i < m_child->m_n; i++) {
            if (m_child->m_b[i]) {
                m_child->m_b[i]->M_10106b00(1);
                m_child->m_b[i] = 0;
            }
        }
        if (m_child)
            HeapFree(g_110cb9f0, 0, m_child);
    }
    m_data->Release();
    if (flags & 1)
        ::operator delete(this);
    return this;
}

// STUB: LOGS 0x10106da0 written from the disassembly
void c_ske_skelet::M_10106da0(c_Vector3 *pts, c_Vector3 *n, s_SKE_frame *f)
{
    if (!pts)
        return;
    c_Vector3 d, c, ax;
    d.x = pts[1].x - pts[2].x;
    d.y = pts[1].y - pts[2].y;
    d.z = pts[1].z - pts[2].z;
    c.x = n->y * d.z - n->z * d.y;
    c.y = n->z * d.x - d.z * n->x;
    c.z = d.y * n->x - d.x * n->y;
    float a1 = (float)asin(d.z / (float)sqrt(d.z * d.z + d.y * d.y + d.x * d.x));
    s_quat q;
    ax.x = -1.0f;
    ax.y = 0.0f;
    ax.z = 0.0f;
    SKE_AxisQuat(&q, ax, a1);
    SKE_Rotate((s_quat *)(f->m_data + 0xc), &q);

    c_Vector3 e;
    e.x = pts[1].x - pts[0].x;
    e.y = pts[1].y - pts[0].y;
    e.z = pts[1].z - pts[0].z;
    float a2 = (float)asin(e.z / (float)sqrt(e.z * e.z + e.y * e.y + e.x * e.x));
    SKE_AxisQuat(&q, ax, -(a2 - a1));
    SKE_Rotate((s_quat *)(f->m_data + m_bones[11]->m_ofs), &q);

    c_Vector3 g;
    g.x = pts[2].x - pts[0].x;
    g.y = pts[2].y - pts[0].y;
    g.z = pts[2].z - pts[0].z;
    float a3 = (float)asin(g.z / (float)sqrt(g.z * g.z + g.y * g.y + g.x * g.x));
    SKE_AxisQuat(&q, ax, a3 + a1);
    SKE_Rotate((s_quat *)(f->m_data + m_bones[1]->m_ofs), &q);
    SKE_Rotate((s_quat *)(f->m_data + m_bones[6]->m_ofs), &q);

    float a4 = (float)asin(c.z / (float)sqrt(c.z * c.z + c.y * c.y + c.x * c.x));
    ax.x = 0.0f;
    ax.y = -1.0f;
    ax.z = 0.0f;
    SKE_AxisQuat(&q, ax, a4);
    SKE_Rotate((s_quat *)(f->m_data + 0xc), &q);
}

// STUB: LOGS 0x10107130 written from the disassembly
void c_ske_skelet::Set(s_SKE_skelet_Set *s)
{
    s_SKE_frame f;
    memset(&f, 0, sizeof(f));
    c_Vector3 pos;
    s_quat q;
    float t;
    if (s->m_dth && (s->m_dth->m_flags & 1)) {
        memcpy(m_c, s->m_dth->m_data, s->m_dth->m_size);
        pos = *(c_Vector3 *)s->m_dth->m_data;
        ((c_Vector3 *)m_c)->x = 0.0f;
        ((c_Vector3 *)m_c)->y = 0.0f;
        ((c_Vector3 *)m_c)->z = 0.0f;
        q.w = 1.0f;
        q.x = 0.0f;
        q.y = 0.0f;
        q.z = 0.0f;
    } else {
        if (s->m_dth) {
            float len = 0.0f;
            for (ulong i = 0; i < s->m_n; i++) {
                float l = s->m_play->m_s->m_a->m_nFrames / s->m_play->m_s->m_a->m_fps;
                if (l > len)
                    len = l;
            }
            s->m_dth->m_end = len - 0.5f;
        }
        pos = *s->m_pos;
        if (s->m_n > 1) {
            t = s->m_play[0].m_time;
            s->m_play[0].Pose((float *)m_c, this);
            for (ulong i = 1; i < s->m_n; i++) {
                s->m_play[i].Blend((float *)m_c, s->m_play[i].m_w, this);
                if (s->m_play[0].m_time < t)
                    t = s->m_play[i].m_time;
            }
        } else {
            s->m_play[0].Pose((float *)m_c, this);
            t = s->m_play[0].m_time;
        }
        LOG_1008d1e0(s->m_ang, &q);
        f.m_rot = s->m_rot;
    }
    f.m_quat = &q;
    if (g_10ff7a40 >= (ulong)3)
        g_10ff7a3c++;
    f.m_data = m_c;
    f.m_scale = m_14;
    f.m_pos = &pos;
    f._10 = 0;
    if (s->m_add) {
        f.m_add = s->m_add;
        if (s->m_add->m_idx == 0) {
            s->m_add->m_idx = rand() & 7;
            while (s->m_add->m_idx > 4)
                s->m_add->m_idx -= 4;
            s->m_add->m_idx++;
        }
        if (!g_10ff7a28[s->m_add->m_idx - 1]) {
            c_ske_quats *a;
            switch (s->m_add->m_idx - 1) {
            case 0:
                a = LOG_10106bc0("G\\!\\LArm.std");
                break;
            case 1:
                a = LOG_10106bc0("G\\!\\RArm.std");
                break;
            case 2:
                a = LOG_10106bc0("G\\!\\LHip.std");
                break;
            case 3:
                a = LOG_10106bc0("G\\!\\RHip.std");
                break;
            case 4:
                a = LOG_10106bc0("G\\!\\Throax.std");
                break;
            default:
                a = 0;
                break;
            }
            g_10ff7a28[s->m_add->m_idx - 1] = a;
            s->m_add->m_quats = g_10ff7a28[s->m_add->m_idx - 1];
        }
        s->m_add->m_quats = g_10ff7a28[s->m_add->m_idx - 1];
        if (s->m_add->m_quats) {
            s->m_add->m_frame = s->m_add->m_quats->m_fps * f.m_add->m_time;
            if (s->m_add->m_quats->m_nFrames < s->m_add->m_frame) {
                s->m_add->m_idx = 0;
            } else {
                M_10106da0(s->m_pts, &s->m_20, &f);
                m_root->M_10106390(&f);
                goto tick;
            }
        } else {
            s->m_add->m_idx = 0;
        }
    }
    M_10106da0(s->m_pts, &s->m_20, &f);
    m_root->M_10105ea0(&f);
tick:
    if (g_10ff7a40 >= (ulong)3)
        g_10ff7a3c++;
    if (s->m_dth && !(s->m_dth->m_flags & 1)) {
        if (t < s->m_dth->m_end)
            s->m_dth->M_1005aed0(*(int *)&s->m_dt);
        else
            s->m_dth->M_1005a740(s->m_dt);
    }
}
