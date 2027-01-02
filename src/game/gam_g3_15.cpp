// Group 15 (TODO_3): 7 medium/small functions (122 B - 1061 B).
#include <windows.h>
#include <ctype.h>
#include <io.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    c_Vector3() {}
    float x, y, z;

    c_Vector3 Sub(c_Vector3 b) const;               // 0x100249b0
};

struct s_GAM_mat44 {
    float m[16];
};

struct s_sphere {
    c_Vector3 pos;
    float rad;
};

struct s_ED_box15 {
    float minx, maxx;
    float miny, maxy;
    float minz, maxz;
};

class c_GAM_wnode15 {
public:
    c_GAM_wnode15 *m_parent;
    unsigned int m_numDeps;
    unsigned int **m_deps;
    s_GAM_mat44 m_world;
    c_Vector3 m_scale;
    float m_maxScale;
    void *m_trs;
    int m_60;
    unsigned int m_flags;

    s_GAM_mat44 GetWorld();                         // 0x10032ee0
    int IsHidden();                                 // 0x100332c0
    void Remove(unsigned int *dep);                 // 0x10042730
    void GetScale(c_Vector3 *out);                  // 0x10087ba0
};

struct s_ED_sph15 {
    c_Vector3 m_local;
    c_Vector3 m_world;
    float m_rad;
    c_GAM_wnode15 *m_wn;
    unsigned int m_flags;
};

class c_ED_renObj15 {
public:
    virtual void Render();                          // +0x00
    int _04[2];
    s_ED_sph15 *m_sph;
};

struct s_NOD {
    s_NOD *m_0;
    c_GAM_wnode15 *m_4;
    char _08[0x60];
    unsigned int m_68;
    s_NOD **m_6c;
    int _70[3];
    int m_7c;
    void *m_80;
};

struct s_ED_pairItem15 {
    int m_00;
    s_NOD *m_node;
    char _08[0x200];
};

class c_ED_pairSet {
public:
    s_ED_pairItem15 *m_items;
    int m_count;

    void Render(int idx, c_GAM_wnode15 *pos);
};

struct s_ED_key15 {
    int m_id;
    c_Vector3 m_pos;
    c_Vector3 m_dir;
    c_Vector3 m_up;
    float m_fov;
    float m_2c;

    s_ED_key15() {}
};

struct s_ED_ang15 {
    int m_id;
    c_Vector3 m_ang;
    float m_10;
};

class c_GUI_curve15 {
public:
    int _00[4];
    int GetTan(unsigned int i, c_Vector3 *v, int mode); // 0x10020fd0
};

class c_ED_tracks15 {
public:
    char m_name[0x100];
    s_ED_key15 m_base;                              // +0x100
    s_ED_key15 m_cur;                               // +0x130
    s_ED_ang15 m_angBase;                           // +0x160
    s_ED_ang15 m_angCur;                            // +0x174
    int m_minFrame;                                 // +0x188
    int m_maxFrame;                                 // +0x18c
    int m_190;                                      // +0x190
    int m_194;                                      // +0x194
    float m_198;                                    // +0x198
    float m_19c;                                    // +0x19c
    int m_1a0;                                      // +0x1a0
    int m_1a4;                                      // +0x1a4
    int m_mode;                                     // +0x1a8
    int _1ac;
    s_ED_key15 **m_keys1;                           // +0x1b0
    int _1b4;
    unsigned int m_cnt1;                            // +0x1b8
    s_ED_ang15 **m_keys2;                           // +0x1bc
    int _1c0;
    unsigned int m_cnt2;                            // +0x1c4
    c_GUI_curve15 m_curve1;                         // +0x1c8

    int GetItem(unsigned int idx, c_Vector3 *out, int type); // 0x10024f40
    int AddKey(s_ED_key15 *in, c_Vector3 *tan);     // 0x10025110
    int AddAng(s_ED_ang15 *in, c_Vector3 *tan);     // 0x10025b10
    unsigned int Count(int type);                   // 0x10025d20
};

struct s_GUI_fileDlg15 {
    int m_00;
    int m_04;
    HWND m_hwnd;
    HINSTANCE m_inst;
    char *m_title;
    char *m_filter;
    int m_save;
    char *m_defExt;
    char *m_initDir;
    char m_path[0x400];
};

