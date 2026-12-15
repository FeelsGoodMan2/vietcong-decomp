// pd3d8.dll - the Direct3D 8 I3D driver ("I3D_Driver", sources pd8_*.cpp).
//
// The driver object itself is tiny; nearly all state lives in globals. Virtual
// methods are named by vtable slot (VfNNN) until a log string or the pdcs.dll
// equivalent gives the real name. Bodies folded by the linker (/OPT:ICF) are
// defined once, under the lowest slot that uses them.
#ifndef PD3D8_DRIVER_H
#define PD3D8_DRIVER_H

#include <windows.h>
#include "dx8.h"

// logs.dll
struct gt3;
// SIZE 0x1c (going by the stack frame of PD8_list::Init)
struct st3box {
    float min[3];
    float max[3];
    unsigned long _18;
};
__declspec(dllimport) gt3 *gt3create(st3box *box);
__declspec(dllimport) unsigned int gt3newtable(gt3 *t, float a, float b, float c);
__declspec(dllimport) gt3 *gt3delete(gt3 *t);
__declspec(dllimport) void LG(unsigned long level, char *fmt, ...);
__declspec(dllimport) void COM_WPOS_Get(unsigned long id, RECT *rect, unsigned long *flags);

// SIZE 0x38
struct I3D_state {
    unsigned long m_data[14];
};

// Material, same layout as in pdcs.dll (only the fields used so far).
struct I3D_material {
    unsigned char _00[0x08];
    char m_name[0x20];              // +0x08
    char *m_maps[5];                // +0x28
    unsigned char _3c[0x38];
    int m_refs;                     // +0x74

    void Release();                 // 0x1001a340
};

// Texture memory statistics (Vf110/Vf111).
struct PD8_texStats {
    int m_count;                    // +0x00
    unsigned int m_pixels;          // +0x04
    unsigned int m_bytes;           // +0x08
    int m_lmCount;                  // +0x0c
    unsigned int m_lmPixels;        // +0x10
    unsigned int m_lmBytes;         // +0x14
};

// Animated texture (IFL): frame list (only the fields used so far).
struct PD8_texAnim {
    int m_cur;                      // +0x00
    int m_count;                    // +0x04
    int *m_frames;                  // +0x08
    float *m_durations;             // +0x0c
    float m_time;                   // +0x10

    void Release();                 // 0x1001a570
};

// Texture slot of g_mtex (only the fields used so far).
struct PD8_texture {
    PD8_texAnim *m_anim;            // +0x00
    IDirect3DBaseTexture8 *m_04;    // +0x04
    IDirect3DTexture8 *m_08;        // +0x08
    void *m_0c;                     // +0x0c
    char *m_name;                   // +0x10
    void *m_lightmap;               // +0x14
    int m_width;                    // +0x18
    int m_height;                   // +0x1c
    unsigned long m_flags;          // +0x20
    int m_refs;                     // +0x24
    unsigned int m_bpp;             // +0x28
    int m_2c;                       // +0x2c, number of mip levels
    D3DFORMAT m_format;             // +0x30
    unsigned int m_firstLevel;      // +0x34
    unsigned char m_38;             // +0x38
    unsigned char _39[7];
    int m_40;                       // +0x40
};

// SIZE 0x18
struct PD8_fontChar {
    unsigned char _00[0x10];
    float m_width;                  // +0x10
    unsigned long _14;
};

// Bitmap font: glyphs indexed by character code (only the fields used so far).
struct PD8_font {
    PD8_fontChar m_chars[256];
};

// Fog settings (Vf081/Vf082).
struct PD8_fog {
    DWORD m_color;                  // +0x00
    float m_start;                  // +0x04
    float m_end;                    // +0x08
};

// Adapter description returned by Vf149.
struct PD8_adapterInfo {
    const char *m_name;             // +0x00
    int m_04;                       // +0x04
};

// SIZE 0x14
struct PD8_sprite {
    void *m_data;                   // +0x00
    unsigned long _04;
    IDirect3DBaseTexture8 *m_tex;   // +0x08
    unsigned long _0c;
    unsigned long _10;
};

inline DWORD F2DW(float f) { return *(DWORD *)&f; }

