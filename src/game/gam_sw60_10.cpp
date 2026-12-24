// Swarm 60, part 10: AI search for a free position around.
#include <windows.h>
#include <math.h>
#include <stdlib.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float a, float b, float c) { x = a; y = b; z = c; }
};
struct s_GAM_ply60a {
    int _00[0x34];
    c_Vector3 m_d0;                 // +0xd0
};
extern unsigned int g_1080c770;
extern s_GAM_ply60a *g_1080c774[];

class c_GAM_ai9 {
public:
    int TestPos(float x, float y, float *z, int a, int b); // 0x101a8ea0 (b: c_Vector3 *, gets the position)
    int FindFree(float *z);
    s_GAM_ply60a *m_0;
};

inline float V_Dist(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return (float)sqrt(x * x + y * y + z * z);
}
inline float V_DistSq2(float x, float y, c_Vector3 b)
{
    float dx = x - b.x;
    float dy = y - b.y;
    return dx * dx + dy * dy;
}

// STUB: GAME 0x101a9070 register and float scheduling
int c_GAM_ai9::FindFree(float *z)
{
    c_Vector3 pos[10];
    unsigned int n = 0;
    for (int i = 0; i < (int)g_1080c770; i++) {
        s_GAM_ply60a *p = g_1080c774[i];
        if (p != m_0 && V_Dist(p->m_d0, m_0->m_d0) < 8.0f) {
            pos[n++] = p->m_d0;
            if (n == 10)
                break;
        }
    }
    float cx = m_0->m_d0.x;
    float cy = m_0->m_d0.y;
    for (int r = 0; r <= 4; r++) {
        float a1, a2;
        switch (rand() % 2) {
        case 0:
            a1 = cy + r * 0.6f;
            a2 = cy - r * 0.6f;
            break;
        case 1:
            a2 = cy + r * 0.6f;
            a1 = cy - r * 0.6f;
            break;
        }
        int k;
        unsigned int m;
        for (k = -r; k <= r; k++) {
            float x = k * 0.6f + cx;
            for (m = 0; m < n; m++)
                if (V_DistSq2(x, a1, pos[m]) < 1.0f)
                    break;
            if (m >= n && TestPos(x, a1, 0, 0, (int)z))
                return 1;
            for (m = 0; m < n; m++)
                if (V_DistSq2(x, a2, pos[m]) < 1.0f)
                    break;
            if (m >= n && TestPos(x, a2, 0, 0, (int)z))
                return 1;
        }
        switch (rand() % 2) {
        case 0:
            a1 = cx + r * 0.6f;
            a2 = cx - r * 0.6f;
            break;
        case 1:
            a2 = cx + r * 0.6f;
            a1 = cx - r * 0.6f;
            break;
        }
        for (k = -r + 1; k < r; k++) {
            float y = k * 0.6f + cy;
            for (m = 0; m < n; m++)
                if (V_DistSq2(a1, y, pos[m]) < 1.0f)
                    break;
            if (m >= n && TestPos(a1, y, 0, 0, (int)z))
                return 1;
            if (a1 != a2) {
                for (m = 0; m < n; m++)
                    if (V_DistSq2(a2, y, pos[m]) < 1.0f)
                        break;
                if (m >= n && TestPos(a2, y, 0, 0, (int)z))
                    return 1;
            }
        }
    }
    return 0;
}
