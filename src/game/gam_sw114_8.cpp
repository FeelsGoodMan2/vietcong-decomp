// Arc length reparametrisation of a Hermite segment.
#include <math.h>

struct c_Vector3 {
    float x, y, z;
    ~c_Vector3() {}
    c_Vector3 Add(c_Vector3 v) const;               // 0x10020a10
};
c_Vector3 GAM_VecScale(float s, const c_Vector3 &v); // 0x10020f80

class c_GAM_curve2 {
public:
    void Build(unsigned int num);

    c_Vector3 m_00, m_0c, m_18, m_24;
    int m_30;                       // table is valid
    unsigned int m_34;              // table size
    float *m_38;
};

// STUB: GAME 0x100200a0 static local layout and x87 order, logic complete
void c_GAM_curve2::Build(unsigned int num)
{
    static float ts[500];
    static float len[500];
    static c_Vector3 pt[500];

    if (num || m_34 < 2) {
        if (num < 2)
            num = 2;
        else if (num > 500)
            num = 500;
        if (num != m_34) {
            if (m_38) {
                delete m_38;
                m_38 = 0;
            }
            m_34 = num;
            m_38 = new float[num];
            m_30 = 0;
        }
    }
    if (!m_30) {
        float step = 1.0f / (float)(m_34 - 1);
        float t = -step;
        int i = 0;
        while (t != 1.0f) {
            t += step;
            if (t > 1.0f)
                t = 1.0f;
            float s2 = t * t;
            float s3 = s2 * t;
            float a = 3.0f * s2;
            float b = s3 + s3;
            c_Vector3 d, c, e;
            float h11 = s3 - s2;
            d.x = h11 * m_24.x;
            d.y = h11 * m_24.y;
            d.z = h11 * m_24.z;
            float h01 = a - b;
            c.x = h01 * m_18.x;
            c.y = h01 * m_18.y;
            c.z = h01 * m_18.z;
            float h10 = t - (s2 + s2) + s3;
            e.x = h10 * m_0c.x;
            e.y = h10 * m_0c.y;
            e.z = h10 * m_0c.z;
            pt[i] = GAM_VecScale(1.0f - a + b, m_00).Add(e).Add(c).Add(d);
            ts[i] = t;
            if (i == 0)
                len[i] = 0.0f;
            else {
                float dx = pt[i].x - pt[i - 1].x;
                float dy = pt[i].y - pt[i - 1].y;
                float dz = pt[i].z - pt[i - 1].z;
                len[i] = (float)sqrt(dx * dx + dy * dy + dz * dz) + len[i - 1];
            }
            if (++i >= (int)m_34)
                break;
        }
        float u = -step;
        int j = 0;
        int k = 0;
        while (u != 1.0f) {
            u += step;
            if (u > 1.0f)
                u = 1.0f;
            if (j < i) {
                float want = u * len[i - 1];
                do {
                    if (len[j] > want)
                        break;
                    j++;
                } while (j < i);
            }
            if (j == i)
                m_38[k] = ts[i - 1];
            else
                m_38[k] = (u * len[i - 1] - len[j - 1]) / (len[j] - len[j - 1]) *
                              (ts[j] - ts[j - 1]) + ts[j - 1];
            if (++k >= (int)m_34)
                break;
        }
        m_30 = 1;
    }
}