struct s_ED_anmHdr15 {
    unsigned int m_magic;                           // +0x00
    unsigned int m_hdrSize;                         // +0x04
    unsigned int m_ver;                             // +0x08
    char m_name[0x10];                              // +0x0c
    unsigned int m_cnt1;                            // +0x1c
    int m_minFrame;                                 // +0x20
    int m_maxFrame;                                 // +0x24
    s_ED_key15 m_base;                              // +0x28 (0x30)
    s_ED_key15 m_cur;                               // +0x58 (0x30)
    int m_88;                                       // +0x88
    float m_8c;                                     // +0x8c
    int m_90;                                       // +0x90
    float m_94;                                     // +0x94
    unsigned int m_flags;                           // +0x98
    unsigned int m_cnt2;                            // +0x9c
    s_ED_ang15 m_angBase;                           // +0xa0 (0x14)
    s_ED_ang15 m_angCur;                            // +0xb4 (0x14)
};

struct s_ED_camData15 {
    c_Vector3 pos;
    float fov;
    int _10[5];
    c_Vector3 dir;
    c_Vector3 up;
};

struct s_ED_itemPair15 {
    int a;
    int b;
};

struct s_ED_itemGrp15 {
    char *m_name;
    int m_count;
    s_ED_itemPair15 *m_pairs;
};

struct s_ED_wiz15 {
    char m_dir[0x200];
    char m_name[0x64];
    char m_terrain[0x64];
    char m_sky[0x64];
};

struct s_ED_cmd {
    unsigned int m_size;
    s_ED_cmd *m_next;
    s_ED_cmd *m_prev;
    unsigned int m_type;
    int m_groupId;
};

class c_ED_undo {
public:
    unsigned int m_flags;
    int _04[3];
    s_ED_cmd *m_undoHead;
    s_ED_cmd *m_undoTail;
    s_ED_cmd *m_redoHead;

    void Exec(s_ED_cmd *c);                         // 0x10060810
    void Redo();
};

#define V10(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4(); \
    virtual void n##5(); virtual void n##6(); virtual void n##7(); virtual void n##8(); virtual void n##9();
class c_GAM_drv15 {
public:
    V10(A) V10(B)
    virtual void C0(); virtual void C1(); virtual void C2(); virtual void C3();
    virtual HWND GetWnd();                          // +0x60 (24)
    virtual HINSTANCE GetInst();                    // +0x64 (25)
    virtual void C6(); virtual void C7();
    virtual s_ED_camData15 *GetCamData();           // +0x70 (28)
};

__declspec(dllimport) void COM_message(char *, ...);
__declspec(dllimport) int REN_sphere_visible_planes(s_sphere *, int);
__declspec(dllimport) void COM_DrawImageHDC(HDC, char *, int, int);

int GAM_StrCpy(char *dst, const char *src);         // 0x10023210
int GUI_FileDialog(s_GUI_fileDlg15 *d);             // 0x1002b780
c_Vector3 ED_TransformPoint(c_Vector3 *p, s_GAM_mat44 *m); // 0x1004e0f0
void GAM_RenderNodeRec(s_NOD *n);                   // 0x1009b380

extern int g_10224350;
extern char g_10224364[260];
extern s_ED_wiz15 *g_10253754;
extern int g_106abb88;
extern s_ED_itemGrp15 *g_106abb8c;
extern c_GAM_drv15 *g_1077748c;
extern HANDLE g_1077774c;

static inline void ED_RenderOneNode15(s_NOD *n)
{
    if (n->m_7c == 1) {
        c_ED_renObj15 *obj = (c_ED_renObj15 *)n->m_80;
        s_ED_sph15 *sp = obj->m_sph;
        if ((sp->m_flags & 4) || sp->m_wn->IsHidden()) {
            sp->m_flags &= ~4;
            c_GAM_wnode15 *wn = sp->m_wn;
            wn->GetWorld();
            sp->m_world = ED_TransformPoint(&sp->m_local, &wn->m_world);
        }
        s_sphere vs;
        vs.pos = sp->m_world;
        s_ED_sph15 *sp2 = obj->m_sph;
        c_GAM_wnode15 *wn = sp2->m_wn;
        wn->GetScale(0);
        vs.rad = wn->m_maxScale * sp2->m_rad;
        if (REN_sphere_visible_planes(&vs, 6))
            obj->Render();
    }
    for (unsigned int i = 0; i < n->m_68; i++)
        GAM_RenderNodeRec(n->m_6c[i]);
}

