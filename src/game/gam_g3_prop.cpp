// Complete editor + game implementation of s_ED_slot::RecordUndo (0x1003ac70)
// and s_ED_slot::Prop (0x1003ba50). Kept in its own file without touching gam_sw103_7.cpp.
#include <windows.h>
#include <math.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}

    c_Vector3 Sub(float a, float b, float c) const;   // 0x100249b0
    c_Vector3 Cross(float a, float b, float c) const; // 0x10024fc0
    void Normalize();                                 // 0x10025020
    float Length();                                   // 0x1002f010
    c_Vector3 Div(float s) const;                     // 0x10041cd0
    float Dot(float a, float b, float c);             // 0x10041d20
};

class c_Vector3C : public c_Vector3 {
public:
    c_Vector3C(float a, float b, float c);            // 0x100209f0
};

class c_Matrix {
public:
    float m[16];

    void Identity();                                  // 0x10029b70
    c_Matrix &operator*=(const c_Matrix &b);          // 0x10031e70
    c_Matrix operator*(const c_Matrix &b) const;      // 0x10033f80
    c_Matrix *Init(int ident);                        // 0x10041d40
    void SetTranslate(float x, float y, float z);     // 0x10041d80
    void Translate(float x, float y, float z);        // 0x10041dc0
};

struct s_GAM_xformP {
    c_Vector3 m_pos;
    c_Vector3 m_rot;
    c_Vector3 m_scale;
};

class c_POS {
public:
    c_POS *m_parent;
    unsigned int m_nDeps;
    unsigned int **m_deps;
    c_Matrix m_world;
    int m_4c[4];
    s_GAM_xformP *m_xform;
    int m_60;
    unsigned int m_flags;
    c_Matrix *m_mat68;

    c_Matrix GetWorld();                              // 0x10032ee0
    int IsHidden();                                   // 0x100332c0
    void SetPos(float x, float y, float z);           // 0x10042570
    void SetRot(float x, float y, float z);           // 0x100425a0
    void SetScale(float x, float y, float z);         // 0x100425d0
    void SetParent(c_POS *p);                         // 0x10042600
    c_Vector3 GetPos();                               // 0x100427e0
};

class c_REN_Bbox;
class c_COM_sndsw;
class c_COM_event;
struct s_lig_light;
struct s_GAM_rayQ;
struct s_GAM_selList;

struct s_sphere {
    c_Vector3 m_pos;
    float m_rad;
};

struct s_ED_meshP {
    int m_00[3];
    c_REN_Bbox *m_box;
};

struct s_NOD {
    s_NOD *m_00;
    c_POS *m_4;
    int m_08[16];
    s_ED_meshP *m_48;
    int m_4c;
    int m_50;
    int m_54;
    unsigned int m_58;
    float m_5c;
    int m_60[7];
    int m_7c;
    void *m_80;
};

struct s_ED_cmdP {
    int m_size;
    s_ED_cmdP *m_next;
    s_ED_cmdP *m_prev;
    int m_type;
    int m_group;
    int m_data[1];
};

class c_ED_undoP {
public:
    int m_flags;
    int m_04[3];
    s_ED_cmdP *m_undoHead;
    s_ED_cmdP *m_undoTail;
    s_ED_cmdP *m_redoHead;

    void FreeChain(s_ED_cmdP *p);                     // 0x1005fe20
    void Append(s_ED_cmdP *e);                        // 0x1005fe50
};

struct s_ED_slot;

class c_ED_entListP {
public:
    int GetEntityID(s_ED_slot *p);                    // 0x1004a1b0
};

struct s_ED_vtxP {
    float x, y, z;
    unsigned int color;
};

#define VP_1(n) virtual void V_##n();
#define VP_4(n) VP_1(n##_0) VP_1(n##_1) VP_1(n##_2) VP_1(n##_3)
#define VP_16(n) VP_4(n##_0) VP_4(n##_1) VP_4(n##_2) VP_4(n##_3)

class c_GAM_drvP {
public:
    VP_16(a) VP_4(b) VP_4(c) VP_4(d)
    virtual float *GetCamPos();                       // 0x70 (28)
    VP_16(e) VP_4(f) VP_1(g0)
    virtual void DrawPrim(void *v, int cnt, int fvf, int type, int a, int b, int c, int d); // 0xc8 (50)
    VP_16(h) VP_4(i)
    virtual void SetState11c(int v);                  // 0x11c (71)
    VP_4(j)
    virtual void SetState130(int v);                  // 0x130 (76)
};

__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void LG(unsigned long level, char *fmt, ...);
__declspec(dllimport) c_Matrix *SetToBaseMatrix(c_Vector3 *x, c_Vector3 *y, c_Vector3 *z, c_Matrix *out);
__declspec(dllimport) c_Matrix *SetFromBaseMatrix(c_Vector3 *x, c_Vector3 *y, c_Vector3 *z, c_Matrix *out);
__declspec(dllimport) c_Matrix *SetRotationMatrix(c_Vector3 *axis, float ang, c_Matrix *out);
__declspec(dllimport) void LIG_LIGHT_SetDirection(s_lig_light *l, c_Vector3 *dir);
__declspec(dllimport) void BES_RenderNOD_HIE(s_NOD *n, s_NOD *root);
__declspec(dllimport) void REN_Bbox_Render(c_REN_Bbox *b, c_POS *p, unsigned long col, int fl);
__declspec(dllimport) void COM_WP_RenderWays(short id);
__declspec(dllimport) void COM_SndSw_RenderRads(c_COM_sndsw *s);
__declspec(dllimport) void COM_EVENT_RenderRads(c_COM_event *e);
__declspec(dllimport) void COM_RenderSphere(s_sphere *sp, int segs, c_Matrix *m, unsigned long col, int flag);
__declspec(dllimport) int BES_NOD_Is_Child(s_NOD *a, s_NOD *b);
__declspec(dllimport) void BES_NOD_SetParent(s_NOD *n, s_NOD *p);
__declspec(dllimport) void BES_POS_FillMoveFromMatrix(c_POS *p, c_Matrix *m);

c_Vector3 GUI_Project(const c_Vector3 &v, const c_Matrix *m);                                                    // 0x10025340
c_Matrix GAM_MatMul(c_Matrix a, c_Matrix b);                                                                     // 0x10033250
void ED_MatFromAngles(c_Matrix *m, float rx, float ry, float rz, float sx, float sy, float sz, float tx, float ty, float tz); // 0x1003a520
c_Matrix ED_MatInv(const c_Matrix &m);                                                                           // 0x1003a7d0
void GAM_MatDecompose(c_Matrix *mat, float *rx, float *ry, float *rz, float *kx, float *ky, float *kz, float *tx, float *ty, float *tz); // 0x10041eb0
int ED_NodeIsHidden(s_NOD *n);                                                                                   // 0x100430b0
int GAM_TreeAny(s_NOD *n);                                                                                       // 0x10043280

extern int g_101fc3fc;
extern float g_101fdad0;
extern c_ED_entListP g_1022fc70;
extern s_NOD *g_1022fc90;
extern s_ED_slot **g_1022fc94;
extern unsigned int g_1022fc98;
extern int g_1025324c;
extern int g_1054dac4;
extern c_ED_undoP g_1054eee8;
extern HWND g_106a1e84;
extern int g_106abb84;
extern c_GAM_drvP *g_1077748c;
extern HANDLE g_1077774c;

struct s_ED_slot {
    char *m_0;
    c_REN_Bbox *m_4;
    s_NOD *m_8;

    void *ScalarDtor(unsigned int flags);             // 0x10042860
    void Init();                                      // 0x100428d0
    void Visit(s_GAM_selList *l);                     // 0x100434a0
    void Query(s_GAM_rayQ *q);                        // 0x10043b10
    void RecordUndo(int a, s_NOD *e, void *data);     // 0x1003ac70
    void Prop(int a, s_NOD *e, void *data);           // 0x1003ba50
};

