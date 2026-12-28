// logs.dll: render one skeletal node from the render buffer.
typedef unsigned long ulong;
typedef unsigned int uint;

class c_Vector3 {
public:
    float x, y, z;
};

class c_Matrix {
public:
    float m[16];
};

struct s_sphere {
    c_Vector3 m_pos;
    float m_r;
};

struct s_NOD {
    int _00[2];
    char m_name[64];            // +0x08
    int _48[4];
    ulong m_flags;              // +0x58
    int _5c[3];
    uint m_nChild;              // +0x68
    s_NOD **m_child;            // +0x6c
};

struct c_ske_skelet;

struct s_COM_speech_phase {
    ulong m_0, m_4;
    ulong m_phase0, m_phase1;
    float m_w0, m_w1;
};

struct s_iskePhase {            // 0x1c bytes
    ulong m_phase;
    int _04;
    float m_w;
    int _0c[4];
};

struct s_iskeLod {
    uint m_n;                   // +0x00
    int _04;
    uint m_cur;                 // +0x08
};

class c_ISKE_COL {
public:
    int GetBound(s_sphere *out); // 0x1006ba00
};

class c_ISKE {
public:
    c_ske_skelet *m_skel;       // +0x00
    int _04[15];
    c_ISKE_COL *m_col;          // +0x40
    int _44[21];
    s_iskeLod *m_lod;           // +0x98
    int _9c[2];
    float m_a4;                 // +0xa4
    int m_a8;                   // +0xa8
    int m_ac;                   // +0xac
    int _b0;
    void *m_phaseData;          // +0xb4
    int _b8[41];
    uint m_nPhase;              // +0x15c
    s_iskePhase m_phase[6];     // +0x160
    int _208[3];
    s_NOD *m_nodOnly;           // +0x214
    ulong m_speech0;            // +0x218
    ulong m_speech1;            // +0x21c
    int m_head;                 // +0x220

    void SelectLod(c_Vector3 *eye, float k); // 0x1006a350
    void SelectObjs(); // 0x1006a5d0
    void SetTransformAttObjs(int a); // 0x1006ae10
    void RenderAttObjs(ulong flags, int all); // 0x1006af00
};

struct s_RenderBuffer_nod_iske {
    s_NOD *m_nod;               // +0x00
    c_ISKE *m_iske;             // +0x04
};

class I3D_obj {
public:
    virtual void v0();
    virtual void Set(uint i, int a);                // +0x04
    virtual void Send(uint a, int *b);              // +0x08
    virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6();
    virtual uint Count(int a, int b);               // +0x1c
};

class c_RenDev {
public:
#define V4(n) virtual void v##n##0(); virtual void v##n##1(); virtual void v##n##2(); virtual void v##n##3();
#define V16(n) V4(n##a) V4(n##b) V4(n##c) V4(n##d)
    V16(a) V4(b) V4(c) V4(d)
    virtual c_Vector3 *GetEye();                    // +0x70
    V16(e) V16(f) V16(g)
    virtual void SetMatrices(c_Matrix **m, ulong n); // +0x134
};

struct I3D_CameraProp {
    c_Vector3 m_pos;
};

extern c_RenDev *g_1036f8a0;
extern struct s_REN_VideoOpt g_10fe6d88;
#define g_10fe6d8c (*(int *)((char *)&g_10fe6d88 + 0x4))
#define g_10fe6d90 (*(float *)((char *)&g_10fe6d88 + 0x8))
#define g_10fe6dc0 (*(float *)((char *)&g_10fe6d88 + 0x38))
extern struct I3D_CameraProp g_10ff0a10;
#define g_10ff0a30 (*(float *)((char *)&g_10ff0a10 + 0x20))
extern I3D_CameraProp g_10ff0a10;
extern int g_10ff0a50;
extern c_Vector3 g_10fa69c8[6];
extern float g_10fe6d70[6];
extern void *g_10fa62f8;
extern uint g_10fa6a14;
extern I3D_obj *g_10ff348c[5];

