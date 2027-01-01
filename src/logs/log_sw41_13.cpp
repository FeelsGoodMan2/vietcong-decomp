// logs.dll: viewer centering on the faces of a model.
class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    c_Vector3 operator*(float f) const { c_Vector3 r; r.x = x * f; r.y = y * f; r.z = z * f; return r; }
};

inline c_Vector3 operator+(c_Vector3 a, const c_Vector3 &b) { c_Vector3 r; r.x = a.x + b.x; r.y = a.y + b.y; r.z = a.z + b.z; return r; }

struct s_Item {
    int _00[0x38 / 4];
    c_Vector3 m_pos;            // +0x38
    c_Vector3 m_e1;             // +0x44
    c_Vector3 m_e2;             // +0x50
};

struct s_ItemIter {
    int m_state;
    unsigned int m_idx;
    unsigned int m_flags;
};

struct s_LMV_app {
    int _00[2];
    c_Vector3 m_offset;         // +0x08
    c_Vector3 m_center;         // +0x14
};

extern s_LMV_app *g_10372930;

s_Item *LOG_10086880(s_ItemIter *it, unsigned int flags); // 0x10086880
s_Item *LOG_10086980(s_ItemIter *it); // 0x10086980

static __forceinline c_Vector3 V_AddV(c_Vector3 a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

// FUNCTION: LOGS 0x10086db0
void LOG_10086db0()
{
    s_ItemIter it;
    unsigned int n = 0;
    c_Vector3 sum;

    sum.x = 0.0f;
    sum.y = 0.0f;
    sum.z = 0.0f;

    for (s_Item *p = LOG_10086880(&it, 0xb); p; p = LOG_10086980(&it)) {
        c_Vector3 a = V_AddV(p->m_e1, p->m_pos);
        c_Vector3 b = V_AddV(p->m_e2, p->m_pos);
        c_Vector3 c = (a + p->m_pos + b) * 0.33333334f;

        n++;
        sum.x = sum.x + c.x;
        sum.y = sum.y + c.y;
        sum.z = sum.z + c.z;
    }

    if (n) {
        float f = (float)n;
        sum.x = sum.x / f;
        sum.y = sum.y / f;
        sum.z = sum.z / f;
    }

    g_10372930->m_offset.x = sum.x - g_10372930->m_center.x;
    g_10372930->m_offset.y = sum.y - g_10372930->m_center.y;
    g_10372930->m_offset.z = sum.z - g_10372930->m_center.z;
}
