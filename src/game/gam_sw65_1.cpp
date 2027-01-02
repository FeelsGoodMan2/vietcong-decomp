// Drop remembered entries (and effects) within radius of a point, category by flag mask.

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3 operator-(c_Vector3 v) const;         // 0x100249b0
    float Dot(c_Vector3 b) const;                   // 0x10041d20
};
inline c_Vector3 V_Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
inline float V_Dot(c_Vector3 a, c_Vector3 b)
{
    c_Vector3 u = a;
    c_Vector3 v = b;
    return u.z * v.z + u.y * v.y + u.x * v.x;
}

struct s_GAM_sector {
    c_Vector3 m_pos;                // +0x00
    float m_r;                      // +0x0c
    int _10[8];
    s_GAM_sector *m_next;           // +0x30
};

struct s_GAM_noiO {
    int _00[15];
    s_GAM_noiO *m_next;             // +0x3c
};

struct s_GAM_memL0;
struct s_GAM_memL1;
struct s_GAM_memL2;
struct s_GAM_memL3;
struct s_GAM_fxSecA;
struct s_GAM_fxSecB;
struct s_GAM_fxSecE;
int GAM_Mem0_Forget(s_GAM_memL0 *l, c_Vector3 *p, float r);     // 0x100b00d0
int GAM_Mem1_Forget(s_GAM_memL1 *l, c_Vector3 *p, float r);     // 0x100b01f0
int GAM_Mem2_Forget(s_GAM_memL2 *l, c_Vector3 *p, float r);     // 0x100b0310
int GAM_Mem3_Forget(s_GAM_memL3 *l, c_Vector3 *p, float r);     // 0x100b0430
int GAM_FxSecTouchA(s_GAM_fxSecA **l, c_Vector3 *pos, float r); // 0x100b37c0
int GAM_FxSecTouchB(s_GAM_fxSecB **l, c_Vector3 *pos, float r); // 0x100b6490
int GAM_FxSecTouchC(s_GAM_fxSecB **l, c_Vector3 *pos, float r); // 0x100b9220
int GAM_FxSecTouchD(s_GAM_fxSecB **l, c_Vector3 *pos, float r); // 0x100bbf40
int GAM_100be650(s_GAM_noiO *o, c_Vector3 *pos, float r);       // 0x100be650
int GAM_FxSecTouchE(s_GAM_fxSecE **l, c_Vector3 *pos, float r); // 0x100c2d40

static __forceinline float V_DotR(const c_Vector3 &a, c_Vector3 b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// FUNCTION: GAME 0x100c3880
int GAM_100c3880(int *tab, int a, int b, int c)
{
    c_Vector3 *pos = (c_Vector3 *)a;
    float r = *(float *)&b;
    s_GAM_sector *s;

    if (0 != (c & 1)) {
        for (s = *(s_GAM_sector **)tab; s; s = s->m_next) {
            c_Vector3 d = V_Sub(*pos, s->m_pos);
            float rr = s->m_r;
            rr += r;
            if (d.Dot(d) <= rr * rr) {
                if (GAM_Mem0_Forget((s_GAM_memL0 *)s, pos, r))
                    return -1;
            }
        }
    }
    if (0 != (c & 2)) {
        for (s = *(s_GAM_sector **)tab; s; s = s->m_next) {
            float sr = s->m_r;
            c_Vector3 d;
            d = *pos - s->m_pos;
            float rr = sr + r;
            if (V_DotR(d, d) <= rr * rr) {
                if (GAM_Mem1_Forget((s_GAM_memL1 *)s, pos, r))
                    return -2;
            }
        }
    }
    if (0 != (c & 4)) {
        for (s = *(s_GAM_sector **)tab; s; s = s->m_next) {
            float sr = s->m_r;
            c_Vector3 d;
            d = *pos - s->m_pos;
            float rr = sr + r;
            if (d.Dot(d) <= rr * rr) {
                if (GAM_Mem2_Forget((s_GAM_memL2 *)s, pos, r))
                    return -3;
            }
        }
    }
    if (0 != (c & 8)) {
        for (s = *(s_GAM_sector **)tab; s; s = s->m_next) {
            float sr = s->m_r;
            c_Vector3 d;
            d = *pos - s->m_pos;
            float rr = sr + r;
            if (d.Dot(d) <= rr * rr) {
                if (GAM_Mem3_Forget((s_GAM_memL3 *)s, pos, r))
                    return -4;
            }
        }
    }
    if (0 != (c & 0x10)) {
        if (GAM_FxSecTouchA((s_GAM_fxSecA **)(tab + 4), pos, r))
            return -5;
    }
    if (0 != (c & 0x60)) {
        for (s_GAM_noiO *o = (s_GAM_noiO *)tab[0x1c]; o; o = o->m_next)
            if (GAM_100be650(o, pos, r))
                return -6;
    }
    if (0 != (c & 0x80)) {
        if (GAM_FxSecTouchB((s_GAM_fxSecB **)(tab + 0x4b), pos, r))
            return -7;
    }
    if (c & 0x100) {
        if (GAM_FxSecTouchC((s_GAM_fxSecB **)(tab + 0x63), pos, r))
            return -8;
    }
    if (c & 0x200) {
        if (GAM_FxSecTouchD((s_GAM_fxSecB **)(tab + 0x7b), pos, r))
            return -9;
    }
    if (c & 0x400) {
        if (GAM_FxSecTouchE((s_GAM_fxSecE **)(tab + 0x93), pos, r))
            return -10;
    }
    return 0;
}
