// Group 27 (TODO_4): 2 large editor functions (7683 B - 7686 B).
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};

struct s_ED_tri27 {
    char _00[0x34];
    unsigned int m_34;
    char _38[0x14];                                 // stride 0x4c
};

struct s_ED_mesh27 {
    int m_nTris;
    s_ED_tri27 *m_tris;
};

struct s_ED_col27 {
    unsigned int m_00;
    int m_04;
    int m_08;
    int m_0c;
    unsigned int *m_10;
};

class c_ED_besProp27 {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10();
    virtual void GetProp(int id, void *out);        // +0x2c
};

struct s_ED_nod27 {
    s_ED_nod27 *m_parent;                           // +0x00
    void *m_wnode;                                  // +0x04
    char m_name[0x40];                              // +0x08
    s_ED_mesh27 *m_mesh;                            // +0x48
    int _4c[3];
    unsigned int m_flags;                           // +0x58
    float m_5c;                                     // +0x5c
    int _60[2];
    int m_nChildren;                                // +0x68
    s_ED_nod27 **m_children;                        // +0x6c
    int _70[3];
    int m_type;                                     // +0x7c
    void *m_80;                                     // +0x80
};

struct s_ED_slot27 {
    int m_00;
    int m_04;
    s_ED_nod27 *m_node;                             // +0x08

    void Prop(int a, s_ED_nod27 *e, void *data);    // 0x1003ba50
    int Load(unsigned int id, int a, char *name, int b); // 0x10043bf0
};

struct s_ED_sel27 {
    int m_id;
    s_ED_nod27 *m_node;
};

class c_ED_ent_list27 {
public:
    char _00[0x20];
    s_ED_nod27 *m_root;                             // +0x20 (0x1022fc90)
    s_ED_slot27 **m_slots;                          // +0x24 (0x1022fc94)
    unsigned int m_nSlots;                          // +0x28 (0x1022fc98)
    s_ED_sel27 *m_sel;                              // +0x2c (0x1022fc9c)
    unsigned int m_nSel;                            // +0x30 (0x1022fca0)

    void UniqueName(unsigned int id, int a);        // 0x10044710
    void Detach(s_ED_nod27 *n);                     // 0x10047890
    unsigned int AddSlot(unsigned int idx);         // 0x1004a860
    float CommonAxis(int axis);                     // 0x1004b370
    int ComSel_GetObj_0b();                         // 0x1004b3f0
    float ComSel_GetObjF_10();                      // 0x1004b450
    float ComSel_GetObjF_1e();                      // 0x1004b4c0
    int ComSel_GetObj_14();                         // 0x1004b5f0
    float GetF08();                                 // 0x1004b840
    float GetF0c();                                 // 0x1004b860
    float GetF18();                                 // 0x1004b880
    float GetF1c();                                 // 0x1004b8a0
    int GetAreaFlags(unsigned int *all, unsigned int *diff); // 0x1004ba70
    int ComSel_GetF04(float *out);                  // 0x1004bb70
    int ComSel_GetId(int *out);                     // 0x1004bbe0
    int ComSel_GetF10(float *out);                  // 0x1004bc40
    int ComSel_GetF14(float *out);                  // 0x1004bcb0
    int ComSel_GetF18(float *out);                  // 0x1004bd20
    int ComSel_GetF1c(float *out);                  // 0x1004bd90
    int ComSel_GetF20(float *out);                  // 0x1004be00
    float ComSel_GetObjF0c(float *out);             // 0x1004bf00
    float ComSel_GetObjF10(float *out);             // 0x1004bf70
    float ComSel_GetObjF14(float *out);             // 0x1004bfe0
    int ComSel_GetByte18(char *out);                // 0x1004c050
    int ComSel_GetByte19(char *out);                // 0x1004c0b0
    int ComSel_GetByte1a(char *out);                // 0x1004c110
};

struct s_ED_cmd27 {
    int m_size;                                     // +0x00
    s_ED_cmd27 *m_next;                             // +0x04
    s_ED_cmd27 *m_prev;                             // +0x08
    int m_type;                                     // +0x0c
    int m_group;                                    // +0x10
    int m_data[10];                                 // +0x14
};

class c_ED_undo27 {
public:
    unsigned int m_flags;                           // +0x00 (0x1054eee8)
    int _04[3];
    s_ED_cmd27 *m_undoHead;                         // +0x10 (0x1054eef8)
    s_ED_cmd27 *m_undoTail;                         // +0x14 (0x1054eefc)
    s_ED_cmd27 *m_redoHead;                         // +0x18 (0x1054ef00)

    void FreeChain(s_ED_cmd27 *p);                  // 0x1005fe20
    void Append(s_ED_cmd27 *e);                     // 0x1005fe50
};

struct s_ED_uiTab27 {
    int m_id;
    int _04[3];
    int m_active;
    int _14;
};

struct s_lig_light {
    int m_raw[0x11];
};

__declspec(dllimport) float LIG_LIGHT_GetColorR(s_lig_light *l);
__declspec(dllimport) float LIG_LIGHT_GetColorG(s_lig_light *l);
__declspec(dllimport) float LIG_LIGHT_GetColorB(s_lig_light *l);
__declspec(dllimport) float LIG_LIGHT_GetRadius(s_lig_light *l);
__declspec(dllimport) float LIG_LIGHT_GetConstF(s_lig_light *l);
__declspec(dllimport) float LIG_LIGHT_GetLinearF(s_lig_light *l);
__declspec(dllimport) float LIG_LIGHT_GetCosTheta(s_lig_light *l);
__declspec(dllimport) float LIG_LIGHT_GetCosPhi(s_lig_light *l);

