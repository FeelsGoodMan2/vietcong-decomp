// Worker 71: creation of a dynamic physics object for a scene node.
#include <windows.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};
class c_PHS_do;
class c_COM_ColMat;
struct I3D_obj;
struct s_bound { float m[6]; };
struct s_GAM_matW { float m[4][4]; };

class c_GAM_posN {
public:
    void GetWorld(s_GAM_matW *m);                   // 0x10032ee0
    s_GAM_matW *Mat()
    {
        s_GAM_matW t;
        GetWorld(&t);
        return &m_c;
    }
    int _00[3];
    s_GAM_matW m_c;
};
struct s_ED_phsI {
    int _00;
    unsigned int m_04;
    unsigned long m_08;
    int m_0c;
    int m_10;
    float m_14;
};
struct s_NOD {
    s_NOD *m_0;
    c_GAM_posN *m_4;
    int _08[32];
    s_ED_phsI *m_88;
    c_PHS_do *m_8c;
};
struct s_ED_obj71 {
    int _00[2];
    s_NOD *m_8;
};
struct s_PHS_CreateDO {
    c_PHS_do *m_0;
    c_PHS_do *m_4;                  // owner
    s_NOD *m_8;
    c_GAM_posN *m_c;
    unsigned int m_10;              // flags
    c_COM_ColMat *m_14;             // material (name before the lookup)
    c_Vector3 m_18;                 // center
    int m_24;
    int m_28;
    float m_2c;
    unsigned int m_30;              // faces
    c_Vector3 *m_34;                // 3 points per face
    c_COM_ColMat **m_38;            // material per face
    int m_3c;
    unsigned int m_40;
    int m_44;
    c_COM_ColMat **m_48;
    int _4c[3];
    void *m_58[16];                 // buffers to free
    int m_98;
};

__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) int PHS_FillPHSInfoCollisions(I3D_obj *o, s_PHS_CreateDO *d, int *a);
__declspec(dllimport) s_NOD *BES_FindNodNameBegin(s_NOD *n, char *name, unsigned long len, int a, int b);
__declspec(dllimport) void COM_CalculateBound(s_bound *b, c_Vector3 *p, unsigned long n);
__declspec(dllimport) c_COM_ColMat *COM_COLMAT_GetFromName(unsigned long name, int a);
__declspec(dllimport) c_PHS_do *PHS_DO_Create(s_PHS_CreateDO *d);
__declspec(dllimport) void PHS_ReleasePHSInfo(s_PHS_CreateDO *d);
void GAM_101d00d0(float *a, int *indx, float *d);   // 0x101d00d0, LU decomposition
extern HANDLE g_1077774c;

// Back substitution of the LU decomposed matrix.
inline void GAM_LuSolve71(float (*a)[4], int *indx, float *b)
{
    int ii = -1;
    int i, k;
    for (i = 0; i < 4; i++) {
        int ip = indx[i];
        float sum = b[ip];
        b[ip] = b[i];
        if (ii >= 0)
            for (k = ii; k <= i - 1; k++)
                sum -= a[i][k] * b[k];
        else if (sum != 0.0)
            ii = i;
        b[i] = sum;
    }
    for (i = 3; i >= 0; i--) {
        float sum = b[i];
        for (k = i + 1; k < 4; k++)
            sum -= a[i][k] * b[k];
        b[i] = sum / a[i][i];
    }
}
inline void GAM_MatInverse71(s_GAM_matW *src, s_GAM_matW *out)
{
    s_GAM_matW a = *src;
    int indx[4];
    float d;
    GAM_101d00d0(&a.m[0][0], indx, &d);
    for (int j = 0; j < 4; j++) {
        float col[4];
        int i;
        for (i = 0; i < 4; i++)
            col[i] = 0.0f;
        col[j] = 1.0f;
        GAM_LuSolve71(a.m, indx, col);
        for (i = 0; i < 4; i++)
            out->m[i][j] = col[i];
    }
}
inline c_Vector3 GAM_MatPos71(s_GAM_matW *m)
{
    c_Vector3 v;
    if (!m) {
        v.x = v.y = v.z = 0.0f;
    } else {
        float w = 1.0f / m->m[3][3];
        v.x = w * m->m[3][0];
        v.y = w * m->m[3][1];
        v.z = w * m->m[3][2];
    }
    return v;
}
inline c_Vector3 GAM_MatMul71(c_Vector3 v, s_GAM_matW *m)
{
    if (!m)
        return v;
    c_Vector3 r;
    float w = 1.0f / (v.x * m->m[0][3] + v.z * m->m[2][3] + v.y * m->m[1][3] + m->m[3][3]);
    r.x = (v.z * m->m[2][0] + v.y * m->m[1][0] + v.x * m->m[0][0] + m->m[3][0]) * w;
    r.y = (v.z * m->m[2][1] + v.y * m->m[1][1] + v.x * m->m[0][1] + m->m[3][1]) * w;
    r.z = (v.z * m->m[2][2] + v.y * m->m[1][2] + v.x * m->m[0][2] + m->m[3][2]) * w;
    return r;
}

