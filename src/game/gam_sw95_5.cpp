// Ground vegetation: scatters the plants of one type over its faces and sorts them into squares.
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

struct c_Vector3 { float x, y, z;
    c_Vector3() {} };
struct c_cface { c_Vector3 m_v[3]; };

__declspec(dllimport) int COM_COL_GR_GetTypeFaces(unsigned long type, c_cface **faces, unsigned long *num);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) int CALC_InterLineCface(c_Vector3 *pos, c_Vector3 *dir, c_cface *face, float *t, float *u);
__declspec(dllimport) void COM_SHM_InitPos(c_Vector3 *p);
__declspec(dllimport) float COM_SHM_IsLightActive(unsigned char a);

extern HANDLE g_1077774c;
extern int g_106aa318;

struct s_GAM_growBox { float x0, x1, y0, y1, z0, z1; };
struct s_GAM_growItem {
    c_Vector3 m_pos;
    float m_ang;
    unsigned int m_kind;
    float m_light;
};
struct s_GAM_growDef {
    int m_type;
    int m_4;
    float m_8;                      // +0x8 area per plant
    float m_c;                      // +0xc square size
};
class c_GAM_GROW_type;
struct s_GAM_growSq {
    c_GAM_GROW_type *m_0;
    unsigned int m_4;
    s_GAM_growItem *m_8;
};

class c_GAM_GROW_type {
public:
    void InitSqs();                                 // 0x100d51a0

    int SqAt(const c_Vector3 &p)
    {
        if (m_0->m_c != 0.0f) {
            int ix = (int)((p.x - m_box.x0) / m_0->m_c);
            int iy = (int)((p.y - m_box.y0) / m_0->m_c);
            if (ix >= 0 && ix < m_30 && iy >= 0 && iy < m_34)
                return iy * m_30 + ix;
        }
        return -1;
    }

    s_GAM_growDef *m_0;
    unsigned int m_4;               // +0x4 number of meshes
    int _08[4];
    s_GAM_growBox m_box;            // +0x18
    int m_30;
    int m_34;
    int m_38;
    s_GAM_growSq *m_3c;
};

#define RNDF() ((float)rand() * 6.10370189e-05f - 1.0f)