static inline unsigned int FindSlotIdP(s_ED_slot *self)
{
    for (unsigned int i = 0; i < g_1022fc98; i++) {
        if (g_1022fc94[i] == self)
            return i;
    }
    LG(1, "c_ED_ent_list::GetEntityID");
    return 0;
}

static inline void AppendUndoFreeP(s_ED_cmdP *cmd)
{
    if (g_1054eee8.m_redoHead) {
        s_ED_cmdP *p = g_1054eee8.m_redoHead;
        while (p) {
            s_ED_cmdP *nx = p->m_next;
            if (p)
                HeapFree(g_1077774c, 0, p);
            p = nx;
        }
        g_1054eee8.m_redoHead = 0;
    }
    cmd->m_group = g_1025324c;
    if (g_1054eee8.m_undoHead) {
        g_1054eee8.m_undoTail->m_next = cmd;
        cmd->m_prev = g_1054eee8.m_undoTail;
        cmd->m_next = 0;
        g_1054eee8.m_undoTail = cmd;
    } else {
        g_1054eee8.m_undoTail = cmd;
        g_1054eee8.m_undoHead = cmd;
        cmd->m_next = 0;
        cmd->m_prev = 0;
    }
    g_1054eee8.m_flags |= 3;
}

static inline void AppendUndoChainP(s_ED_cmdP *cmd)
{
    if (g_1054eee8.m_redoHead) {
        g_1054eee8.FreeChain(g_1054eee8.m_redoHead);
        g_1054eee8.m_redoHead = 0;
    }
    cmd->m_group = g_1025324c;
    if (g_1054eee8.m_undoHead) {
        g_1054eee8.m_undoTail->m_next = cmd;
        cmd->m_prev = g_1054eee8.m_undoTail;
        cmd->m_next = 0;
        g_1054eee8.m_undoTail = cmd;
    } else {
        g_1054eee8.m_undoTail = cmd;
        g_1054eee8.m_undoHead = cmd;
        cmd->m_next = 0;
        cmd->m_prev = 0;
    }
    g_1054eee8.m_flags |= 3;
}

// STUB: GAME 0x1003ac70 inline helper sharing and switch register choice
void s_ED_slot::RecordUndo(int a, s_NOD *e, void *data)
{
    switch (a) {
    case 3:
    case 4:
    case 5:
    case 6:
        if (e) {
            s_ED_cmdP *cmd = (s_ED_cmdP *)HeapAlloc(g_1077774c, 0, 0x30);
            cmd->m_size = 0x30;
            cmd->m_type = 0x21;
            cmd->m_data[0] = FindSlotIdP(this);
            cmd->m_data[1] = e->m_50;
            cmd->m_data[2] = e->m_54;
            c_Vector3 *v = (c_Vector3 *)&cmd->m_data[3];
            v->x = 0.0f; v->y = 0.0f; v->z = 0.0f;
            if (a == 3) v->x = *(float *)data;
            else if (a == 4) v->y = *(float *)data;
            else if (a == 5) v->z = *(float *)data;
            else if (a == 6) *v = *(c_Vector3 *)data;
            AppendUndoFreeP(cmd);
        } else {
            s_ED_cmdP *cmd = (s_ED_cmdP *)HeapAlloc(g_1077774c, 0, 0x24);
            cmd->m_size = 0x24;
            cmd->m_type = 0x20;
            cmd->m_data[0] = FindSlotIdP(this);
            c_Vector3 *v = (c_Vector3 *)&cmd->m_data[1];
            v->x = 0.0f; v->y = 0.0f; v->z = 0.0f;
            if (a == 3) v->x = *(float *)data;
            else if (a == 4) v->y = *(float *)data;
            else if (a == 5) v->z = *(float *)data;
            else if (a == 6) *v = *(c_Vector3 *)data;
            AppendUndoFreeP(cmd);
        }
        break;

    case 7:
        if (e) {
            s_ED_cmdP *cmd = (s_ED_cmdP *)HeapAlloc(g_1077774c, 0, 0x30);
            cmd->m_size = 0x30;
            cmd->m_type = 0x1f;
            cmd->m_data[0] = FindSlotIdP(this);
            cmd->m_data[1] = e->m_50;
            cmd->m_data[2] = e->m_54;
            *(c_Vector3 *)&cmd->m_data[3] = *(c_Vector3 *)data;
            AppendUndoChainP(cmd);
        } else {
            s_ED_cmdP *cmd = (s_ED_cmdP *)HeapAlloc(g_1077774c, 0, 0x24);
            cmd->m_size = 0x24;
            cmd->m_type = 0x1e;
            cmd->m_data[0] = FindSlotIdP(this);
            *(c_Vector3 *)&cmd->m_data[1] = *(c_Vector3 *)data;
            g_1054eee8.Append(cmd);
        }
        break;

    case 8:
        if (e) {
            s_ED_cmdP *cmd = (s_ED_cmdP *)HeapAlloc(g_1077774c, 0, 0x38);
            cmd->m_size = 0x38;
            cmd->m_type = 0x23;
            cmd->m_data[0] = FindSlotIdP(this);
            cmd->m_data[1] = e->m_50;
            cmd->m_data[2] = e->m_54;
            c_Vector3 *src = (c_Vector3 *)data;
            *(c_Vector3 *)&cmd->m_data[3] = src[0];
            *(c_Vector3 *)&cmd->m_data[6] = src[1];
            AppendUndoChainP(cmd);
        } else {
            s_ED_cmdP *cmd = (s_ED_cmdP *)HeapAlloc(g_1077774c, 0, 0x30);
            cmd->m_size = 0x30;
            cmd->m_type = 0x22;
            cmd->m_data[0] = FindSlotIdP(this);
            c_Vector3 *src = (c_Vector3 *)data;
            *(c_Vector3 *)&cmd->m_data[1] = src[0];
            *(c_Vector3 *)&cmd->m_data[4] = src[1];
            AppendUndoChainP(cmd);
        }
        break;

    case 9:
        if (e) {
            s_ED_cmdP *cmd = (s_ED_cmdP *)HeapAlloc(g_1077774c, 0, 0x38);
            cmd->m_size = 0x38;
            cmd->m_type = 0x25;
            cmd->m_data[0] = FindSlotIdP(this);
            cmd->m_data[1] = e->m_50;
            cmd->m_data[2] = e->m_54;
            c_Vector3 *src = (c_Vector3 *)data;
            *(c_Vector3 *)&cmd->m_data[3] = src[0];
            *(c_Vector3 *)&cmd->m_data[6] = src[1];
            AppendUndoChainP(cmd);
        } else {
            s_ED_cmdP *cmd = (s_ED_cmdP *)HeapAlloc(g_1077774c, 0, 0x30);
            cmd->m_size = 0x30;
            cmd->m_type = 0x24;
            cmd->m_data[0] = FindSlotIdP(this);
            c_Vector3 *src = (c_Vector3 *)data;
            *(c_Vector3 *)&cmd->m_data[1] = src[0];
            *(c_Vector3 *)&cmd->m_data[4] = src[1];
            AppendUndoChainP(cmd);
        }
        break;

    case 0xa:
        if (e) {
            s_ED_cmdP *cmd = (s_ED_cmdP *)HeapAlloc(g_1077774c, 0, 0x30);
            cmd->m_size = 0x30;
            cmd->m_type = 0xd;
            cmd->m_data[0] = FindSlotIdP(this);
            cmd->m_data[1] = e->m_50;
            cmd->m_data[2] = e->m_54;
            *(c_Vector3 *)&cmd->m_data[3] = *(c_Vector3 *)data;
            AppendUndoFreeP(cmd);
        } else {
            s_ED_cmdP *cmd = (s_ED_cmdP *)HeapAlloc(g_1077774c, 0, 0x24);
            cmd->m_size = 0x24;
            cmd->m_type = 0xc;
            cmd->m_data[0] = FindSlotIdP(this);
            *(c_Vector3 *)&cmd->m_data[1] = *(c_Vector3 *)data;
            AppendUndoFreeP(cmd);
        }
        break;

    case 0xb:
        if (e) {
            s_ED_cmdP *cmd = (s_ED_cmdP *)HeapAlloc(g_1077774c, 0, 0x30);
            cmd->m_size = 0x30;
            cmd->m_type = 0xb;
            cmd->m_data[0] = FindSlotIdP(this);
            cmd->m_data[1] = e->m_50;
            cmd->m_data[2] = e->m_54;
            *(c_Vector3 *)&cmd->m_data[3] = *(c_Vector3 *)data;
            AppendUndoFreeP(cmd);
        } else {
            s_ED_cmdP *cmd = (s_ED_cmdP *)HeapAlloc(g_1077774c, 0, 0x24);
            cmd->m_size = 0x24;
            cmd->m_type = 0xa;
            cmd->m_data[0] = FindSlotIdP(this);
            *(c_Vector3 *)&cmd->m_data[1] = *(c_Vector3 *)data;
            AppendUndoFreeP(cmd);
        }
        break;

    case 0xc:
        if (e) {
            s_ED_cmdP *cmd = (s_ED_cmdP *)HeapAlloc(g_1077774c, 0, 0x30);
            cmd->m_size = 0x30;
            cmd->m_type = 0xf;
            cmd->m_data[0] = FindSlotIdP(this);
            cmd->m_data[1] = e->m_50;
            cmd->m_data[2] = e->m_54;
            *(c_Vector3 *)&cmd->m_data[3] = *(c_Vector3 *)data;
            g_1054eee8.Append(cmd);
        } else {
            s_ED_cmdP *cmd = (s_ED_cmdP *)HeapAlloc(g_1077774c, 0, 0x24);
            cmd->m_size = 0x24;
            cmd->m_type = 0xe;
            cmd->m_data[0] = g_1022fc70.GetEntityID(this);
            *(c_Vector3 *)&cmd->m_data[1] = *(c_Vector3 *)data;
            g_1054eee8.Append(cmd);
        }
        break;

    case 0xf:
        if (e) {
            s_ED_cmdP *cmd = (s_ED_cmdP *)HeapAlloc(g_1077774c, 0, 0x30);
            cmd->m_size = 0x30;
            cmd->m_type = 0x11;
            cmd->m_data[0] = g_1022fc70.GetEntityID(this);
            cmd->m_data[1] = e->m_50;
            cmd->m_data[2] = e->m_54;
            *(c_Vector3 *)&cmd->m_data[3] = *(c_Vector3 *)data;
            g_1054eee8.Append(cmd);
        } else {
            s_ED_cmdP *cmd = (s_ED_cmdP *)HeapAlloc(g_1077774c, 0, 0x24);
            cmd->m_size = 0x24;
            cmd->m_type = 0x10;
            cmd->m_data[0] = g_1022fc70.GetEntityID(this);
            *(c_Vector3 *)&cmd->m_data[1] = *(c_Vector3 *)data;
            g_1054eee8.Append(cmd);
        }
        break;

    case 0x10:
        {
            s_ED_cmdP *cmd = (s_ED_cmdP *)HeapAlloc(g_1077774c, 0, 0x24);
            cmd->m_size = 0x24;
            cmd->m_type = 0x55;
            cmd->m_data[0] = FindSlotIdP(this);
            *(c_Vector3 *)&cmd->m_data[1] = *(c_Vector3 *)data;
            AppendUndoFreeP(cmd);
        }
        break;

    case 0x11:
        {
            s_ED_cmdP *cmd = (s_ED_cmdP *)HeapAlloc(g_1077774c, 0, 0x24);
            cmd->m_size = 0x24;
            cmd->m_type = 0x56;
            cmd->m_data[0] = FindSlotIdP(this);
            *(c_Vector3 *)&cmd->m_data[1] = *(c_Vector3 *)data;
            AppendUndoChainP(cmd);
        }
        break;
    }
}