// SIZE 0x34
// Display mode of an enumerated adapter (only the fields used so far).
struct PD8_mode {
    int m_width;                    // +0x00
    int m_height;                   // +0x04
    unsigned long _08;
    int m_depth;                    // +0x0c
    D3DFORMAT m_format;             // +0x10
    unsigned long _14;
    UINT m_refresh[7];              // +0x18
};

// Enumerated device: adapter ordinal and per-adapter mode lists.
struct PD8_devInfo {
    unsigned char _00[0x204];
    UINT *m_adapter;                // +0x204
    unsigned int m_numModes;        // +0x208
    PD8_mode *m_modes[1];           // +0x20c
};

// Device list freed by Vf006.
struct PD8_devList {
    unsigned int m_count;           // +0x00
    PD8_devInfo *m_items[1];        // +0x04
};

// SIZE 0x24
// One pass of a shader: material, a state block per technique, stage count.
struct PD8_shPass {
    void *m_material;               // +0x00
    unsigned long m_stateBlocks[3]; // +0x04
    unsigned int m_numStages;       // +0x10
    unsigned char _14[0x10];
};

struct PD8_shader {
    unsigned int m_numPasses;       // +0x00
    PD8_shPass *m_passes;           // +0x04
};

// Render state built by PD8_BuildStageState (only its size is known so far).
struct PD8_stageState {
    unsigned char _00[0x44];
};

// Entry of the texture reference list after g_mtex.
struct PD8_texRef {
    int m_tex;                      // +0x00
    int m_04;                       // +0x04
};

// Texture reference list (constructed and destroyed by static initialisers).
class PD8_texRefList {
public:
    PD8_texRefList() { m_count = 0; }
    ~PD8_texRefList() { m_count = 0; }
    int Find(const char *name);     // 0x10015fc0

    int m_count;                    // +0x00
    PD8_texRef m_refs[1];           // +0x04
};

// Settings the driver was initialised with (PD8_init_info).
struct PD8_initInfo {
    PD8_devInfo *m_dev;             // +0x00
    int m_adapter;                  // +0x04
    int m_mode;                     // +0x08
    int m_refresh;                  // +0x0c
    int m_extraHeight;              // +0x10, added to the window height
    int m_fullscreen;               // +0x14
    int m_tripleBuffer;             // +0x18
    int m_texStats;                 // +0x1c
    char m_className[0x64];         // +0x20, also the window title
    HICON m_icon;                   // +0x84
    HINSTANCE m_hinst;              // +0x88
    WNDPROC m_wndProc;              // +0x8c
};

// SIZE 0x44
// Entry of the FONT section in ini\fonts.ini.
struct PD8_fontEntry {
    unsigned char _00[0x40];
    int m_40;                       // +0x40
};

// SIZE 0x1c
// Pre-transformed vertex (D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1).
struct PD8_tlVertex {
    float x, y, z, rhw;
    DWORD color;
    float u, v;
};

struct PD8_rgb {
    BYTE r, g, b;
};

// Font description passed to Vf067.
struct PD8_fontDesc {
    char *m_name;                   // +0x00
    int m_04;                       // +0x04
    int m_count;                    // +0x08
    void *m_data;                   // +0x0c, m_count entries of 8 bytes
};

// Scene graph pieces walked by Vf197 (only the fields used so far).
struct PD8_node;

struct PD8_child {
    PD8_child *m_next;              // +0x00
    unsigned char _04[0x78];
    int m_type;                     // +0x7c
    PD8_node *m_80;                 // +0x80
};

struct PD8_visual {
    PD8_child *m_first;             // +0x00
    unsigned char _04[0x54];
    unsigned long m_flags;          // +0x58
};

struct PD8_holder {
    unsigned char _00[0x1c];
    void **m_1c;                    // +0x1c
};

struct PD8_node {
    void *m_00;                     // +0x00
    unsigned long _04;
    PD8_visual *m_visual;           // +0x08
    unsigned char _0c[0x08];
    int m_14;                       // +0x14
    unsigned char _18[0x24];
    void **m_3c;                    // +0x3c
    unsigned long _40;
    PD8_holder *m_44;               // +0x44
};

// Mesh description passed to Vf091 (only the fields used so far).
struct I3D_meshDesc {
    unsigned int m_numParts;        // +0x00
};

// Texture database (TEXdb in pdcs.dll).
struct PD8_texdb {
    void Close();                   // 0x1001c230
    int Open(const char *name);     // 0x1001c330
};

