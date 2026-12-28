// Group 23 (TODO_4): 3 editor functions (2128 B - 3733 B).
#include <windows.h>
#include <stdio.h>

class c_Vector3 {
public:
    float x, y, z;
};

struct s_GAM_mat44 {
    float m[16];
};

struct s_ED_trs23 {
    c_Vector3 pos;
    c_Vector3 rot;
    c_Vector3 scale;
};

struct s_ED_cmd23 {
    int m_00;
    s_ED_cmd23 *m_next;                             // +0x04
    int m_08;
    int m_type;                                     // +0x0c
    int m_10;
    union {
        struct {
            int m_id;                               // +0x14
            union {
                c_Vector3 m_vec;                    // +0x18
                struct {
                    int m_sub;                      // +0x18
                    int m_1c;
                    c_Vector3 m_vec2;               // +0x20
                };
                char m_name18[1];                   // +0x18
                float m_f18;                        // +0x18
            };
        };
        c_Vector3 m_vec14;                          // +0x14
        char m_name14[1];                           // +0x14
    };
};

struct s_ED_undoItem23 {
    int m_00;
    s_ED_cmd23 *m_cmd;                              // +0x04
    s_ED_undoItem23 *m_prev;                        // +0x08
    s_ED_undoItem23 *m_next;                        // +0x0c
    int m_group;                                    // +0x10
};

class c_ED_undo23 {
public:
    int m_flags;                                    // +0x00 (0x1054eee8)
    int _04[3];
    s_ED_cmd23 *m_undoHead;                         // +0x10 (0x1054eef8)
    s_ED_undoItem23 *m_cur;                         // +0x14
    s_ED_cmd23 *m_redoHead;                         // +0x18 (0x1054ef00)

    int GetUndoName(char *s);
};

struct s_ED_tri23 {
    c_Vector3 v[3];
    char _24[0x28];                                 // stride 0x4c
};

struct s_ED_mesh23 {
    unsigned int m_nTris;                           // +0x00
    s_ED_tri23 *m_tris;                             // +0x04
};

class c_GAM_wnode23 {
public:
    c_GAM_wnode23 *m_parent;                        // +0x00
    unsigned int m_nDeps;                           // +0x04
    unsigned int **m_deps;                          // +0x08
    s_GAM_mat44 m_world;                             // +0x0c
    int _4c[4];
    s_ED_trs23 *m_trs;                              // +0x5c
    int _60;
    unsigned int m_flags;                           // +0x64
    s_GAM_mat44 *m_localMat;                         // +0x68

    s_GAM_mat44 GetWorld();                          // 0x10032ee0
    int IsHidden();                                 // 0x100332c0
};

struct s_ED_sphere23 {
    float x, y, z, r;
};

struct s_ED_nod23 {
    int m_00;
    c_GAM_wnode23 *m_wnode;                         // +0x04
    char m_name[0x40];                              // +0x08
    s_ED_mesh23 *m_mesh;                            // +0x48
    char _4c[0x1c];
    unsigned int m_nChildren;                       // +0x68
    s_ED_nod23 **m_children;                        // +0x6c
    int _70[3];
    int m_type;                                     // +0x7c
    int _80[5];
    s_ED_sphere23 *m_sphere;                        // +0x94
};

struct s_ED_slot23 {
    int m_00;
    int m_04;
    s_ED_nod23 *m_node;                             // +0x08
};

struct s_ED_box23 {
    int _00[4];
    float m_10;                                     // +0x10
};

struct s_ED_v4_23 {
    float x, y, z;
    int c;
};

__declspec(dllimport) int COM_LinePlaneCollision(c_Vector3 *p0, c_Vector3 *p1, c_Vector3 *planePt, c_Vector3 *planeNorm, c_Vector3 *outPt, float *outT);
s_GAM_mat44 GAM_MatMul(s_GAM_mat44 a, s_GAM_mat44 b);  // 0x10033250
void ED_MatFromAngles(s_GAM_mat44 *m, float rx, float ry, float rz, float sx, float sy, float sz, float tx, float ty, float tz); // 0x1003a520

extern char g_1021e8fc[];
extern int g_10226ec0;
extern s_ED_slot23 **g_1022fc94;
extern c_ED_undo23 g_1054eee8;
extern HWND g_106a1e84;