static __forceinline void ED_SetParent15(c_GAM_wnode15 *wn, c_GAM_wnode15 *parent)
{
    if (wn->m_parent)
        wn->m_parent->Remove(&wn->m_flags);
    wn->m_parent = parent;
    if (parent) {
        unsigned int *dep = &wn->m_flags;
        if (dep) {
            unsigned int oldCnt = parent->m_numDeps++;
            unsigned int **arr = (unsigned int **)HeapAlloc(g_1077774c, 0, (oldCnt + 1) * 4);
            if (parent->m_deps) {
                memcpy(arr, parent->m_deps, oldCnt * 4);
                if (parent->m_deps) {
                    HeapFree(g_1077774c, 0, parent->m_deps);
                    parent->m_deps = 0;
                }
            }
            parent->m_deps = arr;
            parent->m_deps[oldCnt] = dep;
        }
        parent->m_60++;
    }
}

// FUNCTION: GAME 0x1009be40
void c_ED_pairSet::Render(int idx, c_GAM_wnode15 *pos)
{
    if (idx >= 0 && idx < m_count) {
        if (!pos && !m_items[idx].m_node->m_4->m_parent) {
            ED_RenderOneNode15(m_items[idx].m_node);
        } else {
            c_GAM_wnode15 *oldParent = m_items[idx].m_node->m_4->m_parent;
            ED_SetParent15(m_items[idx].m_node->m_4, pos);

            m_items[idx].m_node->m_4->m_flags |= 4;
            ED_RenderOneNode15(m_items[idx].m_node);

            ED_SetParent15(m_items[idx].m_node->m_4, oldParent);
        }
    }
}