// SIZE 0xc
struct S_vector {
    float x, y, z;
};

// Camera parameters read by Vf031 (only the fields used so far).
struct PD8_camera {
    S_vector m_pos;                 // +0x00
    float m_fov;                    // +0x0c
    float m_near;                   // +0x10
    float m_far;                    // +0x14
    float m_aspect;                 // +0x18
    unsigned long _1c[2];
    S_vector m_dir;                 // +0x24
    S_vector m_up;                  // +0x30
};

// Parameters block referenced by PD8_item::m_params (only the fields used so far).
struct PD8_itemParams {
    float m_00;                     // +0x00
    float m_04;                     // +0x04
    float m_08;                     // +0x08
    float m_0c;                     // +0x0c
    unsigned char _10[0x08];
    float m_18;                     // +0x18
    float m_1c;                     // +0x1c
    unsigned long m_flags;          // +0x20
    unsigned long _24;
    S_vector m_28;                  // +0x28
    S_vector m_34;                  // +0x34

    float GetNear() const { return m_18; }
    float GetFar() const { return m_1c; }
    float GetRange() const { return m_0c; }
    void SetRange(float v) { m_0c = v; m_flags |= 4; }
    void SetNear(float v) { m_18 = v; m_flags |= 4; }
    void SetFar(float v) { m_1c = v; m_flags |= 4; }
};

// Item of g_list, linked to its I3D_obj (I3D_obj::m_item).
// SIZE 0x9c
struct PD8_item {
    int m_id;                       // +0x00
    unsigned char _04[0x78];
    unsigned long m_flags;          // +0x7c
    unsigned char _80[0x08];
    PD8_itemParams *m_params;       // +0x88
    int m_8c;                       // +0x8c
    struct PD8_link *m_keys;        // +0x90
    PD8_item *m_next;               // +0x94
    PD8_item *m_prev;               // +0x98

    int Vf10001850(int a);          // 0x10001850
};

// Singly linked list node used by the iteration methods (Vf197/Vf198).
struct PD8_link {
    void *m_item;                   // +0x00
    PD8_link *m_next;               // +0x04
};

// Vertex buffer with its locked data pointer.
struct PD8_vb {
    BYTE *m_data;                   // +0x00
    IDirect3DVertexBuffer8 *m_vb;   // +0x04
    unsigned long m_size;           // +0x08
};

// Reference counted object passed to Vf092 (only the fields used so far).
struct PD8_refObj {
    unsigned char _00[0x0c];
    int m_0c;                       // +0x0c, reference count
    unsigned int m_10;              // +0x10

    int Release(int a);             // 0x1000fdd0
};

// VTABLE: PD3D8 0x1002b6a0
// SIZE 0x48
class I3D_obj {
public:
    virtual void Vf000();
    virtual void Vf001(int a, int b);
    virtual void Vf002(int a, int b);
    virtual void Vf003(int a, int b);
    virtual void Vf004(int a, int b, int c);
    virtual void Vf005(int a);
    virtual void Vf006(int a);
    virtual void Vf007(int a, int b);
    virtual void Vf008(int a);
    virtual void Vf009(int a);
    virtual int Vf010(int a, int b, int c, int d, int e, int f, int g);
    virtual void Vf011(int a, int b);
    virtual void Vf012(int a, int b);
    virtual void Vf013(int a, int b);
    virtual void Vf014(int a, int b, int c);

    unsigned char _04[0x18];
    void *m_1c;                     // +0x1c
    unsigned long m_flags;          // +0x20
    unsigned char _24[0x1c];
    PD8_item *m_item;               // +0x40
    unsigned long _44;
};

// Two linked lists of 0x9c-byte items, a global singleton (g_list).
class PD8_list {
public:
    int Add(int id, I3D_obj *obj);                  // 0x10001b80
    void *Insert(I3D_obj *obj);                     // 0x10001c50
    int Remove(int id);                             // 0x10002500
    int Vf10002640(int a);                          // 0x10002640
    int Vf10002990();                               // 0x10002990
    int Vf10002a20();                               // 0x10002a20
    int Vf100031a0(int a, int b, int c);            // 0x100031a0
    void Init();                                    // 0x10001970
    void Clear();                                   // 0x100033d0