static inline float AvoidGimbalP(float ang)
{
    if ((float)fabs(ang) < g_101fdad0
        || (float)fabs(ang - 1.57079637f) < g_101fdad0
        || (float)fabs(ang - 3.14159274f) < g_101fdad0
        || (float)fabs(ang - 2.3561945f) < g_101fdad0)
        ang += g_101fdad0 + g_101fdad0;
    return ang;
}

static inline c_Vector3 CrossP(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

static inline void NormalizeP(c_Vector3 &v)
{
    float len = (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
    if (len > 0.0f) {
        float inv = 1.0f / len;
        v.x *= inv;
        v.y *= inv;
        v.z *= inv;
    }
}

static inline c_Vector3 MulMatPtP(const c_Vector3 &v, const c_Matrix &mat)
{
    const float *m = mat.m;
    float invW = 1.0f / (v.x * m[3] + v.y * m[7] + v.z * m[11] + m[15]);
    c_Vector3 r;
    r.x = (v.x * m[0] + v.y * m[4] + v.z * m[8] + m[12]) * invW;
    r.y = (v.x * m[1] + v.y * m[5] + v.z * m[9] + m[13]) * invW;
    r.z = (v.x * m[2] + v.y * m[6] + v.z * m[10] + m[14]) * invW;
    return r;
}

static inline c_Vector3 DehomogMatP(const c_Matrix &mat)
{
    float invW = 1.0f / mat.m[15];
    c_Vector3 r;
    r.x = mat.m[12] * invW;
    r.y = mat.m[13] * invW;
    r.z = mat.m[14] * invW;
    return r;
}

static inline c_Matrix MulMat44P(const c_Matrix &a, const c_Matrix &b)
{
    c_Matrix r;
    memset(&r, 0, sizeof(r));
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            float s = 0.0f;
            for (int k = 0; k < 4; k++)
                s += a.m[i * 4 + k] * b.m[k * 4 + j];
            r.m[i * 4 + j] = s;
        }
    }
    return r;
}

static inline c_Matrix InlineGetWorldP(c_POS *wn)
{
    if (!(wn->m_flags & 2) && wn->IsHidden()) {
        for (unsigned int i = 0; i < wn->m_nDeps; i++)
            *wn->m_deps[i] |= 4;
        wn->m_flags &= ~4u;
        if (wn->m_parent) {
            if (wn->m_xform) {
                c_Matrix loc;
                ED_MatFromAngles(&loc,
                    wn->m_xform->m_rot.x, wn->m_xform->m_rot.y, wn->m_xform->m_rot.z,
                    wn->m_xform->m_scale.x, wn->m_xform->m_scale.y, wn->m_xform->m_scale.z,
                    wn->m_xform->m_pos.x, wn->m_xform->m_pos.y, wn->m_xform->m_pos.z);
                c_Matrix par = wn->m_parent->GetWorld();
                wn->m_world = GAM_MatMul(par, loc);
            } else {
                c_Matrix par = wn->m_parent->GetWorld();
                wn->m_world = GAM_MatMul(par, *wn->m_mat68);
            }
        } else if (wn->m_xform) {
            ED_MatFromAngles(&wn->m_world,
                wn->m_xform->m_rot.x, wn->m_xform->m_rot.y, wn->m_xform->m_rot.z,
                wn->m_xform->m_scale.x, wn->m_xform->m_scale.y, wn->m_xform->m_scale.z,
                wn->m_xform->m_pos.x, wn->m_xform->m_pos.y, wn->m_xform->m_pos.z);
        } else {
            wn->m_world = *wn->m_mat68;
        }
    }
    return wn->m_world;
}

