#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

class c_Vector3 {
public:
    float x, y, z;
};

struct s_GAM_matW {
    float m[16];
};

struct s_GAM_xform30 {
    c_Vector3 m_pos;
    c_Vector3 m_rot;
    c_Vector3 m_scale;
};

class c_GAM_tree30 {
public:
    int IsHidden(); // 0x100332c0
};

class c_GAM_wnode30 {
public:
    c_GAM_tree30 *m_parent;
    int m_04;
    int m_08;
    s_GAM_matW m_world;
    int m_4c[4];
    s_GAM_xform30 *m_xform;
    int m_60;
    unsigned int m_flags;

    s_GAM_matW GetWorld(); // 0x10032ee0
};

struct s_ED_box30 {
    char m_pad[1];
};

struct s_ED_mesh30 {
    int m_00;
    int m_04;
    int m_08;
    s_ED_box30 *m_box;
};

struct s_ED_bbox30 {
    c_Vector3 m_local[8];
    c_Vector3 m_world[8];
    c_GAM_wnode30 *m_wn;
    unsigned int m_flags;
};

struct s_ED_obj80_30 {
    int m_00[4];
    s_ED_bbox30 *m_bbox;
};

struct s_ED_nod30 {
    int m_00;
    c_GAM_wnode30 *m_wn;
    char m_name[64];
    s_ED_mesh30 *m_mesh;
    int m_4c[13];
    s_ED_obj80_30 *m_80;
};

struct s_ED_slot30 {
    int m_00;
    float *m_bbox;
    s_ED_nod30 *m_node;
};

struct s_GAM_hent30 {
    unsigned int m_id;
    s_ED_nod30 *m_node;
};

struct s_GAM_dlgOpt30 {
    int m_0, m_4, m_8;
    int m_c, m_10, m_14;
    int m_18, m_1c, m_20;
    unsigned int m_24;
};

class c_GAM_drv30 {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void Refresh();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3c();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4c();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5c();
    virtual HWND GetHwnd();
    virtual HINSTANCE GetHinst();
};

void GAM_MatDecompose(s_GAM_matW *mat, float *rx, float *ry, float *rz, float *kx, float *ky, float *kz, float *tx, float *ty, float *tz); // 0x10041eb0
c_Vector3 GAM_Dehomogenize(const s_GAM_matW *m);                                // 0x100499d0
int ED_StatusSel();                                                             // 0x1004d100
c_Vector3 ED_TransformPoint(c_Vector3 *p, s_GAM_matW *m);                       // 0x1004e0f0
void ED_ChangeMode(unsigned long mode, int update);                             // 0x1004e910
void GAM_1009c780(float *b, s_ED_nod30 *ref, c_Vector3 *out);                   // 0x1009c780
BOOL CALLBACK GAM_OptDlgProc(HWND wnd, UINT msg, WPARAM wp, LPARAM lp);         // 0x1009cc10
void GAM_1009cfd0(s_ED_box30 *box, c_GAM_wnode30 *wn, c_Vector3 *out);          // 0x1009cfd0
void GAM_Nop_100a0af0();                                                        // 0x100a0af0
int GAM_MatFromDirUp(const c_Vector3 *a, const c_Vector3 *b, float *f);         // 0x1012db90
int GAM_DoTick(int active, int *quit);                                          // 0x10136b10
s_GAM_matW *GAM_RotVec(c_Vector3 *v, s_GAM_matW *m);                            // 0x101aea40

extern unsigned char g_1022eadc;
extern c_Vector3 *g_1022eae0;
extern s_ED_nod30 *g_1022fae8;
extern c_Vector3 *g_1022fc6c;
extern s_ED_slot30 **g_1022fc94;
extern unsigned int g_1022fc98;
extern s_GAM_hent30 *g_1022fc9c;
extern unsigned int g_1022fca0;
extern c_Vector3 *g_102536ec;
extern HWND g_1039570c;
extern c_Vector3 *g_1054c324;
extern c_Vector3 *g_1054ee54;
extern unsigned int g_106a2be8;
extern c_Vector3 g_106a2c50[8];
extern c_Vector3 *g_106a37b4;
extern HWND g_106ab764;
extern unsigned int g_106ab768;
extern int g_106ab76c;
extern c_GAM_drv30 *g_1077748c;
extern HANDLE g_1077774c;