int LOG_100e86b0(s_sphere *s); // 0x100e86b0
void BES_NOD_Set_WorldBsph(s_NOD *n, s_sphere *s); // 0x10017f90
void COM_MSHDEF_XGetSpeechPhase(s_COM_speech_phase *p); // 0x1008f780
ulong COM_MSHDEF_XSetPhase(c_ske_skelet *s, void *data, void *set, ulong phase, float w); // 0x10091e30
void COM_MSHDEF_DeformMeshes(c_ske_skelet *s, ulong flags); // 0x10091ee0
void LOG_10091f70(c_ske_skelet *s, float k); // 0x10091f70
void COM_MSHDEF_ClosePhases(c_ske_skelet *s, ulong flags, void *data); // 0x100922d0
void COM_MSHDEF_SetMatricesPointers(c_ske_skelet *s, c_Matrix **m, ulong *n); // 0x10092320
void REN_RenderNOD(s_NOD *n, ulong mode); // 0x100e6a30
I3D_obj *LOG_100e6be0(s_NOD *n, uint *out); // 0x100e6be0
void LOG_100e6c70(s_NOD *n, int show); // 0x100e6c70
int COM_TXT_strings_same(char *a, char *b); // 0x10138610

static __forceinline int IsHeadName(s_NOD *n)
{
    return COM_TXT_strings_same(n->m_name, "0A_head") || COM_TXT_strings_same(n->m_name, "0B_head") ||
           COM_TXT_strings_same(n->m_name, "0C_head");
}

static __forceinline bool SphereInPlanes(float r, c_Vector3 *pos, void *normals0, float *dists0)
{
    void *normals = normals0;
    float *dists = dists0;
    bool inside;
    __asm {
        fld r
        fchs
        mov eax, pos
        fld dword ptr [eax + 8]
        fld dword ptr [eax + 4]
        fld dword ptr [eax]
        mov ebx, r
        mov ecx, 6
        mov edx, 1
        mov esi, dists
        mov edi, normals
        push eax
    plane:
        fld dword ptr [edi]
        fmul st(0), st(1)
        fld dword ptr [edi + 4]
        fmul st(0), st(3)
        faddp st(1), st(0)
        fld dword ptr [edi + 8]
        fmul st(0), st(4)
        add edi, 12
        faddp st(1), st(0)
        fadd dword ptr [esi]
        fcom st(4)
        add esi, 4
        fstp dword ptr [esp]
        cmp [esp], ebx                  // compares the bits of the two floats
        jge outside
        dec ecx
        jnz plane
        _emit 0x3d                      // cmp eax, imm32: swallows the next instruction
        _emit 0
        _emit 0
    outside:
        mov dl, 0
        fstp dword ptr [esp]
        fstp dword ptr [esp]
        fstp dword ptr [esp]
        fstp dword ptr [esp]
        pop eax
        mov inside, dl
    }
    return inside;
}