static inline void DecomposeInlineP(const c_Matrix *mat, float *rx, float *ry, float *rz,
    float *kx, float *ky, float *kz)
{
    const float *m = mat->m;
    const float EPS = 1e-6f;
    const float PI = 3.14159265f;
    float cx, sx, cy, cz, sz;
    float sy;
    float a, d;

    if ((float)fabs(m[1]) < EPS && m[0] != 0.0f) {
        *rz = 0.0f;
        a = atan2(m[2], m[0]);
        *ry = a;
        if ((float)fabs(a) > EPS) {
            sy = (float)sin(a);
            cy = (float)cos(a);
            if ((float)fabs(cy) > EPS) *kx = m[0] / cy;
            else *kx = m[2] / sy;
            a = atan2(m[4], sy * m[5]);
            *rx = a;
            cx = (float)cos(a);
            d = sin(a);
            if ((float)fabs(cx) > EPS) {
                *ky = m[5] / cx;
                if ((float)fabs(m[8]) > EPS && (float)fabs(sy) > EPS) *kz = -(m[8] / (cx * sy));
                else *kz = m[10] / (cx * cy);
            } else {
                *kz = m[9] / d;
                if ((float)fabs(m[4]) > EPS && (float)fabs(sy) > EPS) *ky = m[4] / (d * sy);
                else *ky = -(m[6] / (d * cy));
            }
        } else {
            *kx = m[0];
            a = atan2(-m[6], m[5]);
            *rx = a;
            cx = (float)cos(a);
            d = sin(a);
            if ((float)fabs(cx) < EPS) {
                *ky = -(m[6] / d);
                *kz = m[9] / d;
            } else {
                *ky = m[5] / cx;
                *kz = m[10] / cx;
            }
        }
    } else if ((float)fabs(m[0]) < EPS) {
        a = atan2(-m[2], m[1]);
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
            if ((float)fabs(m[5]) > EPS && (float)fabs(sy) > EPS) *ky = -(m[5] / (sx * sy));
            else *ky = -(m[6] / (sx * cy));
        } else {
            *ky = m[4] / cx;
        }
        if ((float)fabs(sx) > EPS) *kz = m[8] / sx;
        else if ((float)fabs(sy) > EPS) *kz = m[9] / (cx * sy);
        else *kz = m[10] / (cx * cy);
    } else {
        a = atan2(-m[1], m[0]);
        *rz = a;
        cz = (float)cos(a);
        sz = (float)sin(a);
        d = -(sz * m[2] / m[1]);
        a = atan(d);
        *ry = a;
        cy = (float)cos(a);
        sy = (float)sin(a);
        d *= cz;
        a = atan2(d * m[10] + m[8], sz * m[10] / cy);
        *rx = a;
        cx = (float)cos(a);
        sx = (float)sin(a);

        if ((float)fabs(sy) > EPS) *kx = m[2] / sy;
        else {
            d = cz * cy;
            if ((float)fabs(d) > EPS) *kx = m[0] / d;
            else {
                d = -(sz * cy);
                if ((float)fabs(d) > EPS) *kx = m[1] / d;
                else *kx = 1.0f;
            }
        }
        if ((float)fabs(cz) > EPS) *ry = (float)atan2(m[2] / *kx, m[0] / (cz * *kx));
        else *ry = (float)atan2(m[2] / *kx, m[1] / (-(sz * *kx)));

        d = sx * cy;
        if ((float)fabs(d) > EPS) *ky = -(m[6] / d);
        else {
            d = cz * sx * sy + sz * cx;
            if ((float)fabs(d) > EPS) *ky = m[4] / d;
            else {
                d = cz * cx - sz * sx * sy;
                if ((float)fabs(d) > EPS) *ky = m[5] / d;
                else *ky = 1.0f;
            }
        }
        d = cx * cy;
        if ((float)fabs(d) > EPS) *kz = m[10] / d;
        else {
            d = sz * sx - cz * cx * sy;
            if ((float)fabs(d) > EPS) *kz = m[8] / d;
            else {
                d = sz * cx * sy + cz * sx;
                if ((float)fabs(d) > EPS) *kz = m[9] / d;
                else *kz = 1.0f;
            }
        }
    }

    if (*kx < 0.0f) {
        if (*ky < 0.0f) {
            *kx = -*kx; *ky = -*ky; *rx = -*rx; *ry = -*ry; *rz += PI;
        } else if (*kz < 0.0f) {
            *kx = -*kx; *kz = -*kz; *ry += PI; *rx = -*rx;
        }
    }
    if (*ky < 0.0f && *kz < 0.0f) {
        *ky = -*ky; *kz = -*kz; *rx += PI;
    }
}

static inline void UpdateLightDirP(s_NOD *rootNode, c_POS *wn)
{
    if (rootNode->m_7c != 7)
        return;
    c_Vector3 v1, v0;
    v1.x = 1.0f; v1.y = 0.0f; v1.z = 0.0f;
    v0.x = 0.0f; v0.y = 0.0f; v0.z = 0.0f;
    c_Matrix w1 = wn->GetWorld();
    v1 = GUI_Project(v1, &w1);
    c_Matrix w0 = wn->GetWorld();
    v0 = GUI_Project(v0, &w0);
    v1 = v1.Sub(v0.x, v0.y, v0.z);
    v1.Normalize();
    LIG_LIGHT_SetDirection((s_lig_light *)rootNode->m_80, &v1);
}