static inline c_Vector3 *GetWorldCorners30(s_ED_nod30 *nd, int slotIdx, c_Vector3 *tmp8)
{
    if (nd->m_mesh && nd->m_mesh->m_box) {
        if (nd->m_80) {
            s_ED_bbox30 *bb = nd->m_80->m_bbox;
            if ((bb->m_flags & 4) || (bb->m_wn->m_flags & 4)
                || (bb->m_wn->m_parent && bb->m_wn->m_parent->IsHidden())) {
                bb->m_flags &= ~4u;
                bb->m_wn->GetWorld();
                for (int k = 0; k < 8; k++)
                    bb->m_world[k] = ED_TransformPoint(&bb->m_local[k], &bb->m_wn->m_world);
            }
            return bb->m_world;
        }
        GAM_1009cfd0(nd->m_mesh->m_box, nd->m_wn, g_106a2c50);
        return g_106a2c50;
    }
    if (slotIdx < 0) {
        unsigned int s;
        for (s = 0; s < g_1022fc98; s++) {
            if (g_1022fc94[s] && g_1022fc94[s]->m_node == nd)
                break;
        }
        slotIdx = (s < g_1022fc98) ? (int)s : -1;
    }
    GAM_1009c780(g_1022fc94[slotIdx]->m_bbox, nd, tmp8);
    return tmp8;
}