// STUB: GAME 0x10062520 1-byte mov edx,ecx vs cmp [eax+0x10],ecx loop entry shift
int c_ED_undo23::GetUndoName(char *s)
{
    s_ED_undoItem23 *p = m_cur;
    if (!p)
        return 0;
    while (p->m_group == m_cur->m_group) {
        p = p->m_prev;
        if (!p)
            return 0;
    }

    switch (p->m_cmd->m_type) {
    case 0x02: sprintf(s, "Load entity"); return 1;
    case 0x6c: sprintf(s, "Delete entity"); return 1;
    case 0x32: sprintf(s, "Set Show/Hide types"); return 1;
    case 0x33: sprintf(s, "Change scene lighting"); return 1;
    case 0x34: sprintf(s, "Change scene grass"); return 1;
    case 0x28: sprintf(s, "Create dummy"); return 1;
    case 0x31: sprintf(s, "Create dummy"); return 1;
    case 0x29:
    case 0x2a: sprintf(s, "Create light"); return 1;
    case 0x2b: sprintf(s, "Create event"); return 1;
    case 0x2c:
    case 0x2e: sprintf(s, "Create waypoint"); return 1;
    case 0x30: sprintf(s, "Create SndSwitch"); return 1;
    case 0x2d: sprintf(s, "Create entity ud"); return 1;
    case 0x0a:
    case 0x0b: sprintf(s, "Set pos"); return 1;
    case 0x14: sprintf(s, "Selected change pos"); return 1;
    case 0x15: sprintf(s, "Selected change rot"); return 1;
    case 0x13: sprintf(s, "Selected rot around"); return 1;
    case 0x6b: sprintf(s, "Selected loc rot around"); return 1;
    case 0x16: sprintf(s, "Selected mult scale"); return 1;
    case 0x17: sprintf(s, "Selected set parent"); return 1;
    case 0x1d:
    case 0x2f: sprintf(s, "Selected add/remove way"); return 1;
    case 0x18: sprintf(s, "Hide selected"); return 1;
    case 0x19: sprintf(s, "Unhide all"); return 1;
    case 0x1a: sprintf(s, "Duplicate selected"); return 1;
    case 0x1b: sprintf(s, "Change sel light"); return 1;
    case 0x1c: sprintf(s, "Change sel name"); return 1;
    case 0x36: sprintf(s, "Change LMname"); return 1;
    case 0x45: sprintf(s, "Change sel clipdist"); return 1;
    case 0x46: sprintf(s, "Change sel lm density"); return 1;
    case 0x47: sprintf(s, "Change sel lmcast intensity"); return 1;
    case 0x49: sprintf(s, "Change sel dirmult"); return 1;
    case 0x4e: sprintf(s, "Change sel ambmult"); return 1;
    case 0x4a: sprintf(s, "Change sel refltype"); return 1;
    case 0x4b: sprintf(s, "Change sel reflid"); return 1;
    case 0x4c: sprintf(s, "Change sel dbtype"); return 1;
    case 0x3c: sprintf(s, "Change sel lod"); return 1;
    case 0x3d: sprintf(s, "Change sel dstr"); return 1;
    case 0x3e: sprintf(s, "Change event impulse"); return 1;
    case 0x3f: sprintf(s, "Change event props"); return 1;
    case 0x40: sprintf(s, "Change LM"); return 1;
    case 0x41: sprintf(s, "Change Light LM"); return 1;
    case 0x43: sprintf(s, "Change WP"); return 1;
    case 0x44: sprintf(s, "Change BES flags"); return 1;
    case 0x48: sprintf(s, "Change PL flags"); return 1;
    case 0x4f: sprintf(s, "Change PL script"); return 1;
    case 0x0c: sprintf(s, "Change pos"); return 1;
    case 0x0d: sprintf(s, "Change pos"); return 1;
    case 0x20:
    case 0x21: sprintf(s, "Change rot"); return 1;
    case 0x55: sprintf(s, "Change world rot"); return 1;
    case 0x56: sprintf(s, "Change local rot"); return 1;
    case 0x22:
    case 0x23: sprintf(s, "Rotate around"); return 1;
    case 0x24:
    case 0x25: sprintf(s, "Local Rotate around"); return 1;
    case 0x10:
    case 0x11: sprintf(s, "Mult scale"); return 1;
    case 0x03: sprintf(s, "Delete selected"); return 1;
    case 0x04:
    case 0x05:
    case 0x06:
    case 0x07: sprintf(s, "Selection / deselection"); return 1;
    case 0x50: sprintf(s, "Change ssw flags"); return 1;
    case 0x53: sprintf(s, "Change ssw env1"); return 1;
    case 0x54: sprintf(s, "Change ssw env2"); return 1;
    case 0x51: sprintf(s, "Change ssw minmax"); return 1;
    case 0x52: sprintf(s, "Change ssw rads"); return 1;
    case 0x57: sprintf(s, "Add fauna types"); return 1;
    case 0x58: sprintf(s, "Remove fauna types"); return 1;
    case 0x59: sprintf(s, "Change fauna radius"); return 1;
    case 0x5a: sprintf(s, "Change fauna count"); return 1;
    case 0x5b: sprintf(s, "Change fauna hemisphere"); return 1;
    case 0x5c: sprintf(s, "Change fauna colliding"); return 1;
    case 0x5d: sprintf(s, "Change fauna max height"); return 1;
    case 0x5e: sprintf(s, "Change fauna predator radius"); return 1;
    case 0x5f: sprintf(s, "Change fauna shoot radius"); return 1;
    case 0x60: sprintf(s, "Change fauna alert radius koef"); return 1;
    case 0x61: sprintf(s, "Change fauna respawn time"); return 1;
    case 0x62: sprintf(s, "Change fauna AI makes alert"); return 1;
    case 0x63: sprintf(s, "Change portal closing distance"); return 1;
    case 0x64: sprintf(s, "Change portal items clising distance"); return 1;
    case 0x65: sprintf(s, "Change portal start fading distance"); return 1;
    case 0x66: sprintf(s, "Change portal r-color"); return 1;
    case 0x67: sprintf(s, "Change portal g-color"); return 1;
    case 0x68: sprintf(s, "Change portal b-color"); return 1;
    case 0x69: sprintf(s, "Change portal close state"); return 1;
    case 0x6a: sprintf(s, "Change portal draw state"); return 1;
    }
    return 0;
}