// STUB: GAME 0x1003ba50 complete Prop (all editor + game commands)
void s_ED_slot::Prop(int a, s_NOD *e, void *data)
{
    if (a != 0x63 && !g_106abb84 && m_8) {
        if (m_8->m_58 & 0x10)
            return;
        if (e) {
            if (ED_NodeIsHidden(e))
                return;
            if (e->m_58 & 0x10)
                return;
        }
        if (!GAM_TreeAny(m_8))
            return;
    }
    if (m_8->m_7c == 0x11 && a != 0x63)
        return;

    if (!g_1054dac4)
        RecordUndo(a, e, data);

    if ((unsigned int)a < 0x32) {
        c_POS *wn = e ? e->m_4 : m_8->m_4;
        switch (a) {
        case 3:
            wn->m_xform->m_rot.x = AvoidGimbalP(wn->m_xform->m_rot.x + *(float *)data);
            wn->m_flags |= 4;
            break;

        case 4:
            wn->m_xform->m_rot.y = AvoidGimbalP(wn->m_xform->m_rot.y + *(float *)data);
            wn->m_flags |= 4;
            break;

        case 5:
            wn->m_xform->m_rot.z = AvoidGimbalP(wn->m_xform->m_rot.z + *(float *)data);
            wn->m_flags |= 4;
            break;

        case 6:
            {
                c_Vector3 *d = (c_Vector3 *)data;
                float nz = wn->m_xform->m_rot.z + d->z;
                float ny = wn->m_xform->m_rot.y + d->y;
                wn->m_xform->m_rot.x += d->x;
                wn->m_xform->m_rot.y = ny;
                wn->m_xform->m_rot.z = nz;
                wn->m_flags |= 4;
            }
            break;

        case 7:
            {
                c_Vector3 *d = (c_Vector3 *)data;
                float rx = AvoidGimbalP(d->x);
                float ry = AvoidGimbalP(d->y);
                float rz = AvoidGimbalP(d->z);
                wn->m_xform->m_rot.x = rx;
                wn->m_xform->m_rot.y = ry;
                wn->m_xform->m_rot.z = rz;
                wn->m_flags |= 4;
            }
            break;

        case 8:
            {
                c_Vector3C p0(0.0f, 0.0f, 0.0f);
                c_Vector3C pY(0.0f, 1.0f, 0.0f);
                c_Vector3C pZ(0.0f, 0.0f, 1.0f);
                c_Vector3 *args = (c_Vector3 *)data;
                c_Vector3 pivot = args[0];
                c_Vector3 axis = args[1];

                c_Vector3 savedScale;
                if (wn->m_parent) {
                    savedScale = wn->m_parent->m_xform->m_scale;
                    wn->m_parent->m_xform->m_scale.x = 1.0f; wn->m_parent->m_flags |= 0xc;
                    wn->m_parent->m_xform->m_scale.y = 1.0f; wn->m_parent->m_flags |= 0xc;
                    wn->m_parent->m_xform->m_scale.z = 1.0f; wn->m_parent->m_flags |= 0xc;
                }

                c_Matrix mw = wn->GetWorld();
                (c_Vector3 &)p0 = GUI_Project(p0, &mw);
                (c_Vector3 &)pY = GUI_Project(pY, &mw);
                (c_Vector3 &)pZ = GUI_Project(pZ, &mw);

                c_Matrix T;
                T.Identity();
                T.Translate(-pivot.x, -pivot.y, -pivot.z);
                if (axis.Dot(axis.x, axis.y, axis.z) > 0.0f) {
                    float len = axis.Length();
                    axis = axis.Div(len);
                    c_Matrix rm;
                    SetRotationMatrix(&axis, len, &rm);
                    T = T * rm;
                }
                c_Matrix tr;
                tr.Identity();
                tr.Translate(pivot.x, pivot.y, pivot.z);
                c_Matrix M = T * tr;

                if (wn->m_parent) {
                    c_Vector3C pp0(0.0f, 0.0f, 0.0f);
                    c_Vector3C ppY(0.0f, 1.0f, 0.0f);
                    c_Vector3C ppZ(0.0f, 0.0f, 1.0f);
                    c_Matrix pm = wn->m_parent->GetWorld();
                    (c_Vector3 &)pp0 = GUI_Project(pp0, &pm);
                    (c_Vector3 &)ppY = GUI_Project(ppY, &pm);
                    (c_Vector3 &)ppZ = GUI_Project(ppZ, &pm);
                    (c_Vector3 &)ppY = ppY.Sub(pp0.x, pp0.y, pp0.z);
                    (c_Vector3 &)ppZ = ppZ.Sub(pp0.x, pp0.y, pp0.z);
                    c_Vector3 tmp = ppY.Cross(ppZ.x, ppZ.y, ppZ.z);
                    (c_Vector3 &)ppZ = tmp.Cross(ppY.x, ppY.y, ppY.z);
                    ppY.Normalize();
                    ppZ.Normalize();
                    c_Vector3 ppX = ppY.Cross(ppZ.x, ppZ.y, ppZ.z);
                    c_Matrix pt;
                    pt.Identity();
                    pt.Translate(-pp0.x, -pp0.y, -pp0.z);
                    c_Matrix pb;
                    SetToBaseMatrix(&ppX, &ppY, &ppZ, &pb);
                    pb = pt * pb;
                    M = M * pb;
                }

                (c_Vector3 &)p0 = GUI_Project(p0, &M);
                (c_Vector3 &)pY = GUI_Project(pY, &M);
                (c_Vector3 &)pZ = GUI_Project(pZ, &M);
                (c_Vector3 &)pY = pY.Sub(p0.x, p0.y, p0.z);
                (c_Vector3 &)pZ = pZ.Sub(p0.x, p0.y, p0.z);
                c_Vector3 tmp = pY.Cross(pZ.x, pZ.y, pZ.z);
                (c_Vector3 &)pZ = tmp.Cross(pY.x, pY.y, pY.z);
                pY.Normalize();
                pZ.Normalize();
                c_Vector3 pX = pY.Cross(pZ.x, pZ.y, pZ.z);
                SetFromBaseMatrix(&pX, &pY, &pZ, &M);
                c_Matrix pt2;
                pt2.Identity();
                pt2.Translate(p0.x, p0.y, p0.z);
                M = M * pt2;

                float rx, ry, rz, kx, ky, kz, tx, ty, tz;
                GAM_MatDecompose(&M, &rx, &ry, &rz, &kx, &ky, &kz, &tx, &ty, &tz);
                wn->SetPos(tx, ty, tz);
                wn->SetRot(AvoidGimbalP(rx), AvoidGimbalP(ry), AvoidGimbalP(rz));

                if (wn->m_parent) {
                    wn->m_parent->m_xform->m_scale.x = savedScale.x; wn->m_parent->m_flags |= 0xc;
                    wn->m_parent->m_xform->m_scale.y = savedScale.y; wn->m_parent->m_flags |= 0xc;
                    wn->m_parent->m_xform->m_scale.z = savedScale.z; wn->m_parent->m_flags |= 0xc;
                }
                UpdateLightDirP(m_8, wn);
            }
            break;

        case 9:
            {
                c_Vector3C p0(0.0f, 0.0f, 0.0f);
                c_Vector3C pY(0.0f, 1.0f, 0.0f);
                c_Vector3C pZ(0.0f, 0.0f, 1.0f);
                c_Vector3 *args = (c_Vector3 *)data;
                c_Vector3 pivot = args[0];

                c_Vector3 savedScale;
                if (wn->m_parent) {
                    savedScale = wn->m_parent->m_xform->m_scale;
                    wn->m_parent->m_xform->m_scale.x = 1.0f; wn->m_parent->m_flags |= 0xc;
                    wn->m_parent->m_xform->m_scale.y = 1.0f; wn->m_parent->m_flags |= 0xc;
                    wn->m_parent->m_xform->m_scale.z = 1.0f; wn->m_parent->m_flags |= 0xc;
                }

                c_Matrix mw = wn->GetWorld();
                (c_Vector3 &)p0 = GUI_Project(p0, &mw);
                (c_Vector3 &)pY = GUI_Project(pY, &mw);
                (c_Vector3 &)pZ = GUI_Project(pZ, &mw);

                c_Matrix T;
                T.Identity();
                T.Translate(-pivot.x, -pivot.y, -pivot.z);
                if (args[1].x != 0.0f) {
                    c_Vector3 dz = pZ.Sub(p0.x, p0.y, p0.z);
                    c_Vector3 dy = pY.Sub(p0.x, p0.y, p0.z);
                    c_Vector3 ax = dy.Cross(dz.x, dz.y, dz.z);
                    ax.Normalize();
                    c_Matrix rm;
                    SetRotationMatrix(&ax, args[1].x, &rm);
                    T = T * rm;
                }
                if (args[1].y != 0.0f) {
                    c_Vector3 ax = pY.Sub(p0.x, p0.y, p0.z);
                    ax.Normalize();
                    c_Matrix rm;
                    SetRotationMatrix(&ax, args[1].y, &rm);
                    T = T * rm;
                }
                if (args[1].z != 0.0f) {
                    c_Vector3 ax = pZ.Sub(p0.x, p0.y, p0.z);
                    ax.Normalize();
                    c_Matrix rm;
                    SetRotationMatrix(&ax, args[1].z, &rm);
                    T = T * rm;
                }
                c_Matrix tr;
                tr.Identity();
                tr.Translate(pivot.x, pivot.y, pivot.z);
                c_Matrix M = T * tr;

                if (wn->m_parent) {
                    c_Vector3C pp0(0.0f, 0.0f, 0.0f);
                    c_Vector3C ppY(0.0f, 1.0f, 0.0f);
                    c_Vector3C ppZ(0.0f, 0.0f, 1.0f);
                    c_Matrix pm = wn->m_parent->GetWorld();
                    (c_Vector3 &)pp0 = GUI_Project(pp0, &pm);
                    (c_Vector3 &)ppY = GUI_Project(ppY, &pm);
                    (c_Vector3 &)ppZ = GUI_Project(ppZ, &pm);
                    (c_Vector3 &)ppY = ppY.Sub(pp0.x, pp0.y, pp0.z);
                    (c_Vector3 &)ppZ = ppZ.Sub(pp0.x, pp0.y, pp0.z);
                    c_Vector3 tmp = ppY.Cross(ppZ.x, ppZ.y, ppZ.z);
                    (c_Vector3 &)ppZ = tmp.Cross(ppY.x, ppY.y, ppY.z);
                    ppY.Normalize();
                    ppZ.Normalize();
                    c_Vector3 ppX = ppY.Cross(ppZ.x, ppZ.y, ppZ.z);
                    c_Matrix pt;
                    pt.Identity();
                    pt.Translate(-pp0.x, -pp0.y, -pp0.z);
                    c_Matrix pb;
                    SetToBaseMatrix(&ppX, &ppY, &ppZ, &pb);
                    pb = pt * pb;
                    M = M * pb;
                }

                (c_Vector3 &)p0 = GUI_Project(p0, &M);
                (c_Vector3 &)pY = GUI_Project(pY, &M);
                (c_Vector3 &)pZ = GUI_Project(pZ, &M);
                (c_Vector3 &)pY = pY.Sub(p0.x, p0.y, p0.z);
                (c_Vector3 &)pZ = pZ.Sub(p0.x, p0.y, p0.z);
                c_Vector3 tmp = pY.Cross(pZ.x, pZ.y, pZ.z);
                (c_Vector3 &)pZ = tmp.Cross(pY.x, pY.y, pY.z);
                pY.Normalize();
                pZ.Normalize();
                c_Vector3 pX = pY.Cross(pZ.x, pZ.y, pZ.z);
                SetFromBaseMatrix(&pX, &pY, &pZ, &M);
                c_Matrix pt2;
                pt2.Identity();
                pt2.Translate(p0.x, p0.y, p0.z);
                M = M * pt2;

                float rx, ry, rz, kx, ky, kz, tx, ty, tz;
                GAM_MatDecompose(&M, &rx, &ry, &rz, &kx, &ky, &kz, &tx, &ty, &tz);
                wn->SetPos(tx, ty, tz);
                wn->SetRot(AvoidGimbalP(rx), AvoidGimbalP(ry), AvoidGimbalP(rz));

                if (wn->m_parent) {
                    wn->m_parent->m_xform->m_scale.x = savedScale.x; wn->m_parent->m_flags |= 0xc;
                    wn->m_parent->m_xform->m_scale.y = savedScale.y; wn->m_parent->m_flags |= 0xc;
                    wn->m_parent->m_xform->m_scale.z = savedScale.z; wn->m_parent->m_flags |= 0xc;
                }
                UpdateLightDirP(m_8, wn);
            }
            break;

        case 0xa:
            {
                c_Vector3 delta;
                if (wn->m_parent) {
                    c_Vector3 axY, axZ;
                    axY.x = 0.0f; axY.y = 1.0f; axY.z = 0.0f;
                    axZ.x = 0.0f; axZ.y = 0.0f; axZ.z = 1.0f;
                    c_Matrix pm = wn->m_parent->GetWorld();
                    c_Vector3 orig = DehomogMatP(pm);
                    c_Vector3 pY = MulMatPtP(axY, pm);
                    c_Vector3 pZ = MulMatPtP(axZ, pm);
                    c_Vector3 dY, dZ;
                    dY.x = pY.x - orig.x; dY.y = pY.y - orig.y; dY.z = pY.z - orig.z;
                    dZ.x = pZ.x - orig.x; dZ.y = pZ.y - orig.y; dZ.z = pZ.z - orig.z;
                    c_Vector3 tmp = CrossP(dY, dZ);
                    dZ = CrossP(tmp, dY);
                    NormalizeP(dY);
                    NormalizeP(dZ);
                    c_Vector3 dX = CrossP(dY, dZ);
                    c_Matrix toBase;
                    SetToBaseMatrix(&dX, &dY, &dZ, &toBase);
                    delta = MulMatPtP(*(c_Vector3 *)data, toBase);
                } else {
                    delta = *(c_Vector3 *)data;
                }
                wn->m_xform->m_pos.x += delta.x;
                wn->m_xform->m_pos.y += delta.y;
                wn->m_xform->m_pos.z += delta.z;
                wn->m_flags |= 4;
            }
            break;

        case 0xb:
            {
                c_Vector3 *v = (c_Vector3 *)data;
                wn->m_xform->m_pos.x = v->x;
                wn->m_xform->m_pos.y = v->y;
                wn->m_xform->m_pos.z = v->z;
                wn->m_flags |= 4;
            }
            break;

        case 0xc:
            {
                c_Vector3 *v = (c_Vector3 *)data;
                wn->SetScale(v->x, v->y, v->z);
            }
            break;

        case 0xf:
            {
                c_Vector3 *v = (c_Vector3 *)data;
                wn->SetScale(wn->m_xform->m_scale.x * v->x,
                             wn->m_xform->m_scale.y * v->y,
                             wn->m_xform->m_scale.z * v->z);
            }
            break;

        case 0x10:
            {
                c_Vector3 pY, pZ;
                pY.x = 0.0f; pY.y = 1.0f; pY.z = 0.0f;
                pZ.x = 0.0f; pZ.y = 0.0f; pZ.z = 1.0f;
                c_Vector3 savedScale;
                if (wn->m_parent) {
                    savedScale = wn->m_parent->m_xform->m_scale;
                    wn->m_parent->m_xform->m_scale.x = 1.0f; wn->m_parent->m_flags |= 0xc;
                    wn->m_parent->m_xform->m_scale.y = 1.0f; wn->m_parent->m_flags |= 0xc;
                    wn->m_parent->m_xform->m_scale.z = 1.0f; wn->m_parent->m_flags |= 0xc;
                }

                c_Matrix mw = wn->GetWorld();
                c_Vector3 orig = DehomogMatP(mw);
                pY = MulMatPtP(pY, mw);
                pZ = MulMatPtP(pZ, mw);

                c_Matrix T, tr;
                memset(&T, 0, sizeof(T));
                T.m[0] = T.m[5] = T.m[10] = T.m[15] = 1.0f;
                tr.Identity();
                tr.SetTranslate(-orig.x, -orig.y, -orig.z);
                T *= tr;

                c_Vector3 *ang = (c_Vector3 *)data;
                if (ang->x != 0.0f) {
                    c_Vector3 ax; ax.x = 1.0f; ax.y = 0.0f; ax.z = 0.0f;
                    c_Matrix rm;
                    SetRotationMatrix(&ax, ang->x, &rm);
                    T = MulMat44P(T, rm);
                }
                if (ang->y != 0.0f) {
                    c_Vector3 ax; ax.x = 0.0f; ax.y = 1.0f; ax.z = 0.0f;
                    c_Matrix rm;
                    SetRotationMatrix(&ax, ang->y, &rm);
                    T = MulMat44P(T, rm);
                }
                if (ang->z != 0.0f) {
                    c_Vector3 ax; ax.x = 0.0f; ax.y = 0.0f; ax.z = 1.0f;
                    c_Matrix rm;
                    SetRotationMatrix(&ax, ang->z, &rm);
                    T = MulMat44P(T, rm);
                }
                c_Matrix tr2;
                memset(&tr2, 0, sizeof(tr2));
                tr2.m[0] = tr2.m[5] = tr2.m[10] = tr2.m[15] = 1.0f;
                tr.Identity();
                tr.SetTranslate(orig.x, orig.y, orig.z);
                tr2 *= tr;
                c_Matrix M = MulMat44P(T, tr2);

                c_Vector3 n0 = MulMatPtP(orig, M);
                c_Vector3 nY = MulMatPtP(pY, M);
                c_Vector3 nZ = MulMatPtP(pZ, M);
                c_Vector3 uY, uZ;
                uY.x = nY.x - n0.x; uY.y = nY.y - n0.y; uY.z = nY.z - n0.z;
                uZ.x = nZ.x - n0.x; uZ.y = nZ.y - n0.y; uZ.z = nZ.z - n0.z;
                c_Vector3 tmp = CrossP(uY, uZ);
                uZ = CrossP(tmp, uY);
                NormalizeP(uY);
                NormalizeP(uZ);
                c_Vector3 uX = CrossP(uY, uZ);

                if (wn->m_parent) {
                    c_Vector3 paY, paZ;
                    paY.x = 0.0f; paY.y = 1.0f; paY.z = 0.0f;
                    paZ.x = 0.0f; paZ.y = 0.0f; paZ.z = 1.0f;
                    c_Matrix pm = wn->m_parent->GetWorld();
                    c_Vector3 po = DehomogMatP(pm);
                    c_Vector3 ppY = MulMatPtP(paY, pm);
                    c_Vector3 ppZ = MulMatPtP(paZ, pm);
                    c_Vector3 pdY, pdZ;
                    pdY.x = ppY.x - po.x; pdY.y = ppY.y - po.y; pdY.z = ppY.z - po.z;
                    pdZ.x = ppZ.x - po.x; pdZ.y = ppZ.y - po.y; pdZ.z = ppZ.z - po.z;
                    c_Vector3 ptmp = CrossP(pdY, pdZ);
                    pdZ = CrossP(ptmp, pdY);
                    NormalizeP(pdY);
                    NormalizeP(pdZ);
                    c_Vector3 pdX = CrossP(pdY, pdZ);
                    c_Matrix toBase;
                    SetToBaseMatrix(&pdX, &pdY, &pdZ, &toBase);
                    uY = MulMatPtP(uY, toBase);
                    uZ = MulMatPtP(uZ, toBase);
                    NormalizeP(uY);
                    NormalizeP(uZ);
                    uX = CrossP(uY, uZ);
                }

                c_Matrix outM;
                SetFromBaseMatrix(&uX, &uY, &uZ, &outM);
                float rx, ry, rz, kx, ky, kz;
                DecomposeInlineP(&outM, &rx, &ry, &rz, &kx, &ky, &kz);
                wn->m_xform->m_rot.x = AvoidGimbalP(rx);
                wn->m_xform->m_rot.y = AvoidGimbalP(ry);
                wn->m_xform->m_rot.z = AvoidGimbalP(rz);
                wn->m_flags |= 4;

                if (wn->m_parent) {
                    wn->m_parent->m_xform->m_scale.x = savedScale.x; wn->m_parent->m_flags |= 0xc;
                    wn->m_parent->m_xform->m_scale.y = savedScale.y; wn->m_parent->m_flags |= 0xc;
                    wn->m_parent->m_xform->m_scale.z = savedScale.z; wn->m_parent->m_flags |= 0xc;
                }

                if (m_8->m_7c == 7) {
                    c_Vector3 v1, v0;
                    v1.x = 1.0f; v1.y = 0.0f; v1.z = 0.0f;
                    v0.x = 0.0f; v0.y = 0.0f; v0.z = 0.0f;
                    c_Matrix w1 = InlineGetWorldP(wn);
                    v1 = MulMatPtP(v1, w1);
                    c_Matrix w0 = InlineGetWorldP(wn);
                    v0 = MulMatPtP(v0, w0);
                    v1.x -= v0.x; v1.y -= v0.y; v1.z -= v0.z;
                    NormalizeP(v1);
                    LIG_LIGHT_SetDirection((s_lig_light *)m_8->m_80, &v1);
                }
            }
            break;

        case 0x11:
            {
                c_Vector3 pY, pZ;
                pY.x = 0.0f; pY.y = 1.0f; pY.z = 0.0f;
                pZ.x = 0.0f; pZ.y = 0.0f; pZ.z = 1.0f;
                c_Vector3 savedScale;
                if (wn->m_parent) {
                    savedScale = wn->m_parent->m_xform->m_scale;
                    wn->m_parent->m_xform->m_scale.x = 1.0f; wn->m_parent->m_flags |= 0xc;
                    wn->m_parent->m_xform->m_scale.y = 1.0f; wn->m_parent->m_flags |= 0xc;
                    wn->m_parent->m_xform->m_scale.z = 1.0f; wn->m_parent->m_flags |= 0xc;
                }

                c_Matrix mw = wn->GetWorld();
                c_Vector3 orig = DehomogMatP(mw);
                pY = MulMatPtP(pY, mw);
                pZ = MulMatPtP(pZ, mw);

                c_Matrix T, tr;
                memset(&T, 0, sizeof(T));
                T.m[0] = T.m[5] = T.m[10] = T.m[15] = 1.0f;
                tr.Init(1);
                tr.SetTranslate(-orig.x, -orig.y, -orig.z);
                T *= tr;

                c_Vector3 *ang = (c_Vector3 *)data;
                if (ang->x != 0.0f) {
                    c_Vector3 dY, dZ;
                    dY.x = pY.x - orig.x; dY.y = pY.y - orig.y; dY.z = pY.z - orig.z;
                    dZ.x = pZ.x - orig.x; dZ.y = pZ.y - orig.y; dZ.z = pZ.z - orig.z;
                    c_Vector3 ax = CrossP(dY, dZ);
                    NormalizeP(ax);
                    c_Matrix rm;
                    SetRotationMatrix(&ax, ang->x, &rm);
                    T = MulMat44P(T, rm);
                }
                if (ang->y != 0.0f) {
                    c_Vector3 ax;
                    ax.x = pY.x - orig.x; ax.y = pY.y - orig.y; ax.z = pY.z - orig.z;
                    NormalizeP(ax);
                    c_Matrix rm;
                    SetRotationMatrix(&ax, ang->y, &rm);
                    T = MulMat44P(T, rm);
                }
                if (ang->z != 0.0f) {
                    c_Vector3 ax;
                    ax.x = pZ.x - orig.x; ax.y = pZ.y - orig.y; ax.z = pZ.z - orig.z;
                    NormalizeP(ax);
                    c_Matrix rm;
                    SetRotationMatrix(&ax, ang->z, &rm);
                    T = MulMat44P(T, rm);
                }
                c_Matrix tr2;
                memset(&tr2, 0, sizeof(tr2));
                tr2.m[0] = tr2.m[5] = tr2.m[10] = tr2.m[15] = 1.0f;
                tr.Init(1);
                tr.SetTranslate(orig.x, orig.y, orig.z);
                tr2 *= tr;
                c_Matrix M = MulMat44P(T, tr2);

                c_Vector3 n0 = MulMatPtP(orig, M);
                c_Vector3 nY = MulMatPtP(pY, M);
                c_Vector3 nZ = MulMatPtP(pZ, M);
                c_Vector3 uY, uZ;
                uY.x = nY.x - n0.x; uY.y = nY.y - n0.y; uY.z = nY.z - n0.z;
                uZ.x = nZ.x - n0.x; uZ.y = nZ.y - n0.y; uZ.z = nZ.z - n0.z;
                c_Vector3 tmp = CrossP(uY, uZ);
                uZ = CrossP(tmp, uY);
                NormalizeP(uY);
                NormalizeP(uZ);
                c_Vector3 uX = CrossP(uY, uZ);

                if (wn->m_parent) {
                    c_Vector3 paY, paZ;
                    paY.x = 0.0f; paY.y = 1.0f; paY.z = 0.0f;
                    paZ.x = 0.0f; paZ.y = 0.0f; paZ.z = 1.0f;
                    c_Matrix pm = wn->m_parent->GetWorld();
                    c_Vector3 po = DehomogMatP(pm);
                    c_Vector3 ppY = MulMatPtP(paY, pm);
                    c_Vector3 ppZ = MulMatPtP(paZ, pm);
                    c_Vector3 pdY, pdZ;
                    pdY.x = ppY.x - po.x; pdY.y = ppY.y - po.y; pdY.z = ppY.z - po.z;
                    pdZ.x = ppZ.x - po.x; pdZ.y = ppZ.y - po.y; pdZ.z = ppZ.z - po.z;
                    c_Vector3 ptmp = CrossP(pdY, pdZ);
                    pdZ = CrossP(ptmp, pdY);
                    NormalizeP(pdY);
                    NormalizeP(pdZ);
                    c_Vector3 pdX = CrossP(pdY, pdZ);
                    c_Matrix toBase;
                    SetToBaseMatrix(&pdX, &pdY, &pdZ, &toBase);
                    uY = MulMatPtP(uY, toBase);
                    uZ = MulMatPtP(uZ, toBase);
                    NormalizeP(uY);
                    NormalizeP(uZ);
                    uX = CrossP(uY, uZ);
                }

                c_Matrix outM;
                SetFromBaseMatrix(&uX, &uY, &uZ, &outM);
                float rx, ry, rz, kx, ky, kz, tx, ty, tz;
                GAM_MatDecompose(&outM, &rx, &ry, &rz, &kx, &ky, &kz, &tx, &ty, &tz);
                wn->m_xform->m_rot.x = AvoidGimbalP(rx);
                wn->m_xform->m_rot.y = AvoidGimbalP(ry);
                wn->m_xform->m_rot.z = AvoidGimbalP(rz);
                wn->m_flags |= 4;

                if (wn->m_parent) {
                    wn->m_parent->m_xform->m_scale.x = savedScale.x; wn->m_parent->m_flags |= 0xc;
                    wn->m_parent->m_xform->m_scale.y = savedScale.y; wn->m_parent->m_flags |= 0xc;
                    wn->m_parent->m_xform->m_scale.z = savedScale.z; wn->m_parent->m_flags |= 0xc;
                }

                if (m_8->m_7c == 7) {
                    c_Vector3 v1, v0;
                    v1.x = 1.0f; v1.y = 0.0f; v1.z = 0.0f;
                    v0.x = 0.0f; v0.y = 0.0f; v0.z = 0.0f;
                    c_Matrix w1 = wn->GetWorld();
                    v1 = MulMatPtP(v1, w1);
                    c_Matrix w0 = wn->GetWorld();
                    v0 = MulMatPtP(v0, w0);
                    v1 = v1.Sub(v0.x, v0.y, v0.z);
                    v1.Normalize();
                    LIG_LIGHT_SetDirection((s_lig_light *)m_8->m_80, &v1);
                }
            }
            break;

        default:
            COM_message("c_ED_entity::Command: unknown type");
            break;
        }
        Init();
        return;
    }

    switch (a) {
    case 0x32:
        BES_RenderNOD_HIE(e ? e : m_8, g_1022fc90);
        return;

    case 0x33:
        if (e) {
            if (!e->m_48)
                return;
            int flag = 0;
            if (e->m_7c == 1 && e->m_80 && ((*(unsigned int *)((char *)e->m_80 + 4) & 0xf000000) == 0x3000000))
                flag = 1;
            REN_Bbox_Render(e->m_48->m_box, e->m_4, 0xffafaf00, flag);
            return;
        }
        REN_Bbox_Render(m_4, m_8->m_4, 0xffff0000, 0);
        switch (m_8->m_7c) {
        case 8:
            if (g_101fc3fc == 1)
                COM_EVENT_RenderRads((c_COM_event *)m_8->m_80);
            break;
        case 9:
            COM_WP_RenderWays((short)(int)m_8->m_80);
            break;
        case 0xa:
            COM_SndSw_RenderRads((c_COM_sndsw *)m_8->m_80);
            break;
        case 0x102:
            {
                char *area = (char *)m_8->m_80;
                if (*(float *)(area + 4) <= 0.0f)
                    return;
                if (GetFocus() == GetDlgItem(g_106a1e84, 0x4ac)) *(int *)(area + 0x2c) = 1;
                if (GetFocus() == GetDlgItem(g_106a1e84, 0x4c3)) *(int *)(area + 0x2c) = 2;
                if (GetFocus() == GetDlgItem(g_106a1e84, 0x4c5)) *(int *)(area + 0x2c) = 4;
                if (GetFocus() == GetDlgItem(g_106a1e84, 0x4b1)) *(int *)(area + 0x2c) = 8;
                if (GetFocus() == GetDlgItem(g_106a1e84, 0x4d0)) *(int *)(area + 0x2c) = 0x10;

                s_sphere sp;
                sp.m_pos = m_8->m_4->GetPos();
                sp.m_rad = *(float *)(area + 4);
                float *cp = g_1077748c->GetCamPos();
                c_Vector3 diff;
                diff.x = cp[0]; diff.y = cp[1]; diff.z = cp[2];
                diff = diff.Sub(sp.m_pos.x, sp.m_pos.y, sp.m_pos.z);
                if (m_8->m_5c >= 0.001f && diff.Dot(diff.x, diff.y, diff.z) > m_8->m_5c)
                    return;

                unsigned int mode = (~(*(unsigned int *)(area + 0x28))) & (*(unsigned int *)(area + 0x2c));
                switch (mode) {
                case 1:
                    sp.m_rad = *(float *)(area + 4);
                    COM_RenderSphere(&sp, 10, 0, 0x88aa88, 0);
                    break;
                case 2:
                    sp.m_rad = *(float *)(area + 0x14);
                    COM_RenderSphere(&sp, 10, 0, 0x888888, 0);
                    break;
                case 4:
                    sp.m_rad = *(float *)(area + 0x18);
                    COM_RenderSphere(&sp, 10, 0, 0x888800, 0);
                    break;
                case 8:
                    sp.m_rad = *(float *)(area + 0x1c);
                    COM_RenderSphere(&sp, 10, 0, 0x880088, 0);
                    break;
                case 0x10:
                    {
                        g_1077748c->SetState130(0);
                        g_1077748c->SetState11c(1);
                        float r = *(float *)(area + 4);
                        float h = *(float *)(area + 0x10);
                        float x0 = sp.m_pos.x - r;
                        float x1 = sp.m_pos.x + r;
                        float y0 = sp.m_pos.y - r;
                        float y1 = sp.m_pos.y + r;
                        float z1 = sp.m_pos.z + h;
                        s_ED_vtxP v[6];
                        v[0].x = x0; v[0].y = y0; v[0].z = z1; v[0].color = 0x88ff0000;
                        v[1].x = x1; v[1].y = y0; v[1].z = z1; v[1].color = 0x88ff0000;
                        v[2].x = x1; v[2].y = y1; v[2].z = z1; v[2].color = 0x88ff0000;
                        v[3].x = x0; v[3].y = y0; v[3].z = z1; v[3].color = 0x88ff0000;
                        v[4].x = x1; v[4].y = y1; v[4].z = z1; v[4].color = 0x88ff0000;
                        v[5].x = x0; v[5].y = y1; v[5].z = z1; v[5].color = 0x88ff0000;
                        g_1077748c->DrawPrim(v, 2, 0x42, 4, 0, 0, 0, 1);
                    }
                    break;
                }
            }
            break;
        }
        return;

    case 0x34:
        {
            s_NOD *par = (s_NOD *)data;
            if (m_8 == par || m_8->m_4 == par->m_4 || BES_NOD_Is_Child(m_8, par))
                return;
            c_Matrix m;
            if (par->m_4) {
                c_Matrix c = m_8->m_4->GetWorld();
                m = GAM_MatMul(ED_MatInv(par->m_4->GetWorld()), c);
            } else {
                m = m_8->m_4->GetWorld();
            }
            BES_NOD_SetParent(m_8, par);
            m_8->m_4->SetParent(par->m_4);
            BES_POS_FillMoveFromMatrix(m_8->m_4, &m);
        }
        return;

    case 0x35:
        if (e) {
            if (!e->m_48)
                return;
            int flag = 0;
            if (e->m_7c == 1 && ((*(unsigned int *)((char *)e->m_80 + 4) & 0xf000000) == 0x3000000))
                flag = 1;
            REN_Bbox_Render(e->m_48->m_box, e->m_4, *(unsigned long *)data, flag);
        } else {
            REN_Bbox_Render(m_4, m_8->m_4, *(unsigned long *)data, 0);
        }
        return;

    case 0x63:
        if (!data && this)
            ScalarDtor(1);
        return;

    case 0x65:
        Query((s_GAM_rayQ *)data);
        return;

    case 0x66:
        Visit((s_GAM_selList *)data);
        return;

    default:
        COM_message("c_ED_entity::Command: unknown type");
        return;
    }
}