// STUB: GAME 0x10089f50 stack slot allocation of the inlined matrix inverse
void GAM_10089f50(s_ED_obj71 *o, int parentArg, int stat, int c, int noCol)
{
    s_NOD *nod = o->m_8;
    if (!nod->m_88) {
        COM_message("ED_BES_AddObjToPHS: nod->phs_init == NULL");
        return;
    }
    s_PHS_CreateDO d;
    memset(&d, 0, sizeof(d));
    d.m_14 = (c_COM_ColMat *)nod->m_88->m_08;
    d.m_10 = 0;
    if (nod->m_88->m_04 & 1)
        d.m_10 = 1;
    if (nod->m_88->m_04 & 2)
        d.m_10 |= 4;
    if (nod->m_88->m_04 & 8)
        d.m_10 |= 0x10;
    if (nod->m_88->m_04 & 0x10)
        d.m_10 |= 0x400;
    d.m_28 = nod->m_88->m_10;
    d.m_8 = nod;
    d.m_24 = nod->m_88->m_0c;
    d.m_2c = nod->m_88->m_14 * 1000.0f;

    if (!PHS_FillPHSInfoCollisions((I3D_obj *)o, &d, 0)) {
        s_NOD *t = BES_FindNodNameBegin(nod, "^T", 2, 1, 0);
        if (t) {
            s_GAM_matW inv;
            GAM_MatInverse71(nod->m_4->Mat(), &inv);
            c_Vector3 v = GAM_MatPos71(t->m_4->Mat());
            d.m_18 = GAM_MatMul71(v, &inv);
        } else {
            s_bound b;
            COM_CalculateBound(&b, d.m_34, d.m_30 * 3);
            d.m_18.x = (b.m[0] + b.m[1]) * 0.5f;
            d.m_18.y = (b.m[2] + b.m[3]) * 0.5f;
            d.m_18.z = (b.m[4] + b.m[5]) * 0.5f;
        }
    }

    if (parentArg) {
        s_NOD *parent = (s_NOD *)parentArg;
        d.m_c = parent->m_4;
        if (!parent->m_0 || !(d.m_4 = parent->m_0->m_8c))
            d.m_4 = 0;
    } else {
        s_NOD *parent = o->m_8;
        d.m_c = parent->m_4;
        if (!parent->m_0 || !(d.m_4 = parent->m_0->m_8c))
            d.m_4 = 0;
    }
    if (!stat)
        d.m_10 |= 2;
    if (noCol)
        d.m_10 |= 0x800;
    d.m_14 = COM_COLMAT_GetFromName((unsigned long)d.m_14, 0);

    if (d.m_30 && d.m_38) {
        c_COM_ColMat **p = (c_COM_ColMat **)HeapAlloc(g_1077774c, 0, d.m_30 * 4);
        for (unsigned int i = 0; i < d.m_30; i++)
            p[i] = COM_COLMAT_GetFromName((unsigned long)d.m_38[i], 0);
        d.m_38 = p;
        d.m_58[d.m_98] = p;
        d.m_98++;
    }
    if (d.m_40 && d.m_48) {
        c_COM_ColMat **p = (c_COM_ColMat **)HeapAlloc(g_1077774c, 0, d.m_40 * 4);
        for (unsigned int i = 0; i < d.m_40; i++)
            p[i] = COM_COLMAT_GetFromName((unsigned long)d.m_48[i], 0);
        d.m_48 = p;
        d.m_58[d.m_98] = p;
        d.m_98++;
    }
    o->m_8->m_8c = PHS_DO_Create(&d);
    PHS_ReleasePHSInfo(&d);
}