unsigned int GAM_SelFlags();                        // 0x1004e610
void GAM_10058b90(HWND h, unsigned int ctrlId);     // 0x10058b90
void ED_PropApply(HWND h, int id);                  // 0x1006d910
void GAM_ApplySectorLight();                        // 0x100a4830

extern s_ED_uiTab27 g_101fc40c[0xef];
extern char *g_101fddf8;
extern char *g_101fddfc;
extern char g_1022d2d0[256];
extern c_ED_ent_list27 g_1022fc70;
extern int g_1025324c;
extern s_ED_nod27 *g_10393b4c[1500];
extern unsigned int g_1054d334;
extern s_ED_nod27 *g_1054d33c;
extern int g_1054dac4;
extern char g_1054ee60[256];
extern c_ED_undo27 g_1054eee8;
extern HANDLE g_1077774c;

static inline void AppendYesNo27(char *buf, int cond)
{
    sprintf(g_1022d2d0, "%s", cond ? g_101fddf8 : g_101fddfc);
    strcat(buf, g_1022d2d0);
    strcat(buf, "\r\n");
}

// STUB: GAME 0x10091480 frame 0x34 vs 0x2c and strcat/sprintf scheduling
BOOL CALLBACK ED_BesInfoDlgProc(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_COMMAND:
        if (LOWORD(wp) == IDOK)
            EndDialog(h, 1);
        return 0;

    case WM_INITDIALOG:
        {
            char *buf = (char *)HeapAlloc(g_1077774c, 0, 0x3d090);
            if (!buf) {
                SetDlgItemTextA(h, 0x41c, "ERROR: Out of memory!");
                SetFocus(GetDlgItem(h, IDOK));
                return 0;
            }
            buf[0] = 0;

            unsigned int slot = g_1022fc70.AddSlot(0);
            if (!slot) {
                SetDlgItemTextA(h, 0x41c, "ERROR: Canot create entity!");
                SetFocus(GetDlgItem(h, IDOK));
                HeapFree(g_1077774c, 0, buf);
                return 0;
            }

            int oldLock = g_1054dac4;
            g_1054dac4 = 1;
            if (!g_1022fc70.m_slots[slot]->Load(slot, 0, (char *)lp, 0)) {
                g_1054dac4 = oldLock;
                s_ED_nod27 *nd = g_1022fc70.m_slots[slot]->m_node;
                if (nd)
                    g_1022fc70.Detach(nd);
                g_1022fc70.m_slots[slot]->Prop(0x63, 0, 0);
                g_1022fc70.m_slots[slot] = 0;
                HeapFree(g_1077774c, 0, buf);
                return 0;
            }

            strcat(buf, "  Col. Mats: ");
            char *matStart = buf + strlen(buf);

            g_10393b4c[0] = g_1022fc70.m_slots[slot]->m_node;
            int sp = 1;
            while (sp > 0) {
                s_ED_nod27 *nd = g_10393b4c[--sp];
                if (nd->m_type == 3) {
                    s_ED_col27 *col = (s_ED_col27 *)nd->m_80;
                    for (int i = 0; i < col->m_04; i++) {
                        g_1022d2d0[0] = 'X';
                        g_1022d2d0[1] = 'Y';
                        g_1022d2d0[2] = 0;
                        if (!strstr(matStart, g_1022d2d0)) {
                            if (matStart[0])
                                strcat(matStart, ",");
                            strcat(matStart, g_1022d2d0);
                        }
                    }
                } else if (nd->m_type == 1 && (nd->m_flags & 0x80) && nd->m_mesh) {
                    for (int i = 0; i < nd->m_mesh->m_nTris; i++) {
                        unsigned int m = nd->m_mesh->m_tris[i].m_34;
                        g_1022d2d0[0] = (char)(m >> 8);
                        g_1022d2d0[1] = (char)m;
                        g_1022d2d0[2] = 0;
                        if (!strstr(matStart, g_1022d2d0)) {
                            if (matStart[0])
                                strcat(matStart, ",");
                            strcat(matStart, g_1022d2d0);
                        }
                    }
                } else if (nd->m_type == 0xb || nd->m_type == 0xc) {
                    s_ED_col27 *col = (s_ED_col27 *)nd->m_80;
                    for (int i = 0; i < col->m_08; i++) {
                        unsigned int m = col->m_10[i];
                        g_1022d2d0[0] = (char)(m >> 8);
                        g_1022d2d0[1] = (char)m;
                        g_1022d2d0[2] = 0;
                        if (!strstr(matStart, g_1022d2d0)) {
                            if (matStart[0])
                                strcat(matStart, ",");
                            strcat(matStart, g_1022d2d0);
                        }
                    }
                }
                for (int c = nd->m_nChildren; c > 0 && sp < 1500; c--)
                    g_10393b4c[sp++] = nd->m_children[c - 1];
            }

            if (!matStart[0])
                strcat(buf, "None.");
            strcat(buf, "\r\n");

            s_ED_nod27 *root = g_1022fc70.m_slots[slot]->m_node;
            strcat(buf, "+Entity name: ");
            strcat(buf, root->m_name);
            strcat(buf, "\r\n");

            strcat(buf, "  File name: ");
            strcat(buf, (char *)lp);
            strcat(buf, "\r\n");

            strcat(buf, "  Clip dist.: ");
            sprintf(g_1022d2d0, "%.2f", sqrt(root->m_5c));
            strcat(buf, g_1022d2d0);
            if (root->m_5c == 0.0f)
                strcat(buf, " (no clipping)");
            strcat(buf, "\r\n");

            strcat(buf, "  Background: ");
            AppendYesNo27(buf, root->m_flags & 0x200);
            strcat(buf, "  BillboardXZ: ");
            AppendYesNo27(buf, root->m_flags & 0x400);
            strcat(buf, "  BillboardZ: ");
            AppendYesNo27(buf, root->m_flags & 0x800);
            strcat(buf, "  No Dist. Limit: ");
            AppendYesNo27(buf, root->m_flags & 0x100000);

            g_10393b4c[0] = root;
            sp = 1;
            while (sp > 0) {
                s_ED_nod27 *nd = g_10393b4c[--sp];
                if (!(nd->m_flags & 8)) {
                    g_1054ee60[0] = 0;
                    for (s_ED_nod27 *p = nd->m_parent; p != g_1022fc70.m_root; p = p->m_parent)
                        strcat(g_1054ee60, "  ");

                    strcat(buf, g_1054ee60);
                    strcat(buf, "+Subentity name: ");
                    strcat(buf, nd->m_name);
                    strcat(buf, "\r\n");

                    strcat(buf, g_1054ee60);
                    strcat(buf, "  Clip dist.: ");
                    sprintf(g_1022d2d0, "%.2f", sqrt(nd->m_5c));
                    strcat(buf, g_1022d2d0);
                    if (nd->m_5c == 0.0f)
                        strcat(buf, " (no clipping)");
                    strcat(buf, "\r\n");

                    switch (nd->m_type) {
                    case 0x06:
                        strcat(buf, g_1054ee60);
                        strcat(buf, "  Node Type: Dummy");
                        strcat(buf, "\r\n");
                        break;
                    case 0x0d:
                        strcat(buf, g_1054ee60);
                        strcat(buf, "  Node Type: Sector");
                        strcat(buf, "\r\n");
                        break;
                    case 0x0e:
                        strcat(buf, g_1054ee60);
                        strcat(buf, "  Node Type: Portal");
                        strcat(buf, "\r\n");
                        break;
                    case 0x0f:
                        strcat(buf, g_1054ee60);
                        strcat(buf, "  Node Type: Occluder");
                        strcat(buf, "\r\n");
                        break;
                    case 0x03:
                        strcat(buf, g_1054ee60);
                        strcat(buf, "  Node Type: Coll. object");
                        strcat(buf, "\r\n");
                        break;
                    case 0x01:
                        {
                            c_ED_besProp27 *bp = (c_ED_besProp27 *)nd->m_80;
                            unsigned int bf = *(unsigned int *)((char *)nd->m_80 + 4);

                            strcat(buf, g_1054ee60);
                            strcat(buf, "  Node Type: Object");
                            strcat(buf, "\r\n");

                            float fv;
                            strcat(buf, g_1054ee60);
                            strcat(buf, "  Dirlight multiplier: ");
                            bp->GetProp(0x10, &fv);
                            sprintf(g_1022d2d0, "%.2f", (double)fv);
                            strcat(buf, g_1022d2d0);
                            strcat(buf, "\r\n");

                            strcat(buf, g_1054ee60);
                            strcat(buf, "  Ambient multiplier: ");
                            bp->GetProp(0x1e, &fv);
                            sprintf(g_1022d2d0, "%.2f", (double)fv);
                            strcat(buf, g_1022d2d0);
                            strcat(buf, "\r\n");

                            strcat(buf, g_1054ee60);
                            strcat(buf, "  Dynamic object: ");
                            AppendYesNo27(buf, bf & 8);

                            strcat(buf, g_1054ee60);
                            strcat(buf, "  Apply SHM shadow: ");
                            AppendYesNo27(buf, bf & 0x400);

                            strcat(buf, g_1054ee60);
                            strcat(buf, "  Compute LM: ");
                            AppendYesNo27(buf, bf & 2);

                            c_Vector3 lmd;
                            strcat(buf, g_1054ee60);
                            strcat(buf, "  LM Density: ");
                            bp->GetProp(6, &lmd);
                            sprintf(g_1022d2d0, "%.2f , %.2f , %.2f", (double)lmd.x, (double)lmd.y, (double)lmd.z);
                            strcat(buf, g_1022d2d0);
                            strcat(buf, "\r\n");

                            strcat(buf, g_1054ee60);
                            strcat(buf, "  No smooth: ");
                            AppendYesNo27(buf, bf & 0x100);

                            strcat(buf, g_1054ee60);
                            strcat(buf, "  Cast shadow: ");
                            AppendYesNo27(buf, bf & 4);

                            int inten;
                            strcat(buf, g_1054ee60);
                            strcat(buf, "  Intensity : ");
                            bp->GetProp(0xb, &inten);
                            sprintf(g_1022d2d0, "%.2f", inten);
                            strcat(buf, g_1022d2d0);
                            strcat(buf, "\r\n");

                            strcat(buf, g_1054ee60);
                            strcat(buf, "  Cast SHM shadow : ");
                            AppendYesNo27(buf, bf & 0x80);

                            strcat(buf, g_1054ee60);
                            strcat(buf, "  For LM comp only : ");
                            AppendYesNo27(buf, bf & 0x200);

                            int *lod = *(int **)((char *)nd->m_80 + 0x18);
                            if (lod) {
                                int cnt = lod[1];
                                float *dists = (float *)lod[2];
                                for (int i = 0; i < cnt; i++) {
                                    strcat(buf, g_1054ee60);
                                    strcat(buf, "  LOD[");
                                    sprintf(g_1022d2d0, "%d] Dist.: ", i);
                                    strcat(buf, g_1022d2d0);
                                    if (dists[i] < 3.4028234663852886e+38f)
                                        sprintf(g_1022d2d0, "%.2f", sqrt(dists[i]));
                                    else
                                        strcpy(g_1022d2d0, "Infinity");
                                    strcat(buf, g_1022d2d0);
                                    strcat(buf, "\r\n");
                                }

                                strcat(buf, g_1054ee60);
                                strcat(buf, "  No LOD alpha : ");
                                AppendYesNo27(buf, *(unsigned int *)((char *)nd->m_80 + 4) & 0x20);

                                strcat(buf, g_1054ee60);
                                strcat(buf, "  Last LOD alpha : ");
                                lod[0] &= ~1;
                                AppendYesNo27(buf, lod[0] != 0);
                            }
                        }
                        break;
                    case 0x0b:
                    case 0x0c:
                        {
                            strcat(buf, g_1054ee60);
                            strcat(buf, (nd->m_type == 0xb) ? "  Node Type: Walk-collobject" : "  Node Type: Missile-collobject");
                            strcat(buf, "\r\n");

                            s_ED_col27 *col = (s_ED_col27 *)nd->m_80;
                            strcat(buf, g_1054ee60);
                            sprintf(g_1022d2d0, "  NumFaces: %d", col->m_08);
                            strcat(buf, g_1022d2d0);
                            strcat(buf, "\r\n");

                            strcat(buf, g_1054ee60);
                            sprintf(g_1022d2d0, "  Flags: %x", col->m_00);
                            strcat(buf, g_1022d2d0);
                            strcat(buf, "\r\n");

                            strcat(buf, g_1054ee60);
                            strcat(buf, "  ColMats: ");
                            char *cmStart = buf + strlen(buf);
                            for (int i = 0; i < col->m_08; i++) {
                                unsigned int m = col->m_10[i];
                                g_1022d2d0[0] = (char)(m >> 8);
                                g_1022d2d0[1] = (char)m;
                                g_1022d2d0[2] = 0;
                                if (!strstr(cmStart, g_1022d2d0)) {
                                    if (cmStart[0])
                                        strcat(cmStart, ",");
                                    strcat(cmStart, g_1022d2d0);
                                }
                            }
                            strcat(buf, "\r\n");
                        }
                        break;
                    default:
                        strcat(buf, g_1054ee60);
                        strcat(buf, "  Node Type: Unknown <------ ERROR !");
                        strcat(buf, "\r\n");
                        break;
                    }
                }
                for (int c = nd->m_nChildren; c > 0 && sp < 1500; c--)
                    g_10393b4c[sp++] = nd->m_children[c - 1];
            }

            SetDlgItemTextA(h, 0x41c, buf);

            s_ED_nod27 *nd = g_1022fc70.m_slots[slot]->m_node;
            if (nd)
                g_1022fc70.Detach(nd);
            g_1022fc70.m_slots[slot]->Prop(0x63, 0, 0);
            g_1022fc70.m_slots[slot] = 0;
            g_1054dac4 = oldLock;
            HeapFree(g_1077774c, 0, buf);
            SetFocus(GetDlgItem(h, IDOK));
        }
        return 0;
    }
    return 0;
}