// STUB: GAME 0x100d51a0 registers and stack slots
void c_GAM_GROW_type::InitSqs()
{
    unsigned long num = 0;
    COM_COL_GR_GetTypeFaces(m_0->m_type, 0, &num);
    if (!num) {
        COM_message("c_GAM_GROW_type::_InitSqs() failed 001");
        return;
    }
    c_cface **faces = (c_cface **)HeapAlloc(g_1077774c, 0, num * 4);
    if (!COM_COL_GR_GetTypeFaces(m_0->m_type, faces, &num)) {
        COM_message("c_GAM_GROW_type::_InitSqs() failed 002");
        if (faces)
            HeapFree(g_1077774c, 0, faces);
        return;
    }
    s_GAM_growBox *boxes = (s_GAM_growBox *)HeapAlloc(g_1077774c, 0, num * sizeof(s_GAM_growBox));
    s_GAM_growBox all;
    all.x0 = 3.402823466e38f;
    all.y0 = 3.402823466e38f;
    all.z0 = 3.402823466e38f;
    all.x1 = -3.402823466e38f;
    all.y1 = -3.402823466e38f;
    all.z1 = -3.402823466e38f;
    unsigned int i, v;
    for (i = 0; i < num; i++) {
        s_GAM_growBox *b = &boxes[i];
        b->z0 = 3.402823466e38f;
        b->y0 = 3.402823466e38f;
        b->x0 = 3.402823466e38f;
        b->z1 = -3.402823466e38f;
        b->y1 = -3.402823466e38f;
        b->x1 = -3.402823466e38f;
        for (v = 0; v < 3; v++) {
            if (b->x0 > faces[i]->m_v[v].x)
                b->x0 = faces[i]->m_v[v].x;
            if (b->x1 < faces[i]->m_v[v].x)
                b->x1 = faces[i]->m_v[v].x;
            if (b->y0 > faces[i]->m_v[v].y)
                b->y0 = faces[i]->m_v[v].y;
            if (b->y1 < faces[i]->m_v[v].y)
                b->y1 = faces[i]->m_v[v].y;
            if (b->z0 > faces[i]->m_v[v].z)
                b->z0 = faces[i]->m_v[v].z;
            if (b->z1 < faces[i]->m_v[v].z)
                b->z1 = faces[i]->m_v[v].z;
        }
        if (all.x0 > b->x0)
            all.x0 = b->x0;
        if (all.x1 < b->x1)
            all.x1 = b->x1;
        if (all.y0 > b->y0)
            all.y0 = b->y0;
        if (all.y1 < b->y1)
            all.y1 = b->y1;
        if (all.z0 > b->z0)
            all.z0 = b->z0;
        if (all.z1 < b->z1)
            all.z1 = b->z1;
    }

    float step = (float)sqrt(m_0->m_8);
    s_GAM_growItem *items = 0;
    unsigned int cap = 0;
    unsigned int n = 0;
    for (i = 0; i < num; i++) {
        float t;
        float x, y;
        for (x = ((float)(int)((boxes[i].x0 - all.x0) / step) + 0.5f) * step + all.x0; x < boxes[i].x1; x += step) {
            for (y = ((float)(int)((boxes[i].y0 - all.y0) / step) + 0.5f) * step + all.y0; y < boxes[i].y1;
                 y += step) {
                c_Vector3 p, dir;
                p.x = RNDF() * step * 0.2f + x;
                p.y = RNDF() * step * 0.2f + y;
                p.z = boxes[i].z1 + 1.0f;
                dir.x = 0;
                dir.y = 0;
                dir.z = -1000.0f;
                if (CALC_InterLineCface(&p, &dir, faces[i], &t, 0)) {
                    p.x += dir.x * t;
                    p.y += dir.y * t;
                    p.z += dir.z * t;
                    if (n == cap) {
                        s_GAM_growItem *ni = (s_GAM_growItem *)HeapAlloc(g_1077774c, 0,
                                                                         cap * sizeof(s_GAM_growItem) + 0x3a980);
                        if (cap * sizeof(s_GAM_growItem)) {
                            memcpy(ni, items, cap * sizeof(s_GAM_growItem));
                            if (items)
                                HeapFree(g_1077774c, 0, items);
                        }
                        items = ni;
                        cap += 10000;
                    }
                    s_GAM_growItem *it = &items[n];
                    it->m_pos = p;
                    it->m_ang = RNDF() * 3.14159274f;
                    it->m_kind = (unsigned int)rand() % m_4;
                    if (g_106aa318) {
                        p.z += 1.2f;
                        COM_SHM_InitPos(&p);
                        it->m_light = COM_SHM_IsLightActive(0xff);
                    } else {
                        it->m_light = 1.0f;
                    }
                    n++;
                }
            }
        }
    }

    m_box = all;
    m_30 = (int)((all.x1 - all.x0) / m_0->m_c) + 1;
    m_34 = (int)((all.y1 - all.y0) / m_0->m_c) + 1;
    m_38 = m_30 * m_34;
    m_3c = (s_GAM_growSq *)HeapAlloc(g_1077774c, 0, m_38 * sizeof(s_GAM_growSq));
    memset(m_3c, 0, m_38 * sizeof(s_GAM_growSq));
    for (i = 0; i < n; i++)
        m_3c[SqAt(items[i].m_pos)].m_4++;
    for (i = 0; i < (unsigned int)m_38; i++) {
        if (m_3c[i].m_4 > 0) {
            m_3c[i].m_0 = this;
            m_3c[i].m_8 = (s_GAM_growItem *)HeapAlloc(g_1077774c, 0, m_3c[i].m_4 * sizeof(s_GAM_growItem));
            m_3c[i].m_4 = 0;
        }
    }
    for (i = 0; i < n; i++) {
        int k = SqAt(items[i].m_pos);
        m_3c[k].m_8[m_3c[k].m_4] = items[i];
        m_3c[k].m_4++;
    }
    LG(3, "type: %c  faces: %d  grows: %d   [ %2.2fMB]", (char)m_0->m_type, num, n,
       (n * 24.0f + (unsigned int)(m_38 * 12)) * 9.53674316e-07f);
    if (boxes)
        HeapFree(g_1077774c, 0, boxes);
    if (items)
        HeapFree(g_1077774c, 0, items);
    if (faces)
        HeapFree(g_1077774c, 0, faces);
}