static inline const char *SlotName23(int id)
{
    s_ED_slot23 *sl = g_1022fc94[id];
    if (sl)
        return sl->m_node->m_name;
    return "_not_loaded_";
}

// FUNCTION: GAME 0x1005e560
void ED_RefreshC()
{
    if (!g_10226ec0 && !(g_1054eee8.m_flags & 1))
        return;

    g_10226ec0 = 0;
    g_1054eee8.m_flags &= ~1;

    HWND lb = GetDlgItem(g_106a1e84, 0x41a);
    SendMessageA(lb, LB_RESETCONTENT, 0, 0);

    s_ED_cmd23 *c = g_1054eee8.m_undoHead;
    int phase = 1;
    char buf[256];

    for (;;) {
        while (c) {
            switch (c->m_type) {
            case 0x01: sprintf(buf, "New Scene"); break;
            case 0x08: sprintf(buf, "Load sco: %s", c->m_name14); break;
            case 0x02: sprintf(buf, "Load entity (%d) '%s'", c->m_id, c->m_name18); break;
            case 0x6c: sprintf(buf, "Delete entity (%d) '%s'", c->m_id, c->m_name18); break;
            case 0x32: sprintf(buf, "Set Show/Hide types"); break;
            case 0x33: sprintf(buf, "Change scene lighting"); break;
            case 0x34: sprintf(buf, "Change scene grass"); break;
            case 0x28: sprintf(buf, "Create dummy"); break;
            case 0x31: sprintf(buf, "Create hier dummy"); break;
            case 0x29: sprintf(buf, "Create omni light"); break;
            case 0x2a: sprintf(buf, "Create spot light"); break;
            case 0x2b: sprintf(buf, "Create event"); break;
            case 0x2c:
            case 0x2e: sprintf(buf, "Create waypoint"); break;
            case 0x30: sprintf(buf, "Create SndSwitch"); break;
            case 0x2d: sprintf(buf, "Create entity ud"); break;
            case 0x14: sprintf(buf, "Selected change pos (%1.2f,%1.2f,%1.2f)", (double)c->m_vec14.x, (double)c->m_vec14.y, (double)c->m_vec14.z); break;
            case 0x15: sprintf(buf, "Selected change rot (%1.2f,%1.2f,%1.2f)", (double)c->m_vec14.x, (double)c->m_vec14.y, (double)c->m_vec14.z); break;
            case 0x55: sprintf(buf, "Change world rot (%1.2f,%1.2f,%1.2f)", (double)c->m_vec14.x, (double)c->m_vec14.y, (double)c->m_vec14.z); break;
            case 0x56: sprintf(buf, "Change local rot (%1.2f,%1.2f,%1.2f)", (double)c->m_vec14.x, (double)c->m_vec14.y, (double)c->m_vec14.z); break;
            case 0x13: sprintf(buf, "Sel rot around"); break;
            case 0x6b: sprintf(buf, "Sel loc rot around"); break;
            case 0x16: sprintf(buf, "Selected mult scale (%1.2f,%1.2f,%1.2f)", (double)c->m_vec14.x, (double)c->m_vec14.y, (double)c->m_vec14.z); break;
            case 0x17: sprintf(buf, "Selected set parent"); break;
            case 0x1d:
            case 0x2f: sprintf(buf, "Selected add/remove way"); break;
            case 0x18: sprintf(buf, "Hide selected"); break;
            case 0x19: sprintf(buf, "Unhide All"); break;
            case 0x1a: sprintf(buf, "Duplicate selected"); break;
            case 0x1b: sprintf(buf, "Change sel light"); break;
            case 0x1c: sprintf(buf, "Change sel name"); break;
            case 0x36: sprintf(buf, "Change LMname"); break;
            case 0x45: sprintf(buf, "Change sel clipdist"); break;
            case 0x46: sprintf(buf, "Change sel lm density"); break;
            case 0x47: sprintf(buf, "Change sel lmcast intensity"); break;
            case 0x49: sprintf(buf, "Change sel dirmult"); break;
            case 0x4e: sprintf(buf, "Change sel ambmult"); break;
            case 0x4a: sprintf(buf, "Change sel refltype"); break;
            case 0x4b: sprintf(buf, "Change sel reflid"); break;
            case 0x4c: sprintf(buf, "Change sel dbtype"); break;
            case 0x3c: sprintf(buf, "Change sel lod %d val: %2.2f", c->m_id, (double)c->m_f18); break;
            case 0x3d: sprintf(buf, "Change sel dstr %d val: %2.2f", c->m_id, (double)c->m_f18); break;
            case 0x3e: sprintf(buf, "Change event impulse: %d", c->m_id); break;
            case 0x3f: sprintf(buf, "Change event props"); break;
            case 0x40: sprintf(buf, "Change LM"); break;
            case 0x41: sprintf(buf, "Change Light LM"); break;
            case 0x43: sprintf(buf, "Change WP"); break;
            case 0x44: sprintf(buf, "Change BES flags"); break;
            case 0x48: sprintf(buf, "Change PL flags"); break;
            case 0x57: sprintf(buf, "Add fauna types"); break;
            case 0x58: sprintf(buf, "Remove fauna types"); break;
            case 0x59: sprintf(buf, "Change fauna radius"); break;
            case 0x5a: sprintf(buf, "Change fauna count"); break;
            case 0x5b: sprintf(buf, "Change fauna hemisphere"); break;
            case 0x5c: sprintf(buf, "Change fauna colliding"); break;
            case 0x5d: sprintf(buf, "Change fauna max height"); break;
            case 0x5e: sprintf(buf, "Change fauna predator radius"); break;
            case 0x5f: sprintf(buf, "Change fauna shoot radius"); break;
            case 0x60: sprintf(buf, "Change fauna alert radius koef"); break;
            case 0x61: sprintf(buf, "Change fauna respawn time"); break;
            case 0x62: sprintf(buf, "Change fauna AI makes alert"); break;
            case 0x63: sprintf(buf, "Change portal clising distance"); break;
            case 0x64: sprintf(buf, "Change portal items clising distance"); break;
            case 0x65: sprintf(buf, "Change portal start fading distance"); break;
            case 0x66: sprintf(buf, "Change portal r-color"); break;
            case 0x67: sprintf(buf, "Change portal g-color"); break;
            case 0x68: sprintf(buf, "Change portal b-color"); break;
            case 0x69: sprintf(buf, "Change portal close state"); break;
            case 0x6a: sprintf(buf, "Change portal draw state"); break;
            case 0x0a:
                sprintf(buf, "Set pos %s (%1.2f,%1.2f,%1.2f)", SlotName23(c->m_id), (double)c->m_vec.x, (double)c->m_vec.y, (double)c->m_vec.z);
                break;
            case 0x0b:
                {
                    const char *nm = SlotName23(c->m_id);
                    if (g_1022fc94[c->m_id])
                        sprintf(buf, "Set pos %s : %d (%1.2f,%1.2f,%1.2f)", nm, c->m_sub, (double)c->m_vec2.x, (double)c->m_vec2.y, (double)c->m_vec2.z);
                }
                break;
            case 0x0c:
                sprintf(buf, "Change pos %s (%1.2f,%1.2f,%1.2f)", SlotName23(c->m_id), (double)c->m_vec.x, (double)c->m_vec.y, (double)c->m_vec.z);
                break;
            case 0x0d:
                {
                    const char *nm = SlotName23(c->m_id);
                    if (g_1022fc94[c->m_id])
                        sprintf(buf, "Change pos %s : %d (%1.2f,%1.2f,%1.2f)", nm, c->m_sub, (double)c->m_vec2.x, (double)c->m_vec2.y, (double)c->m_vec2.z);
                }
                break;
            case 0x1e:
                sprintf(buf, "Set rot %s (%1.2f,%1.2f,%1.2f)", SlotName23(c->m_id), (double)c->m_vec.x, (double)c->m_vec.y, (double)c->m_vec.z);
                break;
            case 0x1f:
                {
                    const char *nm = SlotName23(c->m_id);
                    if (g_1022fc94[c->m_id])
                        sprintf(buf, "Set rot %s : %d (%1.2f,%1.2f,%1.2f)", nm, c->m_sub, (double)c->m_vec2.x, (double)c->m_vec2.y, (double)c->m_vec2.z);
                }
                break;
            case 0x20:
                sprintf(buf, "Change rot %s (%1.2f,%1.2f,%1.2f)", SlotName23(c->m_id), (double)c->m_vec.x, (double)c->m_vec.y, (double)c->m_vec.z);
                break;
            case 0x22:
            case 0x23:
                sprintf(buf, "Rotate around");
                break;
            case 0x24:
            case 0x25:
                sprintf(buf, "Local Rotate around");
                break;
            case 0x21:
                {
                    const char *nm = SlotName23(c->m_id);
                    if (g_1022fc94[c->m_id])
                        sprintf(buf, "Change rot %s : %d (%1.2f,%1.2f,%1.2f)", nm, c->m_sub, (double)c->m_vec2.x, (double)c->m_vec2.y, (double)c->m_vec2.z);
                }
                break;
            case 0x0e:
                sprintf(buf, "Set scale %s (%1.2f,%1.2f,%1.2f)", SlotName23(c->m_id), (double)c->m_vec.x, (double)c->m_vec.y, (double)c->m_vec.z);
                break;
            case 0x0f:
                {
                    const char *nm = SlotName23(c->m_id);
                    if (g_1022fc94[c->m_id])
                        sprintf(buf, "Set scale %s : %d (%1.2f,%1.2f,%1.2f)", nm, c->m_sub, (double)c->m_vec2.x, (double)c->m_vec2.y, (double)c->m_vec2.z);
                }
                break;
            case 0x10:
                sprintf(buf, "Mult scale %s (%1.2f,%1.2f,%1.2f)", SlotName23(c->m_id), (double)c->m_vec.x, (double)c->m_vec.y, (double)c->m_vec.z);
                break;
            case 0x11:
                {
                    const char *nm = SlotName23(c->m_id);
                    if (g_1022fc94[c->m_id])
                        sprintf(buf, "Mult scale %s : %d (%1.2f,%1.2f,%1.2f)", nm, c->m_sub, (double)c->m_vec2.x, (double)c->m_vec2.y, (double)c->m_vec2.z);
                }
                break;
            case 0x03: sprintf(buf, "Delete selected"); break;
            case 0x04: sprintf(buf, "Select entity: %s", SlotName23(c->m_id)); break;
            case 0x05: sprintf(buf, "Deselect entity: %s", SlotName23(c->m_id)); break;
            case 0x06: sprintf(buf, "Select sub-entity: %s : %d", SlotName23(c->m_id), c->m_sub); break;
            case 0x07: sprintf(buf, "Deselect sub-entity: %s : %d", SlotName23(c->m_id), c->m_sub); break;
            case 0x4f: sprintf(buf, "Change pl script"); break;
            case 0x50: sprintf(buf, "Change ssw flags"); break;
            case 0x53: sprintf(buf, "Change ssw env1"); break;
            case 0x54: sprintf(buf, "Change ssw env2"); break;
            case 0x51: sprintf(buf, "Change ssw minmax"); break;
            case 0x52: sprintf(buf, "Change ssw rads"); break;
            default:   sprintf(buf, "Unknown Command : %d", c->m_type); break;
            }
            SendMessageA(lb, LB_ADDSTRING, 0, (LPARAM)buf);
            c = c->m_next;
        }
        if (!phase)
            break;
        c = g_1054eee8.m_redoHead;
        if (!c)
            break;
        phase = 0;
        SendMessageA(lb, LB_ADDSTRING, 0, (LPARAM)g_1021e8fc);
        SendMessageA(lb, LB_ADDSTRING, 0, (LPARAM)"===== Redo =====");
    }
}