static inline float GetLightFloat27(float (*fn)(s_lig_light *), float sentinel)
{
    float v = sentinel;
    for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
        s_lig_light *l = (s_lig_light *)g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node->m_80;
        if (v < 0.0f) v = fn(l);
        else if (fn(l) != v) return sentinel;
    }
    return v;
}

static inline float GetSpotFloat27(float (*fn)(s_lig_light *))
{
    float v = 2.0f;
    for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
        s_lig_light *l = (s_lig_light *)g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node->m_80;
        if (i == 0) v = fn(l);
        else if (fn(l) != v) return 2.0f;
    }
    return v;
}

static inline float GetClipDist27()
{
    float v = 0.0f;
    for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
        s_ED_nod27 *nd = g_1022fc70.m_sel[i].m_node ? g_1022fc70.m_sel[i].m_node : g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node;
        if (i == 0) v = nd->m_5c;
        else if (nd->m_5c != v) return -1.0f;
    }
    return (float)sqrt(v);
}

static inline void InlineAppendCmd27(s_ED_cmd27 *cmd)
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

// STUB: GAME 0x100722d0 frame 0x118 vs 0x120 and local snapshot layout
void ED_LightDlgSync(HWND h)
{
    unsigned int flags = GAM_SelFlags();
    if (g_1054d334 != flags)
        return;

    int sswFlags = 0;
    float sswMin = 0.0f, sswMax = 0.0f, sswR1 = 0.0f, sswR2 = 0.0f;
    if (flags & 0x800) {
        int *o = (int *)g_1022fc70.m_slots[g_1022fc70.m_sel[0].m_id]->m_node->m_80;
        sswFlags = o[1];
        sswMin = *(float *)(o + 6);
        sswMax = *(float *)(o + 7);
        sswR1 = *(float *)(o + 2);
        sswR2 = *(float *)(o + 3);
    }

    s_lig_light oldLight;
    if (flags & 2) {
        s_lig_light *src = (s_lig_light *)g_1054d33c->m_80;
        if (!src)
            return;
        oldLight = *src;
    }

    char oldName[64];
    if (flags & 1)
        strcpy(oldName, g_1054d33c->m_name);

    float oldClip = 0.0f;
    if (flags & 0x200)
        oldClip = GetClipDist27();

    int oldEvt[9];
    if (flags & 0x20)
        memcpy(oldEvt, g_1054d33c->m_80, sizeof(oldEvt));

    float oldLmdX, oldLmdY, oldLmdZ;
    int oldInten;
    float oldDirMult, oldAmbMult;
    int oldReflId;
    if (flags & 0x40) {
        {
            float vx;
            int same = 1;
            for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
                if (!g_1022fc70.m_sel[i].m_node) continue;
                c_Vector3 v;
                ((c_ED_besProp27 *)g_1022fc70.m_sel[i].m_node->m_80)->GetProp(6, &v);
                if (i == 0) vx = v.x;
                else if (fabs(vx - v.x) > 0.01) { same = 0; break; }
            }
            oldLmdX = same ? vx : 0.0f;
        }
        {
            float vy;
            int same = 1;
            for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
                if (!g_1022fc70.m_sel[i].m_node) continue;
                c_Vector3 v;
                ((c_ED_besProp27 *)g_1022fc70.m_sel[i].m_node->m_80)->GetProp(6, &v);
                if (i == 0) vy = v.y;
                else if (fabs(vy - v.y) > 0.01) { same = 0; break; }
            }
            oldLmdY = same ? vy : 0.0f;
        }
        {
            float vz;
            int same = 1;
            for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
                if (!g_1022fc70.m_sel[i].m_node) continue;
                c_Vector3 v;
                ((c_ED_besProp27 *)g_1022fc70.m_sel[i].m_node->m_80)->GetProp(6, &v);
                if (i == 0) vz = v.z;
                else if (fabs(vz - v.z) > 0.01) { same = 0; break; }
            }
            oldLmdZ = same ? vz : 0.0f;
        }
        {
            int iv;
            for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
                if (!g_1022fc70.m_sel[i].m_node) continue;
                int val;
                ((c_ED_besProp27 *)g_1022fc70.m_sel[i].m_node->m_80)->GetProp(0xb, &val);
                if (i == 0) iv = val;
                else if (iv != val) { iv = 0; break; }
            }
            oldInten = iv;
        }
        {
            float fv;
            for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
                if (!g_1022fc70.m_sel[i].m_node) continue;
                float val;
                ((c_ED_besProp27 *)g_1022fc70.m_sel[i].m_node->m_80)->GetProp(0x10, &val);
                if (i == 0) fv = val;
                else if (fv != val) { fv = -0.1f; break; }
            }
            oldDirMult = fv;
        }
        {
            float fv;
            for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
                if (!g_1022fc70.m_sel[i].m_node) continue;
                c_ED_besProp27 *bp = (c_ED_besProp27 *)g_1022fc70.m_sel[i].m_node->m_80;
                if (!bp) continue;
                float val;
                bp->GetProp(0x1e, &val);
                if (i == 0) fv = val;
                else if (fv != val) { fv = -0.1f; break; }
            }
            oldAmbMult = fv;
        }
        {
            int iv;
            for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
                if (!g_1022fc70.m_sel[i].m_node) continue;
                int val;
                ((c_ED_besProp27 *)g_1022fc70.m_sel[i].m_node->m_80)->GetProp(0x14, &val);
                if (i == 0) iv = val;
                else if (iv != val) { iv = -1; break; }
            }
            oldReflId = iv;
        }
    }

    unsigned int oldAreaFlags;
    float oldF04, oldF10, oldF14, oldF18, oldF1c, oldF20;
    int oldF08;
    if (g_1054d334 & 0x1000) {
        g_1022fc70.GetAreaFlags(&oldAreaFlags, 0);
        {
            float v = -1.0f;
            int same = 1;
            for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
                float cur = *(float *)((char *)g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node->m_80 + 4);
                if (v < 0.0f) v = cur;
                else if (cur != v) { same = 0; break; }
            }
            if (same) oldF04 = v;
        }
        {
            int v = -1;
            int same = 1;
            for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
                int cur = *(int *)((char *)g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node->m_80 + 8);
                if (v < 0) v = cur;
                else if (cur != v) { same = 0; break; }
            }
            if (same) oldF08 = v;
        }
        {
            float v = -1.0f;
            int same = 1;
            for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
                float cur = *(float *)((char *)g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node->m_80 + 0x10);
                if (v < 0.0f) v = cur;
                else if (cur != v) { same = 0; break; }
            }
            if (same) oldF10 = v;
        }
        {
            float v = -1.0f;
            int same = 1;
            for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
                float cur = *(float *)((char *)g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node->m_80 + 0x14);
                if (v < 0.0f) v = cur;
                else if (cur != v) { same = 0; break; }
            }
            if (same) oldF14 = v;
        }
        {
            float v = -1.0f;
            int same = 1;
            for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
                float cur = *(float *)((char *)g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node->m_80 + 0x18);
                if (v < 0.0f) v = cur;
                else if (cur != v) { same = 0; break; }
            }
            if (same) oldF18 = v;
        }
        {
            float v = -1.0f;
            int same = 1;
            for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
                float cur = *(float *)((char *)g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node->m_80 + 0x1c);
                if (v < 0.0f) v = cur;
                else if (cur != v) { same = 0; break; }
            }
            if (same) oldF1c = v;
        }
        {
            float v = -1.0f;
            int same = 1;
            for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
                float cur = *(float *)((char *)g_1022fc70.m_slots[g_1022fc70.m_sel[i].m_id]->m_node->m_80 + 0x20);
                if (v < 0.0f) v = cur;
                else if (cur != v) { same = 0; break; }
            }
            if (same) oldF20 = v;
        }
    }

    float oldP0c = -1.0f, oldP10 = -1.0f, oldP14 = -1.0f;
    char oldP18 = 0, oldP19 = 0, oldP1a = 0;
    if (g_1054d334 & 0x2000) {
        {
            float v = -1.0f;
            int same = 1;
            for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
                float cur = *(float *)((char *)g_1022fc70.m_sel[i].m_node->m_80 + 0xc);
                if (v < 0.0f) v = cur;
                else if (cur != v) { same = 0; break; }
            }
            oldP0c = same ? v : -1.0f;
        }
        {
            float v = -1.0f;
            int same = 1;
            for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
                float cur = *(float *)((char *)g_1022fc70.m_sel[i].m_node->m_80 + 0x10);
                if (v < 0.0f) v = cur;
                else if (cur != v) { same = 0; break; }
            }
            oldP10 = same ? v : -1.0f;
        }
        {
            float v = -1.0f;
            int same = 1;
            for (unsigned int i = 0; i < g_1022fc70.m_nSel; i++) {
                float cur = *(float *)((char *)g_1022fc70.m_sel[i].m_node->m_80 + 0x14);
                if (v < 0.0f) v = cur;
                else if (cur != v) { same = 0; break; }
            }
            oldP14 = same ? v : -1.0f;
        }
        {
            char *p0 = (char *)g_1022fc70.m_sel[0].m_node->m_80;
            char b = p0[0x18];
            int same = 1;
            for (unsigned int i = 1; i < g_1022fc70.m_nSel; i++) {
                if (*((char *)g_1022fc70.m_sel[i].m_node->m_80 + 0x18) != b) { same = 0; break; }
            }
            oldP18 = same ? b : 0;

            b = p0[0x19];
            same = 1;
            for (unsigned int j = 1; j < g_1022fc70.m_nSel; j++) {
                if (*((char *)g_1022fc70.m_sel[j].m_node->m_80 + 0x19) != b) { same = 0; break; }
            }
            oldP19 = same ? b : 0;

            b = p0[0x1a];
            same = 1;
            for (unsigned int k = 1; k < g_1022fc70.m_nSel; k++) {
                if (*((char *)g_1022fc70.m_sel[k].m_node->m_80 + 0x1a) != b) { same = 0; break; }
            }
            oldP1a = same ? b : 0;
        }
    }

    for (unsigned int ti = 0; ti < 0xef; ti++) {
        if (g_101fc40c[ti].m_active)
            ED_PropApply(h, g_101fc40c[ti].m_id);
    }

    if (g_1054d334 & 2) {
        if (fabs(LIG_LIGHT_GetColorR(&oldLight) - GetLightFloat27(LIG_LIGHT_GetColorR, -1.0f)) > 0.005
            || fabs(LIG_LIGHT_GetColorG(&oldLight) - GetLightFloat27(LIG_LIGHT_GetColorG, -1.0f)) > 0.005
            || fabs(LIG_LIGHT_GetColorB(&oldLight) - GetLightFloat27(LIG_LIGHT_GetColorB, -1.0f)) > 0.005
            || fabs(LIG_LIGHT_GetRadius(&oldLight) - GetLightFloat27(LIG_LIGHT_GetRadius, -1.0f)) > 0.005
            || fabs(LIG_LIGHT_GetConstF(&oldLight) - GetLightFloat27(LIG_LIGHT_GetConstF, -1e20f)) > 0.01
            || fabs(LIG_LIGHT_GetLinearF(&oldLight) - GetLightFloat27(LIG_LIGHT_GetLinearF, -1e20f)) > 0.01
            || fabs(LIG_LIGHT_GetCosTheta(&oldLight) - GetSpotFloat27(LIG_LIGHT_GetCosTheta)) > 0.01
            || fabs(LIG_LIGHT_GetCosPhi(&oldLight) - GetSpotFloat27(LIG_LIGHT_GetCosPhi)) > 0.01) {
            s_ED_cmd27 *cmd = (s_ED_cmd27 *)HeapAlloc(g_1077774c, 0, 0x34);
            cmd->m_size = 0x34;
            cmd->m_type = 0x1b;
            float *df = (float *)cmd->m_data;
            df[0] = GetLightFloat27(LIG_LIGHT_GetColorR, -1.0f);
            df[1] = GetLightFloat27(LIG_LIGHT_GetColorG, -1.0f);
            df[2] = GetLightFloat27(LIG_LIGHT_GetColorB, -1.0f);
            df[3] = GetLightFloat27(LIG_LIGHT_GetRadius, -1.0f);
            df[4] = GetLightFloat27(LIG_LIGHT_GetConstF, -1e20f);
            df[5] = GetLightFloat27(LIG_LIGHT_GetLinearF, -1e20f);
            df[6] = GetSpotFloat27(LIG_LIGHT_GetCosTheta);
            df[7] = GetSpotFloat27(LIG_LIGHT_GetCosPhi);
            InlineAppendCmd27(cmd);
        }
    }

    if (g_1054d334 & 1) {
        if (strcmp(oldName, g_1054d33c->m_name) != 0) {
            g_1022fc70.UniqueName(g_1022fc70.m_sel[0].m_id, 0);
            int sz = strlen(g_1054d33c->m_name) + 0x19;
            s_ED_cmd27 *cmd = (s_ED_cmd27 *)HeapAlloc(g_1077774c, 0, sz);
            cmd->m_size = sz;
            cmd->m_type = 0x1c;
            strcpy((char *)cmd->m_data, g_1054d33c->m_name);
            InlineAppendCmd27(cmd);
        }
    }

    if (g_1054d334 & 0x200) {
        if ((float)fabs(oldClip - GetClipDist27()) > 0.999f) {
            s_ED_cmd27 *cmd = (s_ED_cmd27 *)HeapAlloc(g_1077774c, 0, 0x18);
            cmd->m_size = 0x18;
            cmd->m_type = 0x45;
            *(float *)cmd->m_data = GetClipDist27();
            InlineAppendCmd27(cmd);
        }
    }

    if (g_1054d334 & 0x800) {
        int *o = (int *)g_1022fc70.m_slots[g_1022fc70.m_sel[0].m_id]->m_node->m_80;
        if (sswFlags != o[1]) {
            s_ED_cmd27 *cmd = (s_ED_cmd27 *)HeapAlloc(g_1077774c, 0, 0x18);
            cmd->m_size = 0x18;
            cmd->m_type = 0x50;
            cmd->m_data[0] = o[1];
            InlineAppendCmd27(cmd);
        }
        if ((float)fabs(sswMin - g_1022fc70.GetF18()) > 0.02f || (float)fabs(sswMax - g_1022fc70.GetF1c()) > 0.02f) {
            s_ED_cmd27 *cmd = (s_ED_cmd27 *)HeapAlloc(g_1077774c, 0, 0x1c);
            cmd->m_size = 0x1c;
            cmd->m_type = 0x51;
            *(float *)&cmd->m_data[0] = g_1022fc70.GetF18();
            *(float *)&cmd->m_data[1] = g_1022fc70.GetF1c();
            g_1054eee8.Append(cmd);
        }
        if ((float)fabs(sswR1 - g_1022fc70.GetF08()) > 0.02f || (float)fabs(sswR2 - g_1022fc70.GetF0c()) > 0.02f) {
            s_ED_cmd27 *cmd = (s_ED_cmd27 *)HeapAlloc(g_1077774c, 0, 0x1c);
            cmd->m_size = 0x1c;
            cmd->m_type = 0x52;
            *(float *)&cmd->m_data[0] = g_1022fc70.GetF08();
            *(float *)&cmd->m_data[1] = g_1022fc70.GetF0c();
            g_1054eee8.Append(cmd);
        }
    }

    if (g_1054d334 & 0x40) {
        c_Vector3 curLmd;
        curLmd.x = g_1022fc70.CommonAxis(0);
        curLmd.y = g_1022fc70.CommonAxis(1);
        curLmd.z = g_1022fc70.CommonAxis(2);
        if ((float)fabs(oldLmdX - curLmd.x) > 0.005f || (float)fabs(oldLmdY - curLmd.z) > 0.005f) {
            s_ED_cmd27 *cmd = (s_ED_cmd27 *)HeapAlloc(g_1077774c, 0, 0x20);
            cmd->m_size = 0x20;
            cmd->m_type = 0x46;
            *(c_Vector3 *)cmd->m_data = curLmd;
            g_1054eee8.Append(cmd);
        }
        if (oldInten != g_1022fc70.ComSel_GetObj_0b()) {
            s_ED_cmd27 *cmd = (s_ED_cmd27 *)HeapAlloc(g_1077774c, 0, 0x18);
            cmd->m_size = 0x18;
            cmd->m_type = 0x47;
            cmd->m_data[0] = g_1022fc70.ComSel_GetObj_0b();
            g_1054eee8.Append(cmd);
        }
        if (fabs(oldDirMult - g_1022fc70.ComSel_GetObjF_10()) > 0.9999) {
            s_ED_cmd27 *cmd = (s_ED_cmd27 *)HeapAlloc(g_1077774c, 0, 0x18);
            cmd->m_size = 0x18;
            cmd->m_type = 0x49;
            *(float *)cmd->m_data = g_1022fc70.ComSel_GetObjF_10();
            g_1054eee8.Append(cmd);
        }
        if (fabs(oldAmbMult - g_1022fc70.ComSel_GetObjF_1e()) > 0.9999) {
            s_ED_cmd27 *cmd = (s_ED_cmd27 *)HeapAlloc(g_1077774c, 0, 0x18);
            cmd->m_size = 0x18;
            cmd->m_type = 0x4e;
            *(float *)cmd->m_data = g_1022fc70.ComSel_GetObjF_1e();
            g_1054eee8.Append(cmd);
        }
        if (oldReflId != g_1022fc70.ComSel_GetObj_14()) {
            s_ED_cmd27 *cmd = (s_ED_cmd27 *)HeapAlloc(g_1077774c, 0, 0x18);
            cmd->m_size = 0x18;
            cmd->m_type = 0x4b;
            cmd->m_data[0] = g_1022fc70.ComSel_GetObj_14();
            g_1054eee8.Append(cmd);
        }
    }

    if (g_1054d334 & 0x20) {
        int *o = (int *)g_1054d33c->m_80;
        if (o[1] != oldEvt[1] || o[0] != oldEvt[0] || o[2] != oldEvt[2]
            || fabs(*(float *)(o + 5) - *(float *)(oldEvt + 5)) > 0.01
            || fabs(*(float *)(o + 6) - *(float *)(oldEvt + 6)) > 0.01) {
            s_ED_cmd27 *cmd = (s_ED_cmd27 *)HeapAlloc(g_1077774c, 0, 0x28);
            cmd->m_size = 0x28;
            cmd->m_type = 0x3f;
            cmd->m_data[0] = o[1];
            cmd->m_data[1] = o[0];
            cmd->m_data[2] = o[2];
            *(float *)&cmd->m_data[3] = *(float *)(o + 5);
            *(float *)&cmd->m_data[4] = *(float *)(o + 6);
            g_1054eee8.Append(cmd);
        }
    }

    if (g_1054d334 & 0x1000) {
        float fv;
        int iv;
        g_1022fc70.ComSel_GetF04(&fv);
        if (oldF04 != fv) {
            s_ED_cmd27 *cmd = (s_ED_cmd27 *)HeapAlloc(g_1077774c, 0, 0x18);
            cmd->m_size = 0x18;
            cmd->m_type = 0x59;
            *(float *)cmd->m_data = fv;
            g_1054eee8.Append(cmd);
        }
        g_1022fc70.ComSel_GetId(&iv);
        if (oldF08 != iv) {
            s_ED_cmd27 *cmd = (s_ED_cmd27 *)HeapAlloc(g_1077774c, 0, 0x18);
            cmd->m_size = 0x18;
            cmd->m_type = 0x5a;
            cmd->m_data[0] = iv;
            g_1054eee8.Append(cmd);
        }
        g_1022fc70.ComSel_GetF10(&fv);
        if (oldF10 != fv) {
            s_ED_cmd27 *cmd = (s_ED_cmd27 *)HeapAlloc(g_1077774c, 0, 0x18);
            cmd->m_size = 0x18;
            cmd->m_type = 0x5d;
            *(float *)cmd->m_data = fv;
            g_1054eee8.Append(cmd);
        }
        g_1022fc70.ComSel_GetF14(&fv);
        if (oldF14 != fv) {
            s_ED_cmd27 *cmd = (s_ED_cmd27 *)HeapAlloc(g_1077774c, 0, 0x18);
            cmd->m_size = 0x18;
            cmd->m_type = 0x5e;
            *(float *)cmd->m_data = fv;
            g_1054eee8.Append(cmd);
        }
        g_1022fc70.ComSel_GetF18(&fv);
        if (oldF18 != fv) {
            s_ED_cmd27 *cmd = (s_ED_cmd27 *)HeapAlloc(g_1077774c, 0, 0x18);
            cmd->m_size = 0x18;
            cmd->m_type = 0x5f;
            *(float *)cmd->m_data = fv;
            g_1054eee8.Append(cmd);
        }
        g_1022fc70.ComSel_GetF1c(&fv);
        if (oldF1c != fv) {
            s_ED_cmd27 *cmd = (s_ED_cmd27 *)HeapAlloc(g_1077774c, 0, 0x18);
            cmd->m_size = 0x18;
            cmd->m_type = 0x60;
            *(float *)cmd->m_data = fv;
            g_1054eee8.Append(cmd);
        }
        g_1022fc70.ComSel_GetF20(&fv);
        if (oldF20 != fv) {
            s_ED_cmd27 *cmd = (s_ED_cmd27 *)HeapAlloc(g_1077774c, 0, 0x18);
            cmd->m_size = 0x18;
            cmd->m_type = 0x61;
            *(float *)cmd->m_data = fv;
            g_1054eee8.Append(cmd);
        }
    }

    if (g_1054d334 & 0x2000) {
        float fv;
        char bv;
        if (g_1022fc70.ComSel_GetObjF0c(&fv) >= 0.0f && oldP0c != fv) {
            s_ED_cmd27 *cmd = (s_ED_cmd27 *)HeapAlloc(g_1077774c, 0, 0x18);
            cmd->m_size = 0x18;
            cmd->m_type = 0x63;
            *(float *)cmd->m_data = fv;
            g_1054eee8.Append(cmd);
        }
        if (g_1022fc70.ComSel_GetObjF10(&fv) >= 0.0f && oldP10 != fv) {
            s_ED_cmd27 *cmd = (s_ED_cmd27 *)HeapAlloc(g_1077774c, 0, 0x18);
            cmd->m_size = 0x18;
            cmd->m_type = 0x64;
            *(float *)cmd->m_data = fv;
            g_1054eee8.Append(cmd);
        }
        if (g_1022fc70.ComSel_GetObjF14(&fv) >= 0.0f && oldP14 != fv) {
            s_ED_cmd27 *cmd = (s_ED_cmd27 *)HeapAlloc(g_1077774c, 0, 0x18);
            cmd->m_size = 0x18;
            cmd->m_type = 0x65;
            *(float *)cmd->m_data = fv;
            g_1054eee8.Append(cmd);
        }
        if (g_1022fc70.ComSel_GetByte18(&bv) == 1 && oldP18 != bv) {
            s_ED_cmd27 *cmd = (s_ED_cmd27 *)HeapAlloc(g_1077774c, 0, 0x18);
            cmd->m_size = 0x18;
            cmd->m_type = 0x66;
            cmd->m_data[0] = (unsigned char)bv;
            g_1054eee8.Append(cmd);
        }
        if (g_1022fc70.ComSel_GetByte19(&bv) == 1 && oldP19 != bv) {
            s_ED_cmd27 *cmd = (s_ED_cmd27 *)HeapAlloc(g_1077774c, 0, 0x18);
            cmd->m_size = 0x18;
            cmd->m_type = 0x67;
            cmd->m_data[0] = (unsigned char)bv;
            g_1054eee8.Append(cmd);
        }
        if (g_1022fc70.ComSel_GetByte1a(&bv) == 1 && oldP1a != bv) {
            s_ED_cmd27 *cmd = (s_ED_cmd27 *)HeapAlloc(g_1077774c, 0, 0x18);
            cmd->m_size = 0x18;
            cmd->m_type = 0x68;
            cmd->m_data[0] = (unsigned char)bv;
            g_1054eee8.Append(cmd);
        }
    }

    GAM_ApplySectorLight();
    GAM_10058b90(h, 0x415);
}