    void *m_first;                  // +0x00
    void *m_second;                 // +0x04
    int m_capacity;                 // +0x08
    int m_0c;                       // +0x0c
    int m_10;                       // +0x10
    DWORD *m_14;                    // +0x14
    BYTE m_18;                      // +0x18
    BYTE m_19;                      // +0x19
    gt3 *m_lodTable0;               // +0x1c
    gt3 *m_lodTable1;               // +0x20
    D3DLIGHT8 m_light;              // +0x24
    int m_8c;                       // +0x8c
    D3DMATERIAL8 m_material;        // +0x90
    D3DCOLOR m_ambient;             // +0xd4
};

// VTABLE: PD3D8 0x1002b35c
// SIZE 0x10
class I3D_Driver {
public:
    I3D_Driver() { m_004 = 0; }

    virtual int Vf000(int a, int b);
    virtual int Init(PD8_initInfo *info);
    virtual int Vf002();
    virtual int Release();
    virtual int Vf004();
    virtual int Vf005();
    virtual int Vf006(PD8_devList *list, int freeList);
    virtual int BeginScene();
    virtual int EndScene();
    virtual int Vf009(DWORD x, DWORD y, DWORD w, DWORD h, float minZ, float maxZ);
    virtual int Vf010(LONG x1, LONG y1, LONG x2, LONG y2, DWORD flags, DWORD color, float z);
    virtual void Vf011(const I3D_state *state);
    virtual void Vf012(I3D_state *state);
    virtual const char *GetDriverName();
    virtual int Reset();
    virtual unsigned int Vf015();
    virtual unsigned int Vf016();
    virtual void Vf017(int a, int b);
    virtual void Vf018();
    virtual void SetTitle(const char *text);
    virtual void Vf020();
    virtual int Vf021(int *out);
    virtual int Vf022();
    virtual void Vf023();
    virtual HWND GetHwnd();
    virtual HINSTANCE GetHinstance();
    virtual void *Vf026();
    virtual void Vf027(int a);
    virtual void *Vf028();
    virtual int Vf029(float v);
    virtual float Vf030();
    virtual void Vf031(const PD8_camera *cam, S_vector *pos, S_vector *dir, S_vector *up, float *x, float *y, float *zn, float *zf);
    virtual int Vf032();
    virtual void Vf033(float *x, float *y, float *w, float *h);
    virtual void Vf034(int v);
    virtual int Vf035();
    virtual void Vf036(int v);
    virtual int Vf037();
    virtual int Vf038();
    virtual void Vf039(WORD gamma);
    virtual int Vf040();
    virtual void Vf041(int a, int b, int c);
    virtual void Vf042();
    virtual void Vf043(int a);
    virtual void Vf044(int a);
    virtual void Vf045();
    virtual void MATLIST_CheckRelease();
    virtual void Vf047(I3D_material *mat);
    virtual void Vf048(I3D_material *mat);
    virtual void Vf049(void (*callback)(const char *path));
    virtual void Vf050(const void *verts, int primCount, DWORD fvf, int primType, int tex, int f, int g, int h);
    virtual int Vf051();
    virtual void Vf052();
    virtual void Vf053();
    virtual void Vf054(int a);
    virtual void Vf055(int a);
    virtual void Vf056(int a);
    virtual void I3D_InitFonts();
    virtual void Vf058(int all);
    virtual int Vf059(int i);
    virtual float FntGetWidth(int fnt, float scale, const char *text);
    virtual int FntGetIndexToWidth(int fnt, float scale, float width, const char *text);
    virtual void Vf062(int a, int b, int c, int d, int e, int f, int g);
    virtual void Vf063();
    virtual float FntGetWidthW(int fnt, float scale, const unsigned short *text);
    virtual int FntGetIndexToWidthW(int fnt, float scale, float width, const unsigned short *text);
    virtual void Vf066(int a, int b, int c, int d, int e, int f, int g);
    virtual int Vf067(const PD8_fontDesc *desc);
    virtual void Vf068(const PD8_fontDesc *desc);
    virtual void Vf069(int mode);
    virtual void Vf070(int mode);
    virtual void Vf071(unsigned long v);
    virtual int Vf072();
    virtual void Vf073(unsigned long stage, unsigned long mode);
    virtual void Vf074(int on);
    virtual void Vf075(int stage, int tex);
    virtual void Vf076(const D3DMATRIX *m);
    virtual void Vf077(const D3DMATRIX **m, int count);
    virtual void Vf078(unsigned long v);
    virtual unsigned long Vf079();
    virtual void Vf080(unsigned long v);
    virtual void Vf081(const PD8_fog *fog);
    virtual void Vf082(PD8_fog *out);
    virtual unsigned long Vf083();
    virtual void Vf084(int v);
    virtual int Vf085();
    virtual void Vf086(int v);
    virtual int Vf087();
    virtual void Vf088(unsigned long v);
    virtual unsigned long Vf089();
    virtual I3D_obj *Vf090();
    virtual void Vf091(const I3D_meshDesc *desc, I3D_obj *obj, int c);
    virtual void Vf092(PD8_refObj *obj, int *out, int c);
    virtual int Vf093(PD8_refObj *obj, int a);
    virtual void Vf094(int v);
    virtual void Vf095(int a);
    virtual void Vf096();
    virtual int Vf097();
    virtual void Vf098(int a);
    virtual int Vf099(const char *name, char *path);
    virtual void Vf100(int a, int b, int c, int d);
    virtual int Vf101(const char *path, int b, int c);
    virtual int Vf102(const char *name, int b);
    virtual void TEX_Release(int tex);
    virtual void Vf104(int tex);
    virtual int Vf105(int tex, int *w, int *h);
    virtual void Vf106(int a, int b);
    virtual void Vf107(float dt);
    virtual int Vf108(const char *name);
    virtual int Vf109();
    virtual PD8_texStats *Vf110();
    virtual void Vf111();
    virtual void Vf112(int a, int b, int c, int d);
    virtual void Vf113();
    virtual void TEX_SetLevelDirectory(const char *dir);
    virtual void TEX_SetSubLevelDirectory(const char *dir);
    virtual int Vf116(int tex);
    virtual void Vf117(int tex);
    virtual void Vf118(int tex);
    virtual void Vf119();
    virtual void Vf120();
    virtual void Vf121();
    virtual int Vf122();
    virtual void Vf123(int v);
    virtual int Vf124();
    virtual void Vf125(float rate, int b);
    virtual void Vf126(int a, int b, int c);
    virtual int Vf127(const char *name);
    virtual void Vf128();
    virtual int Vf129(const char *name, char *path);
    virtual void Vf130(DWORD stage, BYTE flags);
    virtual int Vf131();
    virtual const char *Vf132(int tex);
    virtual char *Vf133(int tex);
    virtual DWORD Vf134();
    virtual void Vf135();
    virtual void Vf136();
    virtual int Vf137();
    virtual void Vf138(int a, int b, int c, int d, int e);
    virtual void Vf139(int a, int b, int c, int d, int e, int f);
    virtual void Vf140(int a, int b, int c);
    virtual void Vf141(int a, int b, int c, int d, int e);
    virtual void SaveScr();
    virtual void Vf143();
    virtual void Vf144();
    virtual void Vf145();
    virtual void Vf146(char *buf, unsigned int size);
    virtual int Vf147(const char *name);
    virtual void Vf148(int color);
    virtual void Vf149(PD8_adapterInfo *out);
    virtual PD8_vb *Vf150(UINT size, int flags);
    virtual void Vf151(PD8_vb *vb, const BYTE *src, UINT count, UINT size, UINT srcStride);
    virtual BYTE *Vf152(PD8_vb *vb, UINT offset, UINT size, int d);
    virtual BYTE *Vf153(PD8_vb *vb);
    virtual void Vf154(PD8_vb *vb);
    virtual void Vf155(PD8_vb *vb);
    virtual IDirect3DIndexBuffer8 *Vf156(UINT length, int b, int flags);
    virtual BYTE *Vf157(IDirect3DIndexBuffer8 *ib, UINT offset, UINT size, int d);
    virtual void Vf158(IDirect3DIndexBuffer8 *ib);
    virtual void Vf159(IUnknown *obj);
    virtual void Vf160(int a, int b);
    virtual void VSH_Release(int vsh);
    virtual void Vf162(const unsigned long *v);
    virtual void Vf163(int a, int b);
    virtual void Vf164(unsigned long token);
    virtual void Vf165(unsigned long token);
    virtual int SH_Validate(const PD8_shader *sh, const int *textures);
    virtual void Vf167(int a, int b);
    virtual void SH_UnregisterBasics(int a, int b);
    virtual void Vf169(int a);
    virtual int Vf170(int a, int b);
    virtual int Vf171(int a);
    virtual int Vf172();
    virtual int Vf173();
    virtual void Vf174();
    virtual void *Vf175(I3D_obj *obj);
    virtual int Vf176(PD8_item *item, float a, float b, float c);
    virtual int Vf177(PD8_item *item, float *a, float *b, float *c);
    virtual int Vf178(PD8_item *item, float a, float b);
    virtual int Vf179(PD8_item *item, float *a, float *b);
    virtual int Vf180(PD8_item *item, const S_vector *v, float f, const S_vector *v2);
    virtual int Vf181(PD8_item *item, const S_vector *v);
    virtual int Vf182(PD8_item *item, S_vector *v, float *f, S_vector *v2);
    virtual int Vf183(int a);
    virtual int Vf184(PD8_itemParams **params, char *ids, int max);
    virtual PD8_itemParams *Vf185(int id);
    virtual int Vf186(int a, int b, int c);
    virtual void Vf187(I3D_obj *obj, int key);
    virtual int Vf188(I3D_obj *obj, int b);
    virtual void Vf189(I3D_obj *obj, int on);
    virtual int Vf190(I3D_obj *obj);
    virtual int Vf191(I3D_obj *obj);
    virtual void Vf192(I3D_obj *obj, int v);
    virtual void Vf193(I3D_obj *obj, int on);
    virtual unsigned long Vf194(I3D_obj *obj);
    virtual void Vf195(int *first, int *second);
    virtual void Vf196(int a, int b);
    virtual void Vf197(PD8_node *node, void **a, void **b);
    virtual void Vf198(int a, void **item, PD8_link **link);
    virtual int Vf199(const void *a, const void *b, unsigned int count);
    virtual HBITMAP BB_GetContentImage(int w, int h);
    virtual HBITMAP Vf201();
    virtual void Vf202(int a);
    virtual int BB_StoreContentImage(int w, int h, BYTE *out);
    virtual int BB_GetPixelColorRGB(unsigned int x, unsigned int y, BYTE *rgb);