static __forceinline c_Vector3 V_Sub15(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static __forceinline void GetAngBase(c_ED_tracks15 *tr, s_ED_ang15 *out)
{
    if (out && tr->m_1a4 == 2)
        *out = tr->m_angBase;
}

static __forceinline void GetAngCur(c_ED_tracks15 *tr, s_ED_ang15 *out)
{
    if (out && tr->m_1a4 == 2)
        *out = tr->m_angCur;
}

static __forceinline void GetBase(c_ED_tracks15 *tr, s_ED_key15 *out)
{
    if (out)
        *out = tr->m_base;
}

static __forceinline void GetCur(c_ED_tracks15 *tr, s_ED_key15 *out)
{
    if (out)
        *out = tr->m_cur;
}

static __forceinline void KeyDiff(s_ED_key15 *base, s_ED_key15 *cur, s_ED_key15 *rel)
{
    if (base && !((rel == NULL) | (cur == NULL))) {
        rel->m_fov = cur->m_fov - base->m_fov;
        rel->m_pos = V_Sub15(cur->m_pos, base->m_pos);
        rel->m_dir = cur->m_dir.Sub(base->m_dir);
        rel->m_up = cur->m_up.Sub(base->m_up);
        rel->m_2c = cur->m_2c;
    }
}

static __forceinline c_ED_tracks15 *GetSelTracks(HWND dlg)
{
    int sel = SendDlgItemMessageA(dlg, 0x493, LB_GETCARETINDEX, 0, 0);
    if (sel == -1)
        return 0;

    int itemData = SendDlgItemMessageA(dlg, 0x493, LB_GETITEMDATA, sel, 0);
    return (itemData == -1) ? 0 : (c_ED_tracks15 *)itemData;
}

// FUNCTION: GAME 0x1002baf0
int GAM_1002baf0(HWND dlg)
{
    c_ED_tracks15 *tr = GetSelTracks(dlg);
    if (!tr)
        return -8;

    int res;
    s_ED_ang15 angBase, angCur, angRel;
    s_ED_key15 base, cur, rel;
    switch (tr->m_mode) {
    case 2: {
        GetAngBase(tr, &angBase);
        GetAngCur(tr, &angCur);
        angRel.m_ang = V_Sub15(angCur.m_ang, angBase.m_ang);
        angRel.m_id = SendDlgItemMessageA(dlg, 0x495, 0x8007, 0, 0);
        angRel.m_10 = 1.0f;
        res = tr->AddAng(&angRel, 0);
        if ((unsigned int)res < 0xffffff00 && res != (int)0x80000001)
            SendDlgItemMessageA(dlg, 0x495, 0x8008, angRel.m_id, 0);
        break;
    }
    case 1: {
        GetBase(tr, &base);
        if (g_10224350) {
            cur.m_id = tr->m_cur.m_id;
            s_ED_camData15 *cam = g_1077748c->GetCamData();
            cur.m_fov = cam->fov;
            cur.m_pos = cam->pos;
            cur.m_dir = cam->dir;
            cur.m_up = cam->up;
        } else {
            GetCur(tr, &cur);
        }
        KeyDiff(&base, &cur, &rel);
        rel.m_id = SendDlgItemMessageA(dlg, 0x495, 0x8007, 0, 0);
        rel.m_2c = 1.0f;
        res = tr->AddKey(&rel, 0);
        if ((unsigned int)res < 0xffffff00 && res != (int)0x80000001) {
            SendDlgItemMessageA(dlg, 0x495, 0x8008, cur.m_id, 0);
            tr->m_190 = rel.m_id;
        }
        break;
    }
    }
    return res;
}

// STUB: GAME 0x1002b380 16.5% header struct layout and loop register allocation
int GAM_1002b380(HWND h, int idx)
{
    s_ED_anmHdr15 hdr;
    s_GUI_fileDlg15 fd;
    DWORD written;

    fd.m_inst = g_1077748c->GetInst();
    fd.m_initDir = strlen(g_10224364) ? g_10224364 : 0;
    fd.m_hwnd = h;
    fd.m_save = 1;
    fd.m_defExt = "*.anm";
    fd.m_filter = "Animation files (*.anm)\0*.anm\0All files (*.*)\0*.*\0";
    fd.m_title = "Save...";
    fd.m_00 = 0;
    fd.m_04 = 0;
    if (!GUI_FileDialog(&fd))
        return -1;

    HANDLE hf = CreateFileA(fd.m_path, GENERIC_WRITE, FILE_SHARE_READ, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (hf == INVALID_HANDLE_VALUE) {
        MessageBoxA(h, "Cannot save file!", "Error", 0);
        return -1;
    }

    int cnt = SendDlgItemMessageA(h, 0x493, LB_GETCOUNT, 0, 0);
    if (cnt == -1 || (unsigned int)idx >= (unsigned int)cnt)
        return -8;

    int itemData = SendDlgItemMessageA(h, 0x493, LB_GETITEMDATA, idx, 0);
    c_ED_tracks15 *tr = (itemData == -1) ? 0 : (c_ED_tracks15 *)itemData;
    if (!tr)
        return -8;

    hdr.m_magic = 0x325f4142;
    hdr.m_hdrSize = sizeof(s_ED_anmHdr15);
    hdr.m_ver = 1;
    GAM_StrCpy(hdr.m_name, tr->m_name);
    hdr.m_cnt1 = tr->m_cnt1;
    hdr.m_minFrame = tr->m_minFrame;
    hdr.m_maxFrame = tr->m_maxFrame;
    hdr.m_base = tr->m_base;
    hdr.m_cur = tr->m_cur;
    hdr.m_88 = tr->m_194;
    hdr.m_8c = tr->m_19c;
    hdr.m_90 = tr->m_1a0;
    hdr.m_94 = tr->m_198;
    hdr.m_flags = tr->m_1a4;
    if (hdr.m_flags & 2) {
        hdr.m_cnt2 = (tr->m_1a4 == 2) ? tr->m_cnt2 : 0;
        if (tr->m_1a4 == 2)
            hdr.m_angBase = tr->m_angBase;
        if (tr->m_1a4 == 2)
            hdr.m_angCur = tr->m_angCur;
    } else {
        hdr.m_cnt2 = 0;
    }

    hdr.m_flags |= 0x10000;
    WriteFile(hf, &hdr, sizeof(s_ED_anmHdr15), &written, 0);

    for (unsigned int i = 0; i < tr->m_cnt1; i++) {
        s_ED_key15 key;
        if (i < tr->m_cnt1)
            key = *tr->m_keys1[i];
        WriteFile(hf, &key, sizeof(s_ED_key15), &written, 0);
        c_Vector3 tan;
        if (i < tr->m_cnt1)
            tr->m_curve1.GetTan(i, &tan, 5);
        WriteFile(hf, &tan, sizeof(c_Vector3), &written, 0);
    }

    if (hdr.m_flags & 2) {
        for (unsigned int j = 0; tr->m_1a4 == 2 && j < tr->m_cnt2; j++) {
            s_ED_ang15 ang;
            if (j < tr->Count(2))
                ang = *tr->m_keys2[j];
            WriteFile(hf, &ang, sizeof(s_ED_ang15), &written, 0);
            c_Vector3 tan;
            tr->GetItem(j, &tan, 2);
            WriteFile(hf, &tan, sizeof(c_Vector3), &written, 0);
        }
    }

    CloseHandle(hf);
    return 0;
}

// FUNCTION: GAME 0x1003a110
int GAM_1003a110()
{
    char buf[256];
    FILE *f = fopen("dev\\editor\\itemgrps.ini", "r");
    if (!f)
        return 0;

    g_106abb88 = 0;
    int cap = 0;
    int bytes = 0;
    int len;

    while (1) {
        int ch = fgetc(f);
        if (ch == EOF)
            break;
        ungetc(ch, f);

        if (g_106abb88 == cap) {
            cap += 10;
            bytes += 10 * sizeof(s_ED_itemGrp15);
            s_ED_itemGrp15 *arr = (s_ED_itemGrp15 *)HeapAlloc(g_1077774c, 0, bytes);
            if (!arr)
                goto fail;
            for (int k = 0; k < g_106abb88; k++)
                arr[k] = g_106abb8c[k];
            if (g_106abb8c)
                HeapFree(g_1077774c, 0, g_106abb8c);
            g_106abb8c = arr;
        }

        while ((ch = fgetc(f)) == ' ')
            ;
        ungetc(ch, f);

        len = -1;
        do {
            len++;
            buf[len] = (char)fgetc(f);
        } while (buf[len] != ' ');
        buf[len] = 0;

        g_106abb8c[g_106abb88].m_name = (char *)HeapAlloc(g_1077774c, 0, strlen(buf) + 1);
        if (!g_106abb8c[g_106abb88].m_name)
            goto fail;
        strcpy(g_106abb8c[g_106abb88].m_name, buf);

        while ((ch = fgetc(f)) == ' ')
            ;
        ungetc(ch, f);

        len = -1;
        do {
            len++;
            buf[len] = (char)fgetc(f);
        } while (isdigit(buf[len]));
        buf[len] = 0;

        g_106abb8c[g_106abb88].m_count = atoi(buf);
        if ((unsigned int)g_106abb8c[g_106abb88].m_count < 1)
            goto fail;

        g_106abb8c[g_106abb88].m_pairs = (s_ED_itemPair15 *)HeapAlloc(g_1077774c, 0, g_106abb8c[g_106abb88].m_count * sizeof(s_ED_itemPair15));
        if (!g_106abb8c[g_106abb88].m_pairs) {
            if (g_106abb8c[g_106abb88].m_name) {
                HeapFree(g_1077774c, 0, g_106abb8c[g_106abb88].m_name);
                g_106abb8c[g_106abb88].m_name = 0;
            }
fail:
            fclose(f);
            return 0;
        }

        for (int i = 0; i < g_106abb8c[g_106abb88].m_count; i++) {
            while ((ch = fgetc(f)) == ' ')
                ;
            ungetc(ch, f);

            len = -1;
            do {
                len++;
                buf[len] = (char)fgetc(f);
            } while (isdigit(buf[len]));
            buf[len] = 0;
            g_106abb8c[g_106abb88].m_pairs[i].a = atoi(buf);

            while ((ch = fgetc(f)) == ' ')
                ;
            ungetc(ch, f);

            len = -1;
            do {
                len++;
                buf[len] = (char)fgetc(f);
            } while (isdigit(buf[len]));
            buf[len] = 0;
            g_106abb8c[g_106abb88].m_pairs[i].b = atoi(buf);
        }

        while ((ch = fgetc(f)) == ' ')
            ;
        ungetc(ch, f);

        while ((ch = fgetc(f)) == '\n')
            ;
        ungetc(ch, f);

        g_106abb88++;
    }

    fclose(f);
    return 1;
}

static inline c_Vector3 MatMulPt15(const s_GAM_mat44 *m, const c_Vector3 *v)
{
    c_Vector3 r;
    if (!m) {
        r = *v;
        return r;
    }
    float inv = 1.0f / (v->z * m->m[11] + v->y * m->m[7] + v->x * m->m[3] + m->m[15]);
    r.x = (v->z * m->m[8] + v->y * m->m[4] + v->x * m->m[0] + m->m[12]) * inv;
    r.y = (v->z * m->m[9] + v->y * m->m[5] + v->x * m->m[1] + m->m[13]) * inv;
    r.z = (v->z * m->m[10] + v->y * m->m[6] + v->x * m->m[2] + m->m[14]) * inv;
    return r;
}

static __forceinline c_Vector3 Xf15(c_GAM_wnode15 *wn, c_Vector3 p)
{
    wn->GetWorld();
    return ED_TransformPoint(&p, &wn->m_world);
}

static __forceinline c_Vector3 Mm15(const s_GAM_mat44 *m, c_Vector3 v)
{
    c_Vector3 r;
    if (!m) {
        r = v;
        return r;
    }
    float inv = 1.0f / (v.z * m->m[11] + v.y * m->m[7] + v.x * m->m[3] + m->m[15]);
    r.x = (v.z * m->m[8] + v.y * m->m[4] + v.x * m->m[0] + m->m[12]) * inv;
    r.y = (v.z * m->m[9] + v.y * m->m[5] + v.x * m->m[1] + m->m[13]) * inv;
    r.z = (v.z * m->m[10] + v.y * m->m[6] + v.x * m->m[2] + m->m[14]) * inv;
    return r;
}

static __forceinline c_Vector3 Xm15(c_GAM_wnode15 *wn, c_Vector3 p)
{
    wn->GetWorld();
    return Mm15(&wn->m_world, p);
}

// FUNCTION: GAME 0x1009cfd0
void GAM_1009cfd0(s_ED_box15 *box, c_GAM_wnode15 *wn, c_Vector3 *out)
{
    out[0].x = box->minx; out[0].y = box->miny; out[0].z = box->minz;
    out[0] = Xf15(wn, out[0]);

    out[1].x = box->maxx; out[1].y = box->miny; out[1].z = box->minz;
    out[1] = Xf15(wn, out[1]);

    out[2].x = box->maxx; out[2].y = box->maxy; out[2].z = box->minz;
    out[2] = Xf15(wn, out[2]);

    out[3].x = box->minx; out[3].y = box->maxy; out[3].z = box->minz;
    out[3] = Xf15(wn, out[3]);

    out[4].x = box->minx; out[4].y = box->miny; out[4].z = box->maxz;
    out[4] = Xf15(wn, out[4]);

    out[5].x = box->maxx; out[5].y = box->miny; out[5].z = box->maxz;
    out[5] = Xf15(wn, out[5]);

    out[6].x = box->maxx; out[6].y = box->maxy; out[6].z = box->maxz;
    out[6] = Xm15(wn, out[6]);

    out[7].x = box->minx; out[7].y = box->maxy; out[7].z = box->maxz;
    out[7] = Xm15(wn, out[7]);
}

static inline int StartsWithUpper15(const char *s, const char *prefix)
{
    int i = 0;
    while (prefix[i] && s[i]) {
        if (toupper(s[i]) != prefix[i])
            break;
        i++;
    }
    return prefix[i] == 0;
}

// FUNCTION: GAME 0x10064420
BOOL CALLBACK GAM_SceneWiz2Proc66(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    char buf[512];
    _finddata_t fd;

    switch (msg) {
    case WM_DRAWITEM:
        {
            DRAWITEMSTRUCT *dis = (DRAWITEMSTRUCT *)lp;
            if (dis->CtlID == 0x53f)
                COM_DrawImageHDC(dis->hDC, "dev\\editor\\new_scene_wizard2.tga", 0, 0);
        }
        break;
    case WM_INITDIALOG:
        g_10253754 = (s_ED_wiz15 *)lp;
        ShowWindow(GetParent(hwnd), SW_HIDE);
        sprintf(buf, "Levels\\%s\\*.bes", g_10253754->m_dir);
        {
            long h = _findfirst(buf, &fd);
            if (h != -1) {
                do {
                    if (fd.name[0] != '.' && 0 == (fd.attrib & _A_SUBDIR)) {
                        strcpy(buf, fd.name);
                        if (StartsWithUpper15(buf, "TERRAIN_"))
                            SendDlgItemMessageA(hwnd, 0x4b4, LB_ADDSTRING, 0, (LPARAM)fd.name);
                        else if (StartsWithUpper15(buf, "SKY_"))
                            SendDlgItemMessageA(hwnd, 0x4b3, LB_ADDSTRING, 0, (LPARAM)fd.name);
                    }
                } while (_findnext(h, &fd) != -1);
                _findclose(h);
            }
        }
        if (g_10253754->m_terrain[0])
            SendDlgItemMessageA(hwnd, 0x4b4, LB_SELECTSTRING, (WPARAM)-1, (LPARAM)g_10253754->m_terrain);
        if (g_10253754->m_sky[0])
            SendDlgItemMessageA(hwnd, 0x4b3, LB_SELECTSTRING, (WPARAM)-1, (LPARAM)g_10253754->m_sky);
        SetFocus(GetDlgItem(hwnd, 0x4b4));
        break;
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDOK:
            {
                int sel = SendDlgItemMessageA(hwnd, 0x4b4, LB_GETCURSEL, 0, 0);
                if (sel == -1) {
                    MessageBoxA(hwnd, "No terain BES file selected.", "ERROR", MB_ICONERROR);
                    return 0;
                }
                SendDlgItemMessageA(hwnd, 0x4b4, LB_GETTEXT, sel, (LPARAM)g_10253754->m_terrain);

                sel = SendDlgItemMessageA(hwnd, 0x4b3, LB_GETCURSEL, 0, 0);
                if (sel == -1) {
                    MessageBoxA(hwnd, "No sky BES file selected.", "ERROR", MB_ICONERROR);
                    return 0;
                }
                SendDlgItemMessageA(hwnd, 0x4b3, LB_GETTEXT, sel, (LPARAM)g_10253754->m_sky);

                sprintf(buf, "Levels\\%s\\%s.sco", g_10253754->m_dir, g_10253754->m_name);
                FILE *f = fopen(buf, "rb");
                if (f) {
                    fclose(f);
                    sprintf(buf, "File named 'Levels\\%s\\%s.sco' already exists.\n\nOverwite ?", g_10253754->m_dir, g_10253754->m_name);
                    if (MessageBoxA(hwnd, buf, "This is a serious question!", MB_YESNO | MB_ICONQUESTION) == IDNO)
                        return 0;
                }
                EndDialog(hwnd, 1);
                ShowWindow(GetParent(hwnd), SW_SHOW);
            }
            break;
        case IDCANCEL:
            {
                int sel = SendDlgItemMessageA(hwnd, 0x4b4, LB_GETCURSEL, 0, 0);
                if (sel != -1)
                    SendDlgItemMessageA(hwnd, 0x4b4, LB_GETTEXT, sel, (LPARAM)g_10253754->m_terrain);
                sel = SendDlgItemMessageA(hwnd, 0x4b3, LB_GETCURSEL, 0, 0);
                if (sel != -1)
                    SendDlgItemMessageA(hwnd, 0x4b3, LB_GETTEXT, sel, (LPARAM)g_10253754->m_sky);
                EndDialog(hwnd, 0);
                ShowWindow(GetParent(hwnd), SW_SHOW);
            }
            break;
        }
        break;
    }
    return 0;
}

// FUNCTION: GAME 0x10064320
void c_ED_undo::Redo()
{
    if (!m_redoHead)
        return;

    int gid = m_redoHead->m_groupId;
    while (m_redoHead && m_redoHead->m_groupId == gid) {
        if (!m_redoHead)
            COM_message("c_ED_scene::Redo failed 001");
        Exec(m_redoHead);
        if (!m_redoHead) {
            COM_message("c_ED_scene::Redo failed 002");
            return;
        }
        m_undoTail->m_next = m_redoHead;
        m_redoHead->m_prev = m_undoTail;
        m_undoTail = m_redoHead;
        m_redoHead = m_undoTail->m_next;
        m_undoTail->m_next = 0;
    }
    m_flags |= 3;
}