static inline c_Vector3 Cross30(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

static inline void Normalize30(c_Vector3 &v)
{
    float len = (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
    if (len > 0.0f) {
        float inv = 1.0f / len;
        v.x *= inv;
        v.y *= inv;
        v.z *= inv;
    }
}

static inline c_Vector3 MulMatPt30(const c_Vector3 &v, const s_GAM_matW &mat)
{
    const float *m = mat.m;
    float invW = 1.0f / (v.x * m[3] + v.y * m[7] + v.z * m[11] + m[15]);
    c_Vector3 r;
    r.x = (v.x * m[0] + v.y * m[4] + v.z * m[8] + m[12]) * invW;
    r.y = (v.x * m[1] + v.y * m[5] + v.z * m[9] + m[13]) * invW;
    r.z = (v.x * m[2] + v.y * m[6] + v.z * m[10] + m[14]) * invW;
    return r;
}

static inline c_Vector3 DehomogInline30(const s_GAM_matW *mat)
{
    c_Vector3 r;
    if (!mat) {
        r.x = 0.0f;
        r.y = 0.0f;
        r.z = 0.0f;
        return r;
    }
    float invW = 1.0f / mat->m[15];
    r.x = mat->m[12] * invW;
    r.y = mat->m[13] * invW;
    r.z = mat->m[14] * invW;
    return r;
}

static inline void DecomposeInline30(const s_GAM_matW *mat, float *rx, float *ry, float *rz,
    float *kx, float *ky, float *kz, float *tx, float *ty, float *tz)
{
    const float *m = mat->m;
    const float EPS = 1e-6f;
    const float PI = 3.14159265f;
    float cx, sx, cy, cz, sz;
    float sy;
    float a, d;

    if ((float)fabs(m[1]) < EPS && m[0] != 0.0f) {
        *rz = 0.0f;
        a = (float)atan2(m[2], m[0]);
        *ry = a;
        if ((float)fabs(a) > EPS) {
            sy = (float)sin(a);
            cy = (float)cos(a);
            if ((float)fabs(cy) > EPS)
                *kx = m[0] / cy;
            else
                *kx = m[2] / sy;
            a = (float)atan2(m[4], sy * m[5]);
            *rx = a;
            cx = (float)cos(a);
            d = (float)sin(a);
            if ((float)fabs(cx) > EPS) {
                *ky = m[5] / cx;
                if ((float)fabs(m[8]) > EPS && (float)fabs(sy) > EPS)
                    *kz = -(m[8] / (cx * sy));
                else
                    *kz = m[10] / (cx * cy);
            } else {
                *kz = m[9] / d;
                if ((float)fabs(m[4]) > EPS && (float)fabs(sy) > EPS)
                    *ky = m[4] / (d * sy);
                else
                    *ky = -(m[6] / (d * cy));
            }
        } else {
            *kx = m[0];
            a = (float)atan2(-m[6], m[5]);
            *rx = a;
            cx = (float)cos(a);
            d = (float)sin(a);
            if ((float)fabs(cx) < EPS) {
                *ky = -(m[6] / d);
                *kz = m[9] / d;
            } else {
                *ky = m[5] / cx;
                *kz = m[10] / cx;
            }
        }
    } else if ((float)fabs(m[0]) < EPS) {
        a = (float)atan2(-m[2], m[1]);
        *ry = a;
        cy = (float)cos(a);
        if ((float)fabs(cy) < EPS) {
            sy = (float)sin(a);
            *kx = m[2] / sy;
            *rx = (float)atan2(m[5], sy * m[4]);
        } else {
            *kx = -(m[1] / cy);
            *rx = (float)atan2(-m[6], cy * m[4]);
        }
        sx = (float)sin(*rx);
        cx = (float)cos(*rx);
        if ((float)fabs(m[0]) < EPS) {
            sy = (float)sin(*ry);
            *rz = (float)asin(-(m[1] / (cy * *kx)));
        } else {
            *rz = (float)acos(m[0] / (cy * *kx));
        }
        if ((float)fabs(cx) < EPS) {
            if ((float)fabs(m[5]) > EPS && (float)fabs(sy) > EPS)
                *ky = -(m[5] / (sx * sy));
            else
                *ky = -(m[6] / (sx * cy));
        } else {
            *ky = m[4] / cx;
        }
        if ((float)fabs(sx) > EPS)
            *kz = m[8] / sx;
        else if ((float)fabs(sy) > EPS)
            *kz = m[9] / (cx * sy);
        else
            *kz = m[10] / (cx * cy);
    } else {
        a = (float)atan2(-m[1], m[0]);
        *rz = a;
        cz = (float)cos(a);
        sz = (float)sin(a);
        d = -(sz * m[2] / m[1]);
        a = (float)atan(d);
        *ry = a;
        cy = (float)cos(a);
        sy = (float)sin(a);
        d *= cz;
        a = (float)atan2(d * m[10] + m[8], sz * m[10] / cy);
        *rx = a;
        cx = (float)cos(a);
        sx = (float)sin(a);

        if ((float)fabs(sy) > EPS) {
            *kx = m[2] / sy;
        } else {
            d = cz * cy;
            if ((float)fabs(d) > EPS) {
                *kx = m[0] / d;
            } else {
                d = -(sz * cy);
                if ((float)fabs(d) > EPS)
                    *kx = m[1] / d;
                else
                    *kx = 1.0f;
            }
        }
        if ((float)fabs(cz) > EPS)
            *ry = (float)atan2(m[2] / *kx, m[0] / (cz * *kx));
        else
            *ry = (float)atan2(m[2] / *kx, m[1] / (-(sz * *kx)));

        d = sx * cy;
        if ((float)fabs(d) > EPS) {
            *ky = -(m[6] / d);
        } else {
            d = cz * sx * sy + sz * cx;
            if ((float)fabs(d) > EPS) {
                *ky = m[4] / d;
            } else {
                d = cz * cx - sz * sx * sy;
                if ((float)fabs(d) > EPS)
                    *ky = m[5] / d;
                else
                    *ky = 1.0f;
            }
        }
        d = cx * cy;
        if ((float)fabs(d) > EPS) {
            *kz = m[10] / d;
        } else {
            d = sz * sx - cz * cx * sy;
            if ((float)fabs(d) > EPS) {
                *kz = m[8] / d;
            } else {
                d = sz * cx * sy + cz * sx;
                if ((float)fabs(d) > EPS)
                    *kz = m[9] / d;
                else
                    *kz = 1.0f;
            }
        }
    }

    *tx = m[12];
    *ty = m[13];
    *tz = m[14];

    if (*kx < 0.0f) {
        if (*ky < 0.0f) {
            *kx = -*kx;
            *ky = -*ky;
            *rx = -*rx;
            *ry = -*ry;
            *rz += PI;
        } else if (*kz < 0.0f) {
            *kx = -*kx;
            *kz = -*kz;
            *ry += PI;
            *rx = -*rx;
        }
    }
    if (*ky < 0.0f && *kz < 0.0f) {
        *ky = -*ky;
        *kz = -*kz;
        *rx += PI;
    }
}

// STUB: GAME 0x1009d400 frame 0x5d4 vs 0x7f8 from inlined vector/decompose temps
int GAM_1009d400(int a, void *b)
{
    if (!(g_1022eadc & 1)) {
        g_1022eadc |= 1;
        atexit(GAM_Nop_100a0af0);
    }

    c_Vector3 axisX;
    axisX.x = 1.0f; axisX.y = 0.0f; axisX.z = 0.0f;
    c_Vector3 axisY;
    axisY.x = 0.0f; axisY.y = 1.0f; axisY.z = 0.0f;

    switch (a) {
    case 1:
        if (g_106ab76c != 0 || g_106ab768 == 0xa)
            return 0;
        if (g_1022fca0 < 1) {
            if (g_1039570c)
                SendMessageA(g_1039570c, 0x402, 0x9d15, 0);
            return -1;
        }
        g_1022fae8 = 0;
        g_106a2be8 = g_106ab768;
        ED_ChangeMode(0xa, 1);
        if (g_1039570c) {
            SendMessageA(g_1039570c, 0x402, 0x9d0a, 1);
            if (g_1039570c)
                SendMessageA(g_1039570c, 0x402, 0x9d0a, 0);
        }
        g_106ab76c++;
        SendMessageA(g_106ab764, 0x401, 1, (LPARAM)"Target: NOTHING!");
        g_1054ee54 = 0;
        g_102536ec = 0;
        g_1054c324 = 0;
        g_106a37b4 = 0;
        g_1022eae0 = 0;
        g_1022fc6c = 0;
        return 0;

    case 2:
        {
            if (g_106ab768 != 0xa)
                return 0;
            if (b == 0) {
                for (unsigned int i = 0; i < g_1022fca0; i++) {
                    s_ED_nod30 *nd = g_1022fc9c[i].m_node ? g_1022fc9c[i].m_node : g_1022fc94[g_1022fc9c[i].m_id]->m_node;
                    nd->m_wn->m_xform->m_pos = g_106a37b4[i];
                    nd->m_wn->m_flags |= 4;
                    nd->m_wn->m_xform->m_rot = g_1022eae0[i];
                    nd->m_wn->m_flags |= 4;
                    nd->m_wn->m_xform->m_scale = g_1022fc6c[i];
                    nd->m_wn->m_flags |= 0xc;
                }
            }
            g_106ab76c--;
            ED_ChangeMode(g_106a2be8, 1);
            if (g_1039570c)
                SendMessageA(g_1039570c, 0x402, 0x9d15, 0);
            g_1022fae8 = 0;
            ED_StatusSel();
            if (g_1054ee54)
                HeapFree(g_1077774c, 0, g_1054ee54);
            g_1054ee54 = 0;
            g_102536ec = 0;
            g_1054c324 = 0;
            g_106a37b4 = 0;
            g_1022eae0 = 0;
            g_1022fc6c = 0;
            return 0;
        }

    case 3:
        {
            if (g_106ab768 != 0xa || g_1022fae8 != 0)
                return 0;
            s_GAM_hent30 *pick = (s_GAM_hent30 *)b;
            if (!pick || !pick->m_id || !g_1022fc94[pick->m_id] || !g_1022fc94[pick->m_id]->m_node)
                return 0;
            g_1054ee54 = (c_Vector3 *)HeapAlloc(g_1077774c, 0, g_1022fca0 * 72);
            if (!g_1054ee54)
                return -2;
            unsigned int n = g_1022fca0;
            g_102536ec = g_1054ee54 + n;
            g_1054c324 = g_102536ec + n;
            g_106a37b4 = g_1054c324 + n;
            g_1022eae0 = g_106a37b4 + n;
            g_1022fc6c = g_1022eae0 + n;
            for (unsigned int i = 0; i < g_1022fca0; i++) {
                s_ED_nod30 *nd = g_1022fc9c[i].m_node ? g_1022fc9c[i].m_node : g_1022fc94[g_1022fc9c[i].m_id]->m_node;
                g_1054ee54[i] = nd->m_wn->m_xform->m_pos;
                g_102536ec[i] = nd->m_wn->m_xform->m_rot;
                g_1054c324[i] = nd->m_wn->m_xform->m_scale;
                g_106a37b4[i] = nd->m_wn->m_xform->m_pos;
                g_1022eae0[i] = nd->m_wn->m_xform->m_rot;
                g_1022fc6c[i] = nd->m_wn->m_xform->m_scale;
            }
            g_1022fae8 = pick->m_node ? pick->m_node : g_1022fc94[pick->m_id]->m_node;
            char title[512];
            if (pick->m_node) {
                sprintf(title, "Target: '%s' : '%s'", g_1022fc94[pick->m_id]->m_node->m_name, g_1022fae8->m_name);
                SendMessageA(g_106ab764, 0x401, 1, (LPARAM)title);
                sprintf(title, "Align - [Target: '%s' : '%s']", g_1022fc94[pick->m_id]->m_node->m_name, g_1022fae8->m_name);
            } else {
                sprintf(title, "Target: '%s'", g_1022fc94[pick->m_id]->m_node->m_name);
                SendMessageA(g_106ab764, 0x401, 1, (LPARAM)title);
                sprintf(title, "Align - [Target: '%s']", g_1022fc94[pick->m_id]->m_node->m_name);
            }
            HWND hw = g_1077748c->GetHwnd();
            HINSTANCE hi = g_1077748c->GetHinst();
            DialogBoxParamA(hi, (LPCSTR)0x73, hw, GAM_OptDlgProc, (LPARAM)title);
            return 0;
        }

    case 4:
        {
            if (g_106ab768 != 0xa || !g_1022fae8)
                return 0;
            for (unsigned int i = 0; i < g_1022fca0; i++) {
                s_ED_nod30 *nd = g_1022fc9c[i].m_node ? g_1022fc9c[i].m_node : g_1022fc94[g_1022fc9c[i].m_id]->m_node;
                g_1054ee54[i] = nd->m_wn->m_xform->m_pos;
                g_102536ec[i] = nd->m_wn->m_xform->m_rot;
                g_1054c324[i] = nd->m_wn->m_xform->m_scale;
            }
            return 0;
        }

    case 5:
        {
            if (g_106ab768 != 0xa || !g_1022fae8)
                return 0;
            s_GAM_dlgOpt30 *opt = (s_GAM_dlgOpt30 *)b;

            for (unsigned int i = 0; i < g_1022fca0; i++) {
                s_ED_nod30 *nd = g_1022fc9c[i].m_node ? g_1022fc9c[i].m_node : g_1022fc94[g_1022fc9c[i].m_id]->m_node;
                nd->m_wn->m_xform->m_pos = g_1054ee54[i];
                nd->m_wn->m_flags |= 4;
                nd->m_wn->m_xform->m_rot = g_102536ec[i];
                nd->m_wn->m_flags |= 4;
                nd->m_wn->m_xform->m_scale = g_1054c324[i];
                nd->m_wn->m_flags |= 0xc;
            }

            c_Vector3 tgtPt;
            c_Vector3 tmp8[8];
            if (opt->m_24 & 0x10) {
                c_Vector3 *c = GetWorldCorners30(g_1022fae8, -1, tmp8);
                tgtPt = c[0];
                for (int k = 1; k < 8; k++) {
                    if (c[k].x < tgtPt.x) tgtPt.x = c[k].x;
                    if (c[k].y < tgtPt.y) tgtPt.y = c[k].y;
                    if (c[k].z < tgtPt.z) tgtPt.z = c[k].z;
                }
            } else if (opt->m_24 & 0x20) {
                c_Vector3 *c = GetWorldCorners30(g_1022fae8, -1, tmp8);
                tgtPt = c[0];
                for (int k = 1; k < 8; k++) {
                    tgtPt.x += c[k].x;
                    tgtPt.y += c[k].y;
                    tgtPt.z += c[k].z;
                }
                tgtPt.x *= 0.125f;
                tgtPt.y *= 0.125f;
                tgtPt.z *= 0.125f;
            } else if (opt->m_24 & 0x40) {
                g_1022fae8->m_wn->GetWorld();
                tgtPt = GAM_Dehomogenize(&g_1022fae8->m_wn->m_world);
            } else if (opt->m_24 & 0x80) {
                c_Vector3 *c = GetWorldCorners30(g_1022fae8, -1, tmp8);
                tgtPt = c[0];
                for (int k = 1; k < 8; k++) {
                    if (c[k].x > tgtPt.x) tgtPt.x = c[k].x;
                    if (c[k].y > tgtPt.y) tgtPt.y = c[k].y;
                    if (c[k].z > tgtPt.z) tgtPt.z = c[k].z;
                }
            }

            for (unsigned int pi = 0; pi < g_1022fca0; pi++) {
                s_ED_nod30 *nd = g_1022fc9c[pi].m_node ? g_1022fc9c[pi].m_node : g_1022fc94[g_1022fc9c[pi].m_id]->m_node;
                c_Vector3 srcPt;
                if (opt->m_24 & 1) {
                    c_Vector3 *c = GetWorldCorners30(nd, (int)g_1022fc9c[pi].m_id, tmp8);
                    srcPt = c[0];
                    for (int k = 1; k < 8; k++) {
                        if (c[k].x < srcPt.x) srcPt.x = c[k].x;
                        if (c[k].y < srcPt.y) srcPt.y = c[k].y;
                        if (c[k].z < srcPt.z) srcPt.z = c[k].z;
                    }
                } else if (opt->m_24 & 2) {
                    c_Vector3 *c = GetWorldCorners30(nd, (int)g_1022fc9c[pi].m_id, tmp8);
                    srcPt = c[0];
                    for (int k = 1; k < 8; k++) {
                        srcPt.x += c[k].x;
                        srcPt.y += c[k].y;
                        srcPt.z += c[k].z;
                    }
                    srcPt.x *= 0.125f;
                    srcPt.y *= 0.125f;
                    srcPt.z *= 0.125f;
                } else if (opt->m_24 & 4) {
                    nd->m_wn->GetWorld();
                    srcPt = GAM_Dehomogenize(&nd->m_wn->m_world);
                } else if (opt->m_24 & 8) {
                    c_Vector3 *c = GetWorldCorners30(nd, (int)g_1022fc9c[pi].m_id, tmp8);
                    srcPt = c[0];
                    for (int k = 1; k < 8; k++) {
                        if (c[k].x > srcPt.x) srcPt.x = c[k].x;
                        if (c[k].y > srcPt.y) srcPt.y = c[k].y;
                        if (c[k].z > srcPt.z) srcPt.z = c[k].z;
                    }
                }
                c_Vector3 d;
                d.x = tgtPt.x - srcPt.x;
                d.y = tgtPt.y - srcPt.y;
                d.z = tgtPt.z - srcPt.z;
                nd->m_wn->m_xform->m_pos.x += opt->m_0 ? d.x : 0.0f;
                nd->m_wn->m_xform->m_pos.y += opt->m_4 ? d.y : 0.0f;
                nd->m_wn->m_xform->m_pos.z += opt->m_8 ? d.z : 0.0f;
                nd->m_wn->m_flags |= 4;
            }

            // Target orthonormal frame (tX, tY, tZ)
            g_1022fae8->m_wn->GetWorld();
            c_Vector3 tOrig0 = GAM_Dehomogenize(&g_1022fae8->m_wn->m_world);
            c_Vector3 axTmp = axisX;
            g_1022fae8->m_wn->GetWorld();
            c_Vector3 tPx = ED_TransformPoint(&axTmp, &g_1022fae8->m_wn->m_world);
            c_Vector3 tX;
            tX.x = tPx.x - tOrig0.x;
            tX.y = tPx.y - tOrig0.y;
            tX.z = tPx.z - tOrig0.z;
            Normalize30(tX);

            g_1022fae8->m_wn->GetWorld();
            c_Vector3 tOrig1 = DehomogInline30(&g_1022fae8->m_wn->m_world);
            c_Vector3 ayTmp = axisY;
            g_1022fae8->m_wn->GetWorld();
            c_Vector3 tPy = ED_TransformPoint(&ayTmp, &g_1022fae8->m_wn->m_world);
            c_Vector3 tRawY;
            tRawY.x = tPy.x - tOrig1.x;
            tRawY.y = tPy.y - tOrig1.y;
            tRawY.z = tPy.z - tOrig1.z;
            c_Vector3 tTmpZ = Cross30(tX, tRawY);
            c_Vector3 tY = Cross30(tTmpZ, tX);
            Normalize30(tY);
            c_Vector3 tZ = Cross30(tX, tY);

            // Orientation alignment
            for (unsigned int ri = 0; ri < g_1022fca0; ri++) {
                s_ED_nod30 *nd = g_1022fc9c[ri].m_node ? g_1022fc9c[ri].m_node : g_1022fc94[g_1022fc9c[ri].m_id]->m_node;

                nd->m_wn->GetWorld();
                c_Vector3 nOrig0 = DehomogInline30(&nd->m_wn->m_world);
                axTmp = axisX;
                nd->m_wn->GetWorld();
                c_Vector3 nPx = ED_TransformPoint(&axTmp, &nd->m_wn->m_world);
                c_Vector3 nX;
                nX.x = nPx.x - nOrig0.x;
                nX.y = nPx.y - nOrig0.y;
                nX.z = nPx.z - nOrig0.z;
                Normalize30(nX);

                nd->m_wn->GetWorld();
                c_Vector3 nOrig1 = DehomogInline30(&nd->m_wn->m_world);
                ayTmp = axisY;
                nd->m_wn->GetWorld();
                c_Vector3 nPy = ED_TransformPoint(&ayTmp, &nd->m_wn->m_world);
                c_Vector3 nRawY;
                nRawY.x = nPy.x - nOrig1.x;
                nRawY.y = nPy.y - nOrig1.y;
                nRawY.z = nPy.z - nOrig1.z;
                c_Vector3 nTmpZ = Cross30(nX, nRawY);
                c_Vector3 nY = Cross30(nTmpZ, nX);
                Normalize30(nY);
                c_Vector3 nZ = Cross30(nX, nY);

                s_GAM_matW rotM;
                float rx, ry, rz, kx, ky, kz, tx, ty, tz;

                if (opt->m_c == 1) {
                    c_Vector3 rotAxis = Cross30(tX, nX);
                    float len = (float)sqrt(rotAxis.x * rotAxis.x + rotAxis.y * rotAxis.y + rotAxis.z * rotAxis.z);
                    if (len > 0.0f) {
                        float sc = (float)asin(len) / len;
                        rotAxis.x *= sc;
                        rotAxis.y *= sc;
                        rotAxis.z *= sc;
                        GAM_RotVec(&rotAxis, &rotM);
                        nX = MulMatPt30(nX, rotM);
                        Normalize30(nX);
                        c_Vector3 rY = MulMatPt30(nY, rotM);
                        c_Vector3 rZ = Cross30(nX, rY);
                        nY = Cross30(rZ, nX);
                        Normalize30(nY);
                        nZ = Cross30(nX, nY);
                        GAM_MatFromDirUp(&nY, &nZ, rotM.m);
                        DecomposeInline30(&rotM, &rx, &ry, &rz, &kx, &ky, &kz, &tx, &ty, &tz);
                        nd->m_wn->m_xform->m_rot.x = rx;
                        nd->m_wn->m_flags |= 4;
                        nd->m_wn->m_xform->m_rot.y = ry;
                        nd->m_wn->m_flags |= 4;
                        nd->m_wn->m_xform->m_rot.z = rz;
                        nd->m_wn->m_flags |= 4;
                    }
                }

                if (opt->m_10 == 1) {
                    c_Vector3 rotAxis = Cross30(tY, nY);
                    float len = (float)sqrt(rotAxis.x * rotAxis.x + rotAxis.y * rotAxis.y + rotAxis.z * rotAxis.z);
                    if (len > 0.0f) {
                        float sc = (float)asin(len) / len;
                        rotAxis.x *= sc;
                        rotAxis.y *= sc;
                        rotAxis.z *= sc;
                        GAM_RotVec(&rotAxis, &rotM);
                        nX = MulMatPt30(nX, rotM);
                        Normalize30(nX);
                        c_Vector3 rY = MulMatPt30(nY, rotM);
                        c_Vector3 rZ = Cross30(nX, rY);
                        nY = Cross30(rZ, nX);
                        Normalize30(nY);
                        nZ = Cross30(nX, nY);
                        GAM_MatFromDirUp(&nY, &nZ, rotM.m);
                        GAM_MatDecompose(&rotM, &rx, &ry, &rz, &kx, &ky, &kz, &tx, &ty, &tz);
                        nd->m_wn->m_xform->m_rot.x = rx;
                        nd->m_wn->m_flags |= 4;
                        nd->m_wn->m_xform->m_rot.y = ry;
                        nd->m_wn->m_flags |= 4;
                        nd->m_wn->m_xform->m_rot.z = rz;
                        nd->m_wn->m_flags |= 4;
                    }
                }

                if (opt->m_14 == 1) {
                    c_Vector3 rotAxis = Cross30(tZ, nZ);
                    float len = (float)sqrt(rotAxis.x * rotAxis.x + rotAxis.y * rotAxis.y + rotAxis.z * rotAxis.z);
                    if (len > 0.0f) {
                        float sc = (float)asin(len) / len;
                        rotAxis.x *= sc;
                        rotAxis.y *= sc;
                        rotAxis.z *= sc;
                        GAM_RotVec(&rotAxis, &rotM);
                        nX = MulMatPt30(nX, rotM);
                        Normalize30(nX);
                        c_Vector3 rY = MulMatPt30(nY, rotM);
                        c_Vector3 rZ = Cross30(nX, rY);
                        nY = Cross30(rZ, nX);
                        Normalize30(nY);
                        nZ = Cross30(nX, nY);
                        GAM_MatFromDirUp(&nY, &nZ, rotM.m);
                        GAM_MatDecompose(&rotM, &rx, &ry, &rz, &kx, &ky, &kz, &tx, &ty, &tz);
                        nd->m_wn->m_xform->m_rot.x = rx;
                        nd->m_wn->m_flags |= 4;
                        nd->m_wn->m_xform->m_rot.y = ry;
                        nd->m_wn->m_flags |= 4;
                        nd->m_wn->m_xform->m_rot.z = rz;
                        nd->m_wn->m_flags |= 4;
                    }
                }
            }

            // Scale alignment
            for (unsigned int si = 0; si < g_1022fca0; si++) {
                s_ED_nod30 *nd = g_1022fc9c[si].m_node ? g_1022fc9c[si].m_node : g_1022fc94[g_1022fc9c[si].m_id]->m_node;
                if (opt->m_18 == 1) {
                    nd->m_wn->m_xform->m_scale.x = g_1022fae8->m_wn->m_xform->m_scale.x;
                    nd->m_wn->m_flags |= 0xc;
                }
                if (opt->m_1c == 1) {
                    nd->m_wn->m_xform->m_scale.y = g_1022fae8->m_wn->m_xform->m_scale.y;
                    nd->m_wn->m_flags |= 0xc;
                }
                if (opt->m_20 == 1) {
                    nd->m_wn->m_xform->m_scale.z = g_1022fae8->m_wn->m_xform->m_scale.z;
                    nd->m_wn->m_flags |= 0xc;
                }
            }

            GAM_DoTick(1, 0);
            g_1077748c->Refresh();
            return 0;
        }
    }
    return 0;
}
