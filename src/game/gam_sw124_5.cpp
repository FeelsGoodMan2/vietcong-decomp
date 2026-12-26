// Swarm 124, part 5: LU decomposition, scatter of fragments after an explosion.
#include <math.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};
struct s_WEAP_missile;
extern s_WEAP_missile *g_1082ced0;
void GAM_101d4860(c_Vector3 *from, c_Vector3 *dir, float range, s_WEAP_missile *mis); // 0x101d4860
void GAM_101d00d0(float *a, int *indx, float *d);                                     // 0x101d00d0
void GAM_101d4ad0(c_Vector3 *pos, int a, int b, int c, float r);                      // 0x101d4ad0

// LU decomposition of a 4x4 matrix in place.
// STUB: GAME 0x101d00d0 fcom instead of fld
void GAM_101d00d0(float *a, int *indx, float *d)
{
    int i, j, k;
    int imax;
    float vv[4];
    *d = 1.0f;
    for (i = 0; i < 4; i++) {
        float big = 0.0f;
        for (j = 0; j < 4; j++) {
            float t = (float)fabs(a[i * 4 + j]);
            if (t > big)
                big = t;
        }
        vv[i] = 1.0f / big;
    }
    for (j = 0; j < 4; j++) {
        for (i = 0; i < j; i++) {
            float sum = a[i * 4 + j];
            for (k = 0; k < i; k++)
                sum -= a[i * 4 + k] * a[k * 4 + j];
            a[i * 4 + j] = sum;
        }
        float big = 0.0f;
        for (i = j; i < 4; i++) {
            float sum = a[i * 4 + j];
            for (k = 0; k < j; k++)
                sum -= a[i * 4 + k] * a[k * 4 + j];
            a[i * 4 + j] = sum;
            float dum = (float)fabs(sum) * vv[i];
            if (dum >= big) {
                big = dum;
                imax = i;
            }
        }
        if (j != imax) {
            for (k = 0; k < 4; k++) {
                float t = a[imax * 4 + k];
                a[imax * 4 + k] = a[j * 4 + k];
                a[j * 4 + k] = t;
            }
            *d = -*d;
            vv[imax] = vv[j];
        }
        indx[j] = imax;
        if (a[j * 4 + j] == 0.0f)
            a[j * 4 + j] = 1.0e-20f;
        if (j != 3) {
            float dum = 1.0f / a[j * 4 + j];
            for (i = j + 1; i < 4; i++)
                a[i * 4 + j] *= dum;
        }
    }
}

struct s_GAM_mat4 { float m[4][4]; };
// Rotation from three angles; only the elements the original computes.
__forceinline void GAM_Euler(s_GAM_mat4 &m, float x, float y, float z)
{
    float cx = (float)cos(x);
    float cy = (float)cos(y);
    float cz = (float)cos(z);
    float sx = (float)sin(x);
    float sy = (float)sin(y);
    float sz = (float)sin(z);
    m.m[0][0] = cz * cy;
    m.m[0][1] = -(sz * cy);
    m.m[1][0] = sy * sx * cz + sz * cx;
    m.m[1][1] = cz * cx - sz * sy * sx;
    m.m[1][2] = -(sx * cy);
    m.m[2][0] = sz * sx - sy * cz * cx;
    m.m[2][1] = sz * sy * cx + sx * cz;
    m.m[2][2] = cy * cx;
}

// STUB: GAME 0x101d4ad0 dead matrix stores, frame
void GAM_101d4ad0(c_Vector3 *pos, int a, int b, int c, float r)
{
    c_Vector3 from = *pos;
    from.z += 0.45f;
    for (int n = 25; n; n--) {
        float t = rand() * 3.05185094e-05f;
        t *= t;
        if (rand() % 2)
            t = -t;
        t *= *(float *)&b;
        float u = (rand() * 6.10370189e-05f - 1.0f) * *(float *)&c + *(float *)&a;
        s_GAM_mat4 m;
        GAM_Euler(m, t, 0.0f, u);
        c_Vector3 dir;
        dir.x = m.m[1][0];
        dir.y = m.m[1][1];
        dir.z = m.m[1][2];
        GAM_101d4860(&from, &dir, r, g_1082ced0);
    }
}