// STUB: LOGS 0x100e6cf0 asm frustum test written; registers differ in the C++ part
void REN_Render_Nod_Iske(s_RenderBuffer_nod_iske *buf, ulong mode)
{
    s_sphere s;
    uint out;
    if (buf->m_iske->m_nodOnly) {
        REN_RenderNOD(buf->m_iske->m_nodOnly, 0);
        buf->m_iske->SetTransformAttObjs(1);
        return;
    }
    if (buf->m_iske->m_col) {
        if (g_10fe6d8c)
            buf->m_iske->SelectLod(&g_10ff0a10.m_pos, g_10ff0a30 / (g_10fe6d90 * g_10fe6d90));
        else
            buf->m_iske->m_lod->m_cur = 0;
        c_ISKE *iske = buf->m_iske;
        int visible = 0;
        if (iske->m_lod->m_cur < iske->m_lod->m_n && iske->m_col->GetBound(&s)) {
            g_10ff0a50++;
            visible = SphereInPlanes(s.m_r, &s.m_pos, &g_10fa69c8, (float *)&g_10fe6d70) && LOG_100e86b0(&s);
        }
        if (!visible) {
            buf->m_iske->SetTransformAttObjs(1);
            return;
        }
    } else {
        s.m_pos = *g_1036f8a0->GetEye();
        s.m_r = 2.0f;
    }
    if (mode != 2) {
        BES_NOD_Set_WorldBsph(buf->m_nod, &s);
        buf->m_iske->SelectObjs();
        c_ISKE *iske = buf->m_iske;
        ulong phase = 0;
        if ((!iske->m_lod || !iske->m_lod->m_cur) && iske->m_phaseData) {
            if (iske->m_speech0) {
                s_COM_speech_phase sp;
                sp.m_0 = iske->m_speech0;
                sp.m_4 = iske->m_speech1;
                COM_MSHDEF_XGetSpeechPhase(&sp);
                ulong a = COM_MSHDEF_XSetPhase(buf->m_iske->m_skel, buf->m_iske->m_phaseData, g_10fa62f8,
                    sp.m_phase0, sp.m_w0);
                ulong b = COM_MSHDEF_XSetPhase(buf->m_iske->m_skel, buf->m_iske->m_phaseData, g_10fa62f8,
                    sp.m_phase1, sp.m_w1);
                phase = a | b;
            } else {
                for (uint i = 0; i < buf->m_iske->m_nPhase; i++)
                    phase |= COM_MSHDEF_XSetPhase(buf->m_iske->m_skel, buf->m_iske->m_phaseData, g_10fa62f8,
                        buf->m_iske->m_phase[i].m_phase, buf->m_iske->m_phase[i].m_w);
            }
        }
        if (buf->m_iske->m_head) {
            s_NOD *n = buf->m_nod;
            if (IsHeadName(n))
                n->m_flags |= 0x8000;
            for (uint i = 0; i < n->m_nChild; i++)
                LOG_100e6c70(n->m_child[i], 0);
        }
        COM_MSHDEF_DeformMeshes(buf->m_iske->m_skel, 1);
        if (phase)
            COM_MSHDEF_ClosePhases(buf->m_iske->m_skel, phase, buf->m_iske->m_phaseData);
        iske = buf->m_iske;
        float w = iske->m_a4;
        if (w > 0.01f && (!iske->m_lod || !iske->m_lod->m_cur))
            LOG_10091f70(iske->m_skel, w);
        if (buf->m_iske->m_a8) {
            I3D_obj *o = LOG_100e6be0(buf->m_nod, &out);
            if (o)
                o->Send(out, &buf->m_iske->m_ac);
        }
        ulong nMat = 0x100;
        c_Matrix *mats[256];
        COM_MSHDEF_SetMatricesPointers(buf->m_iske->m_skel, mats, &nMat);
        if (nMat)
            g_1036f8a0->SetMatrices(mats, nMat);
        REN_RenderNOD(buf->m_nod, 0);
        BES_NOD_Set_WorldBsph(buf->m_nod, 0);
        if (buf->m_iske->m_head) {
            s_NOD *n = buf->m_nod;
            if (IsHeadName(n))
                n->m_flags &= ~0x8000;
            for (uint i = 0; i < n->m_nChild; i++)
                LOG_100e6c70(n->m_child[i], 1);
        }
    }
    g_10fe6dc0 = g_10fe6d90 * g_10fe6d90;
    buf->m_iske->RenderAttObjs(mode, buf->m_iske->m_head);
    for (uint k = 0; k < g_10fa6a14; k++) {
        I3D_obj *o = g_10ff348c[k];
        uint n = o->Count(0, 1);
        for (uint i = 0; i < n; i++)
            o->Set(i, 0);
    }
    g_10fa6a14 = 0;
    g_10fe6dc0 = 1.0f;
}