static inline c_Vector3 XformPt23(const s_GAM_mat44 &mat, const c_Vector3 &p)
{
    float invW = 1.0f / (mat.m[11] * p.z + mat.m[7] * p.y + mat.m[3] * p.x + mat.m[15]);
    c_Vector3 r;
    r.x = (mat.m[0] * p.x + mat.m[8] * p.z + mat.m[4] * p.y + mat.m[12]) * invW;
    r.y = (mat.m[9] * p.z + mat.m[5] * p.y + mat.m[1] * p.x + mat.m[13]) * invW;
    r.z = (mat.m[10] * p.z + mat.m[6] * p.y + mat.m[2] * p.x + mat.m[14]) * invW;
    return r;
}

static inline float Min3_23(float a, float b, float c)
{
    if (a < b)
        return (a < c) ? a : c;
    return (b < c) ? b : c;
}

static inline float Max3_23(float a, float b, float c)
{
    if (a > b)
        return (a > c) ? a : c;
    return (b > c) ? b : c;
}

// STUB: GAME 0x1008d5f0 frame 0x154 vs 0x15c and inlined transform/min3 helpers
int ED_NodLines(s_ED_nod23 *n, s_ED_box23 *b, float step, s_ED_v4_23 *out, int max, int c)
{
    int count = 0;
    for (unsigned int i = 0; i < n->m_nChildren; i++)
        count += ED_NodLines(n->m_children[i], b, step, out + count, max - count, c);

    if (count >= max || n->m_type != 1 || !n->m_mesh || n->m_mesh->m_nTris == 0)
        return count;

    c_GAM_wnode23 *wn = n->m_wnode;
    if (!(wn->m_flags & 2)) {
        if ((wn->m_flags & 4) || (wn->m_parent && wn->m_parent->IsHidden())) {
            for (unsigned int d = 0; d < wn->m_nDeps; d++)
                *wn->m_deps[d] |= 4;
            wn->m_flags &= ~4;
            if (wn->m_parent) {
                if (wn->m_trs) {
                    s_GAM_mat44 loc;
                    s_ED_trs23 *t = wn->m_trs;
                    ED_MatFromAngles(&loc, t->rot.x, t->rot.y, t->rot.z, t->scale.x, t->scale.y, t->scale.z, t->pos.x, t->pos.y, t->pos.z);
                    wn->m_world = GAM_MatMul(wn->m_parent->GetWorld(), loc);
                } else {
                    wn->m_world = GAM_MatMul(wn->m_parent->GetWorld(), *wn->m_localMat);
                }
            } else {
                if (wn->m_trs) {
                    s_ED_trs23 *t = wn->m_trs;
                    ED_MatFromAngles(&wn->m_world, t->rot.x, t->rot.y, t->rot.z, t->scale.x, t->scale.y, t->scale.z, t->pos.x, t->pos.y, t->pos.z);
                } else {
                    wn->m_world = *wn->m_localMat;
                }
            }
        }
    }

    s_GAM_mat44 mat = wn->m_world;
    s_ED_tri23 *tris = n->m_mesh->m_tris;
    unsigned int nTris = n->m_mesh->m_nTris;

    float zMin, zMax;
    if (n->m_sphere) {
        zMin = n->m_sphere->z - n->m_sphere->r;
        zMax = n->m_sphere->z + n->m_sphere->r;
    } else {
        c_Vector3 p0 = XformPt23(mat, tris[0].v[0]);
        c_Vector3 p1 = XformPt23(mat, tris[0].v[1]);
        c_Vector3 p2 = XformPt23(mat, tris[0].v[2]);
        zMin = Min3_23(p0.z, p1.z, p2.z);
        zMax = Max3_23(p0.z, p1.z, p2.z);

        for (unsigned int t = 1; t < nTris; t++) {
            c_Vector3 q0 = XformPt23(mat, tris[t].v[0]);
            c_Vector3 q1 = XformPt23(mat, tris[t].v[1]);
            c_Vector3 q2 = XformPt23(mat, tris[t].v[2]);
            float lo = Min3_23(q0.z, q1.z, q2.z);
            if (lo < zMin) zMin = lo;
            float hi = Max3_23(q0.z, q1.z, q2.z);
            if (hi > zMax) zMax = hi;
        }
    }

    int kStart = (int)((zMin - b->m_10) / step) + 1;
    int kEnd = (int)((zMax - b->m_10) / step);

    for (int k = kStart; k <= kEnd; k++) {
        c_Vector3 planePt;
        planePt.x = 0.0f;
        planePt.y = 0.0f;
        planePt.z = (float)k * step + b->m_10;
        c_Vector3 planeNorm;
        planeNorm.x = 0.0f;
        planeNorm.y = 0.0f;
        planeNorm.z = 1.0f;

        for (unsigned int t = 0; t < nTris; t++) {
            c_Vector3 v0 = XformPt23(mat, tris[t].v[0]);
            c_Vector3 v1 = XformPt23(mat, tris[t].v[1]);
            c_Vector3 v2 = XformPt23(mat, tris[t].v[2]);
            float lo = Min3_23(v0.z, v1.z, v2.z);
            float hi = Max3_23(v0.z, v1.z, v2.z);

            if (planePt.z > lo && planePt.z < hi) {
                int saved = count;
                c_Vector3 hit;
                float u;

                if (COM_LinePlaneCollision(&v0, &v1, &planePt, &planeNorm, &hit, &u) && u >= 0.0f && u <= 1.0f && count < max) {
                    out[count].x = hit.x;
                    out[count].y = hit.y;
                    out[count].z = hit.z;
                    out[count].c = c;
                    count++;
                }
                if (COM_LinePlaneCollision(&v1, &v2, &planePt, &planeNorm, &hit, &u) && u >= 0.0f && u <= 1.0f && count < max) {
                    out[count].x = hit.x;
                    out[count].y = hit.y;
                    out[count].z = hit.z;
                    out[count].c = c;
                    count++;
                }
                if (COM_LinePlaneCollision(&v2, &v0, &planePt, &planeNorm, &hit, &u) && u >= 0.0f && u <= 1.0f && count < max) {
                    out[count].x = hit.x;
                    out[count].y = hit.y;
                    out[count].z = hit.z;
                    out[count].c = c;
                    count++;
                }

                int added = count - saved;
                if (added == 3) {
                    float dx, dy, dz;
                    dx = out[saved + 1].x - out[saved].x;
                    dy = out[saved + 1].y - out[saved].y;
                    dz = out[saved + 1].z - out[saved].z;
                    float d01 = dz * dz + dy * dy + dx * dx;

                    dx = out[saved + 2].x - out[saved + 1].x;
                    dy = out[saved + 2].y - out[saved + 1].y;
                    dz = out[saved + 2].z - out[saved + 1].z;
                    float d12 = dz * dz + dy * dy + dx * dx;

                    dx = out[saved].x - out[saved + 2].x;
                    dy = out[saved].y - out[saved + 2].y;
                    dz = out[saved].z - out[saved + 2].z;
                    float d20 = dz * dz + dy * dy + dx * dx;

                    if (d01 < d12 && d01 < d20)
                        out[saved] = out[saved + 2];
                    count = saved + 2;
                } else if (added != 2) {
                    count = saved;
                }

                if (count >= max)
                    return count;
            }
        }
    }

    return count;
}