    int m_004;                      // +0x04
    unsigned long _008;
    int m_texStats;                 // +0x0c
};

// Helpers defined in other source files.
void *PD8_BuildMesh(const I3D_meshDesc *desc, int c, I3D_obj *obj);   // 0x1000b1e0
int TEX_FindFile(const char *name, char *path);                       // 0x10018110
int PD8_InitFont(int index, PD8_fontEntry *entry, int c);             // 0x1000a070
void PD8_ClearList();                                                 // 0x100039e0
void PD8_InitList();                                                  // 0x100039d0
int PD8_InitWindow(PD8_initInfo *info);                               // 0x100049e0
int PD8_Init_D3D(PD8_initInfo *info);                                 // 0x10004c50
void PD8_LogCaps();                                                   // 0x10006a70
bool PD8_SetDefaultStates();                                          // 0x100156c0
void PD8_BuildStageState(int a, PD8_stageState *st, void *mat, int d, int e); // 0x10015b90
void PD8_SetStageOps(int stage, int b);                               // 0x10015a90
void PD8_Nop();                                                       // 0x100039f0
void PD8_ReleaseShaders();                                            // 0x10012800
HRESULT PD8_GetVidMem(DWORD *total, DWORD *avail);                    // 0x1001c840
void PD8_TexPrepare();                                                // 0x1001aca0
void PD8_GenerateLightmap(void *lightmap, int tex);                   // 0x10019580

// logs.dll
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_INFW_Create();
__declspec(dllimport) void COM_INFW_Release();
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long slot, unsigned long value);
__declspec(dllimport) void *INI_read_file(const char *file, char *section, const char *format, unsigned long *count, int flags);
__declspec(dllimport) void INI_release(void *data);
__declspec(dllimport) void COM_LDR_IncRefCount();
__declspec(dllimport) void COM_LDR_DecRefCount();
__declspec(dllimport) void COM_LDR_UpdPerc(float perc);
__declspec(dllimport) void COM_LDR_DoRender(int b);
__declspec(dllimport) void OSI_Set(char *fmt, ...);

extern IDirect3DDevice8 *g_d3dDevice;
extern I3D_Driver *g_driver;
extern HWND g_hwnd;
extern HANDLE g_heap;

#endif
