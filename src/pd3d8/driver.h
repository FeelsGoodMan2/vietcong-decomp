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
    union {
        unsigned long _18;
        float vol;
    };
};
__declspec(dllimport) gt3 *gt3create(st3box *box);
__declspec(dllimport) unsigned int gt3newtable(gt3 *t, float a, float b, float c);
__declspec(dllimport) gt3 *gt3delete(gt3 *t);
__declspec(dllimport) unsigned int gt3insert(gt3 *t, st3box *box, void *item);
__declspec(dllimport) unsigned int gt3remove(gt3 *t, st3box *box, void *item);
__declspec(dllimport) unsigned int gt3search(gt3 *t, st3box *box, void **out, unsigned int max);

struct s_lig_scene_lighting {
    float amb_r, amb_g, amb_b;      // +0x00
    float dir_x, dir_y, dir_z;      // +0x0c
    float dif_r, dif_g, dif_b;      // +0x18
};
__declspec(dllimport) s_lig_scene_lighting *COM_REN_GetSceneLighting();
__declspec(dllimport) void LG(unsigned long level, char *fmt, ...);
__declspec(dllimport) void COM_WPOS_Get(unsigned long id, RECT *rect, unsigned long *flags);

// SIZE 0x38
struct I3D_state {
    unsigned long m_data[14];
};

// Material, same layout as in pdcs.dll (SIZE 0x78).
struct I3D_material {
    unsigned long m_00;             // +0x00
    unsigned long m_04;             // +0x04
    char m_name[0x20];              // +0x08
    char *m_maps[5];                // +0x28
    unsigned long m_3c;             // +0x3c
    int m_tex;                      // +0x40
    unsigned long m_44;             // +0x44
    unsigned long m_48;             // +0x48
    unsigned long m_4c;             // +0x4c
    unsigned long m_50;             // +0x50
    unsigned long m_54;             // +0x54
    unsigned long m_58;             // +0x58
    unsigned long m_5c;             // +0x5c
    unsigned long m_60;             // +0x60
    unsigned long m_64;             // +0x64
    unsigned long m_68;             // +0x68
    unsigned long m_6c;             // +0x6c
    unsigned char m_70;             // +0x70
    unsigned char m_71;             // +0x71
    unsigned char _72[2];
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
    unsigned char _39[3];
    unsigned long m_3c;             // +0x3c
    int m_40;                       // +0x40
};

// SIZE 0x18
struct PD8_fontChar {
    float m_u0;                     // +0x00
    float m_v0;                     // +0x04
    float m_u1;                     // +0x08
    float m_v1;                     // +0x0c
    float m_width;                  // +0x10
    float m_height;                 // +0x14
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
struct PD8_modeDepth {
    UINT m_bpp;                     // +0x00
    D3DFORMAT m_format;             // +0x04
    UINT m_numRefreshes;            // +0x08
    UINT m_refreshes[10];           // +0x0c
};

// SIZE 0xdc (allocated in Vf000)
struct PD8_modeFull {
    UINT m_width;                   // +0x00
    UINT m_height;                  // +0x04
    UINT m_numDepths;               // +0x08
    PD8_modeDepth m_depths[4];      // +0x0c
};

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
    unsigned int m_08;              // +0x08
};

// Render state built by PD8_BuildStageState (SIZE 0x44).
struct PD8_stageState {
    int m_tex[4];                   // +0x00
    unsigned long m_mode[4];        // +0x10
    unsigned char m_hasUv[4];       // +0x20
    float m_uv[4][2];               // +0x24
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
    int Insert(int texId);          // 0x10016120

    int m_count;                    // +0x00
    PD8_texRef m_refs[2500];         // +0x04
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

// Mesh part inside I3D_meshDesc (SIZE 0x1c).
struct PD8_meshPart {
    I3D_material *m_mat;            // +0x00
    unsigned int m_numVerts;        // +0x04
    unsigned long m_fvf;            // +0x08
    unsigned int m_stride;          // +0x0c
    unsigned int m_numFaces;        // +0x10
    const BYTE *m_verts;            // +0x14
    const DWORD *m_indices;         // +0x18
};

// Mesh description passed to Vf091 (only the fields used so far).
struct I3D_meshDesc {
    unsigned int m_numParts;        // +0x00
    unsigned long _04;
    unsigned long _08;
    PD8_meshPart *m_parts;          // +0x0c
};

// Texture database (TEXdb / TEXdir / TEXentry in pdcs.dll).
struct PD8_texentry {
    char *name;                     // +0x00
    int m_04;                       // +0x04
    int m_08;                       // +0x08
    int m_0c;                       // +0x0c
};

struct _iobuf;

struct PD8_texdir {
    void AddEntry(const char *path, int level, int sublevel);   // 0x1001b8a0
    void Write(struct _iobuf *fp);                              // 0x1001b9c0
    void Read(void *file);                                      // 0x1001baa0

    const char *FindEntry(int level, int sublevel, int variant) const
    {
        for (unsigned int i = 0; i < m_numEntries; i++) {
            if (m_entries[i].m_04 == level && m_entries[i].m_08 == sublevel && m_entries[i].m_0c == variant)
                return m_entries[i].name;
        }
        return NULL;
    }

    char *m_name;                   // +0x00
    int m_nameLen;                  // +0x04
    unsigned int m_numEntries;      // +0x08
    PD8_texentry *m_entries;        // +0x0c
};

struct PD8_texdb {
    int AddName(const char *name, int insert);                  // 0x1001bb90
    PD8_texdir *FindDir(const char *name, int *pos);            // 0x1001bdb0
    void AddFile(const char *path, int level, int sublevel);    // 0x1001bef0
    void AddPath(const char *path);                             // 0x1001c070
    void Close();                                               // 0x1001c230
    int Open(const char *name);                                 // 0x1001c330
    void Save(const char *name);                                // 0x1001c470

    unsigned int m_numDirs;         // +0x000
    unsigned int m_maxDirs;         // +0x004
    PD8_texdir *m_dirs;             // +0x008
    unsigned int m_numNames;        // +0x00c
    char *m_names[0x200];           // +0x010
    int m_nameLens[0x200];          // +0x810
};

// SIZE 0xc
struct S_vector {
    float x, y, z;

    S_vector operator-(S_vector v) const;           // 0x10008120
    float Dot(S_vector v) const;                    // 0x100083a0
    S_vector Cross(S_vector v) const;               // 0x100083c0
    void Normalize();                               // 0x10008420
};

struct PD8_prs {
    float px, py, pz;               // +0x00
    float rx, ry, rz;               // +0x0c
    float sx, sy, sz;               // +0x18
};

// Frame / transform node (only the fields used so far).
struct PD8_frame {
    PD8_frame *m_parent;            // +0x00
    unsigned int m_numDeps;         // +0x04
    unsigned long **m_deps;         // +0x08
    D3DMATRIX m_worldMat;           // +0x0c
    S_vector m_worldScale;          // +0x4c
    float m_maxScale;               // +0x58
    PD8_prs *m_prs;                 // +0x5c
    unsigned long _60;
    unsigned long m_flags;          // +0x64
    D3DMATRIX *m_localMat;          // +0x68

    D3DMATRIX UpdateMatrix();                       // 0x10003e00
    int HasFlag4();                                 // 0x100041e0
    int HasFlag8();                                 // 0x10011ea0
    void UpdateScale(S_vector *out);                // 0x10011ec0
};

struct PD8_fmtInfo {
    unsigned char rLoss;            // +0x00
    unsigned char rShift;           // +0x01
    unsigned char gLoss;            // +0x02
    unsigned char gShift;           // +0x03
    unsigned char bLoss;            // +0x04
    unsigned char bShift;           // +0x05
    unsigned char aLoss;            // +0x06
    unsigned char aShift;           // +0x07
    unsigned char bpp;              // +0x08
};

// SIZE 0x68
struct PD8_meshBlock {
    I3D_material *m_mat;            // +0x00
    unsigned long _04;
    unsigned int m_08;              // +0x08
    unsigned int m_0c;              // +0x0c
    int *m_10;                      // +0x10
    S_vector m_spherePos;           // +0x14
    float m_sphereRad;              // +0x20
    unsigned int m_vbStride;        // +0x24
    unsigned int m_28;              // +0x28
    unsigned int m_2c;              // +0x2c
    unsigned int m_posOff;          // +0x30
    unsigned int m_34;              // +0x34
    unsigned int m_normOff;         // +0x38
    unsigned int m_3c;              // +0x3c
    unsigned int m_40;              // +0x40
    S_vector *m_44;                 // +0x44
    unsigned long *m_48;            // +0x48
    S_vector *m_4c;                 // +0x4c
    void *m_50;                     // +0x50
    void *m_54;                     // +0x54
    void *m_58;                     // +0x58
    unsigned long m_5c;             // +0x5c
    IDirect3DVertexBuffer8 *m_vb;   // +0x60
    IDirect3DIndexBuffer8 *m_ib;    // +0x64

    void Free();                                    // 0x10011fc0
    void UploadPosNormColor();                      // 0x100120a0
    void UploadUVs();                               // 0x10012170
    void ReleaseBuffers();                          // 0x10012310
    void CreateBuffers();                           // 0x10012210
    void Render(struct I3D_obj *obj, int flags);    // 0x1000ff30
};

struct PD8_volume {
    PD8_volume *m_parent;           // +0x00
    unsigned int m_numChildren;     // +0x04
    void **m_children;              // +0x08
    unsigned char _0c[0x50];
    void *m_5c;                     // +0x5c
    int m_refs;                     // +0x60
    unsigned long m_childKey;       // +0x64
    void *m_68;                     // +0x68

    void Release(void *child);                      // 0x10011df0
};

struct _collision_design_template;
class c_SPO_Walker;

struct PD8_collision {
    unsigned long _00;
    unsigned long _04;
    _collision_design_template *m_tmpl; // +0x08
    unsigned long _0c;
    PD8_volume *m_volume;           // +0x10
    unsigned long m_childKey;       // +0x14
};

struct PD8_nodeLink {
    unsigned char _00[0x10];
    PD8_nodeLink *m_next;           // +0x10
};

struct PD8_movieBuf {
    void *m_base;                   // +0x00
    unsigned long m_reserved;       // +0x04
    unsigned long m_committed;      // +0x08
    unsigned long m_used;           // +0x0c
};

struct st_img_imageinfo {
    unsigned long m_00;             // +0x00
    unsigned int m_width;           // +0x04
    unsigned int m_height;          // +0x08
    unsigned long m_flags;          // +0x0c
    unsigned int m_dataSize;        // +0x10
    unsigned int m_bpp;             // +0x14
    D3DFORMAT m_format;             // +0x18
    unsigned int m_mipCount;        // +0x1c
    unsigned char *m_data;          // +0x20
};

struct PD8_mesh {
    unsigned int m_numBlocks;       // +0x00
    PD8_meshBlock *m_blocks;        // +0x04
    int m_08;                       // +0x08
    int m_0c;                       // +0x0c
    unsigned int m_10;              // +0x10
};

struct PD8_objOwner {
    unsigned long _00;
    PD8_frame *m_frame;             // +0x04
    char m_name[1];                 // +0x08
};

struct PD8_objProps {
    unsigned long m_flags;          // +0x00
    int m_04;                       // +0x04
    unsigned char m_08;             // +0x08
    unsigned char _09[3];
    int m_0c;                       // +0x0c
    int m_10;                       // +0x10
    float m_14;                     // +0x14
    float m_18;                     // +0x18
};

struct I3D_obj;

struct PD8_lodGroup {
    unsigned long m_00;             // +0x00
    unsigned int m_count;           // +0x04
    unsigned long *m_08;            // +0x08
    I3D_obj **m_objs;               // +0x0c
};

struct PD8_objBounds {
    S_vector m_localPos;            // +0x00
    S_vector m_worldPos;            // +0x0c
    float m_rad;                    // +0x18
    PD8_frame *m_frame;             // +0x1c
    unsigned long m_flags;          // +0x20
};

struct PD8_blockData {
    int m_valid;                    // +0x00
    unsigned int m_block;           // +0x04
    unsigned int m_numFaces;        // +0x08
    S_vector *m_verts;              // +0x0c
    I3D_material **m_faceMats;      // +0x10
};

struct PD8_vertUvOut {
    unsigned int m_numVerts;        // +0x00
    BYTE *m_buf;                    // +0x04
};

struct PD8_setTexMsg {
    int m_useAlt;                   // +0x00
    unsigned int m_block;           // +0x04
    int m_tex;                      // +0x08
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
    int m_3c;                       // +0x3c
};

// Parameters block referenced by PD8_item::m_params (SIZE 0x44).
struct PD8_item;
struct PD8_itemParams {
    float m_00;                     // +0x00
    float m_04;                     // +0x04
    float m_08;                     // +0x08
    float m_0c;                     // +0x0c
    float m_10;                     // +0x10
    float m_14;                     // +0x14
    float m_18;                     // +0x18
    float m_1c;                     // +0x1c
    unsigned long m_flags;          // +0x20
    PD8_frame *m_24;                // +0x24
    S_vector m_28;                  // +0x28
    S_vector m_34;                  // +0x34
    PD8_item *m_item;               // +0x40

    float GetNear() const { return m_18; }
    float GetFar() const { return m_1c; }
    float GetRange() const { return m_0c; }
    void SetRange(float v) { m_0c = v; m_flags |= 4; }
    void SetNear(float v) { m_18 = v; m_flags |= 4; }
    void SetFar(float v) { m_1c = v; m_flags |= 4; }
};

struct PD8_sphere {
    S_vector m_pos;                 // +0x00
    float m_rad;                    // +0x0c
};

struct PD8_secLinkInit {
    unsigned char _00[0x10];
    PD8_secLinkInit *m_next;        // +0x10
};

// Item of g_list, linked to its I3D_obj (I3D_obj::m_item).
// SIZE 0x9c
struct PD8_item {
    PD8_item(int id, PD8_itemParams *params, unsigned long flags); // 0x100013c0
    ~PD8_item();                    // 0x100018c0
    int CalcInfluence(const PD8_sphere *sph); // 0x10001470
    void Update();                  // 0x10001610
    int Vf10001850(int a);          // 0x10001850

    int m_id;                       // +0x00
    D3DLIGHT8 m_light;              // +0x04 (size 0x68)
    S_vector m_spherePos;           // +0x6c
    float m_sphereRad;              // +0x78
    unsigned long m_flags;          // +0x7c
    float m_80;                     // +0x80
    float m_84;                     // +0x84
    PD8_itemParams *m_params;       // +0x88
    int m_8c;                       // +0x8c
    struct PD8_link *m_keys;        // +0x90
    PD8_item *m_next;               // +0x94
    PD8_item *m_prev;               // +0x98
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
struct I3D_obj {
    virtual void Vf000();
    virtual void Vf001(int a, int b);
    virtual void Vf002(int blockIdx, const int *uv);
    virtual void Vf003(int *outFirst, int *outSecond);
    virtual int Vf004(int onlyFirst, PD8_itemParams **outParams, int maxOut);
    virtual unsigned int Vf005(int useAlt);
    virtual unsigned int Vf006(int blockIdx);
    virtual unsigned int Vf007(int *out, int useAlt);
    virtual int Vf008(void *info);
    virtual int Vf009(int blockIdx);
    virtual int Vf010(int a, int b, int c, int d, int e, int f, int g);
    virtual void Vf011(int a, int b);
    virtual unsigned short Vf012(unsigned short blockIdx, void **out);
    virtual unsigned short Vf013(unsigned short blockIdx, void **out);
    virtual unsigned short Vf014(unsigned short blockIdx, void **out, unsigned short *out2);

    void Sub_1000d7c0(int *out);                    // 0x1000d7c0
    void Sub_1000d830(int level, const int *val);   // 0x1000d830
    void Sub_1000d8b0(void *param);                 // 0x1000d8b0
    void UpdateWindAnim(int checkZones);            // 0x1000d250
    void UpdateUVAnim();                            // 0x1000d560
    void GetDebugMatString(char *buf);              // 0x1000d690
    void Sub_1000e2d0(int on);                      // 0x1000e2d0
    void Sub_1000e300(const float *val);            // 0x1000e300
    void Sub_1000e320(const float *val);            // 0x1000e320
    void Sub_1000e370(const unsigned long *val);    // 0x1000e370
    void Sub_1000e3b0(const unsigned long *val);    // 0x1000e3b0
    void GetBlockData(PD8_blockData *data);         // 0x1000e3e0
    void CopyPropsFrom(const I3D_obj *src);         // 0x1000e5a0
    void Sub_1000e750(const PD8_setTexMsg *msg);    // 0x1000e750
    void ExtractVertsUV(PD8_vertUvOut *out);        // 0x1000e7b0
    void Sub_1000e8c0();                            // 0x1000e8c0
    void PruneSectors();                            // 0x1000f0a0
    void Destroy();                                 // 0x1000fc10
    void UpdateLightmapUVs();                       // 0x100123d0

    unsigned long m_objFlags;       // +0x04
    PD8_objOwner *m_08;             // +0x08
    PD8_objBounds *m_0c;            // +0x0c
    unsigned long _10;
    int m_lodType;                  // +0x14
    PD8_lodGroup *m_18;             // +0x18
    union {
        struct {
            void *m_1c;             // +0x1c
            unsigned long m_flags;  // +0x20
        };
        PD8_mesh *m_meshes[2];      // +0x1c, +0x20
    };
    unsigned long _24;
    PD8_objProps *m_28;             // +0x28
    void *m_2c;                     // +0x2c
    unsigned long m_30;             // +0x30
    void *m_34;                     // +0x34
    PD8_nodeLink *m_38;             // +0x38
    PD8_link *m_3c;                 // +0x3c
    PD8_item *m_item;               // +0x40
    c_SPO_Walker *m_44;             // +0x44
};

// Two linked lists of 0x9c-byte items, a global singleton (g_list).
class PD8_list {
public:
    int Add(int id, I3D_obj *obj);                  // 0x10001b80
    void *Insert(I3D_obj *obj);                     // 0x10001c50
    int SetupLights(const PD8_sphere *sph, int useGlobal, int useShadowMap, PD8_link *sectors, int useAmbient); // 0x10001d30
    void CountLights(const PD8_sphere *sph, const PD8_link *sectors, int *outFirst, int *outSecond); // 0x10002210
    int GetLights(const PD8_sphere *sph, int onlyFirst, const PD8_link *sectors, PD8_itemParams **outParams, int maxOut); // 0x10002380
    int Remove(int id);                             // 0x10002500
    int Vf10002640(int a);                          // 0x10002640
    int FindBestLight(PD8_item **items, int count); // 0x10002770
    void DisableAllLights();                        // 0x10002850
    void DisableLights(int setAmbient);             // 0x10002910
    int Vf10002990();                               // 0x10002990
    int Vf10002a20();                               // 0x10002a20
    void RebuildTable0(st3box *worldBox);           // 0x10002f80
    void RebuildTable1(st3box *worldBox);           // 0x10003090
    int Vf100031a0(int a, int b, int c);            // 0x100031a0
    int ResetLights();                              // 0x10003360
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
    virtual int Vf017(int a, int b);
    virtual int Vf018();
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
    virtual I3D_material *Vf043(I3D_material *mat);
    virtual I3D_material *Vf044(I3D_material *mat);
    virtual void Vf045();
    virtual void MATLIST_CheckRelease();
    virtual void Vf047(I3D_material *mat);
    virtual void Vf048(I3D_material *mat);
    virtual void Vf049(void (*callback)(const char *path));
    virtual int Vf050(const void *verts, int primCount, DWORD fvf, int primType, int tex, int f, int g, int h);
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
    virtual void Vf062(float x, float y, int fnt, float sx, float sy, DWORD color, const char *text);
    virtual void __cdecl Vf063(float x, float y, int fnt, float sx, float sy, DWORD color, const char *fmt, ...);
    virtual float FntGetWidthW(int fnt, float scale, const unsigned short *text);
    virtual int FntGetIndexToWidthW(int fnt, float scale, float width, const unsigned short *text);
    virtual void Vf066(float x, float y, int fnt, float sx, float sy, DWORD color, const unsigned short *text);
    virtual int Vf067(const PD8_fontDesc *desc);
    virtual int Vf068(const PD8_fontDesc *desc);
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
    virtual int Vf095(int a);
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
    virtual int Vf106(int a, int b);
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
    virtual int Vf140(int a, int b, int c);
    virtual int Vf141(int a, int b, int c, int d, int e);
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
    virtual int Vf160(int a, int b);
    virtual void VSH_Release(int vsh);
    virtual void Vf162(const unsigned long *v);
    virtual unsigned long Vf163(int a, int b);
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
    virtual HBITMAP Vf202(int a);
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
int PD8_GenerateLightmap(void *lightmap, int tex);                    // 0x10019580
int PD8_LoadIFL(const char *name, int flags, int origSlot);           // 0x10018260
int PD8_LCP_Load(const char *path, st_img_imageinfo *img);            // 0x10019490
int PD8_Free(void *p);                                                // 0x100013b0
S_vector PD8_GetMatPos(const D3DMATRIX *m);                           // 0x100032e0
D3DMATRIX PD8_MatMul(D3DMATRIX a, D3DMATRIX b);                       // 0x10004170
void PD8_SetFogColor(DWORD color);                                    // 0x10015630
void PD8_SetFogStart(DWORD start);                                    // 0x10015650
void PD8_SetFogEnd(DWORD end);                                        // 0x10015670
void PD8_SetCullMode(DWORD mode);                                     // 0x10015690
int get_image_import_address_table(void *base, const char *dllName, DWORD **outTable, int *outCount); // 0x10001000
int PD8_GetFVFVertexSize(DWORD fvf);                                  // 0x100042e0
int PD8_Get_D3DFORMAT_info(D3DFORMAT fmt, PD8_fmtInfo *out);          // 0x100043a0
void PD8_ReleaseFontVBs();                                            // 0x10013c50
extern int g_100321b4;                                                // 0x100321b4 (light states not set yet)
const char * __stdcall DXGetErrorString8A(HRESULT hr);                // 0x1001c920
HBITMAP PD8_CreateDIBFromBuf(int w, int h, int bpp, int srcPitch, const void *srcBits); // 0x10009d10
void PD8_GetDIBInfo(HBITMAP hbmp, int *outW, int *outH, int *outBpp, int *outPitch, BYTE *outBits); // 0x10009e00
void PD8_BuildPRSMatrix(D3DMATRIX *out, float rx, float ry, float rz, float sx, float sy, float sz, float px, float py, float pz); // 0x1000e660
void PD8_ExtractMatrixScale(const D3DMATRIX *m, float *outSx, float *outSy, float *outSz); // 0x1000c2c0
void PD8_CopyMaterial(I3D_material *dst, const I3D_material *src);    // 0x1000d020
S_vector PD8_TransformPoint(const S_vector *v, const D3DMATRIX *m);   // 0x1000e200
void PD8_DownsampleImage(st_img_imageinfo *img, unsigned int newW, unsigned int newH); // 0x10016570
bool PD8_InitNullTexture();                                           // 0x100167a0
void PD8_FillMemPF_fromRGB(D3DLOCKED_RECT *lr, st_img_imageinfo *img, D3DFORMAT fmt); // 0x10016f40
void PD8_FillMemPF_fromRGBA(D3DLOCKED_RECT *lr, st_img_imageinfo *img, D3DFORMAT fmt); // 0x10017090
int PD8_CreateTexFromImg(st_img_imageinfo *img, int mipmap, int slot); // 0x100172a0
int PD8_CreateTexFromDDS(st_img_imageinfo *img, int mipmap, int slot); // 0x10017670

struct s_REN_VideoOpt {
    unsigned char _00[0x30];
    int m_30;                       // +0x30
};
__declspec(dllimport) s_REN_VideoOpt *REN_GetVideoOpt();
__declspec(dllimport) unsigned long COM_SPO_GetNumberOfSectors();
__declspec(dllimport) void COM_SPO_GetAllSectorPointers(void **, unsigned long);
__declspec(dllimport) void COM_SPO_RemoveItem(void *, void *);
__declspec(dllimport) _collision_design_template *COM_SPO_FreeCollisionDesignTemplate(_collision_design_template *);
__declspec(dllimport) void SPO_WALKER_Release(c_SPO_Walker *);
__declspec(dllimport) int COM_SB_CreateFromFile(char *, unsigned long *);
__declspec(dllimport) void COM_INFW_SetText(char *, ...);
__declspec(dllimport) void COM_TXT_CutFilenameExtension(char *);

struct s_I3D_obj_seclink;
struct s_I3D_obj_seclink_init;
__declspec(dllimport) s_I3D_obj_seclink *COM_SPO_CompileSecListInitialization(s_I3D_obj_seclink_init *);
__declspec(dllimport) void *SPO_GetSectorUserData(void *);
__declspec(dllimport) int COM_SH_Init(int);
__declspec(dllimport) int COM_SH_Release();
__declspec(dllimport) void COM_CreateDirectory(char *);
__declspec(dllimport) void COM_CreateDirForFile(char *);
__declspec(dllimport) int COM_BMP_Save(char *, void *, unsigned long, unsigned long, unsigned long);
__declspec(dllimport) int IMG_LoadImage(char *, st_img_imageinfo *);
__declspec(dllimport) int IMG_GetImageInfo(char *, st_img_imageinfo *);
__declspec(dllimport) void IMG_Free(void *);

// logs.dll
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_INFW_Create();
__declspec(dllimport) void COM_INFW_Release();
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long slot, unsigned long value);
__declspec(dllimport) void *INI_read_file(const char *file, char *section, char *format, unsigned long *count, int flags);
__declspec(dllimport) void INI_release(void *data);
__declspec(dllimport) void COM_LDR_IncRefCount();
__declspec(dllimport) void COM_LDR_DecRefCount();
__declspec(dllimport) void COM_LDR_UpdPerc(float perc);
__declspec(dllimport) void COM_LDR_DoRender(int b);
__declspec(dllimport) void OSI_Set(char *fmt, ...);
__declspec(dllimport) void COM_SPO_UpdateOccludingDesign(struct I3D_obj *);

struct s_BF_FindFile {
    unsigned long _00[4];
};
__declspec(dllimport) char *BF_FindFirstFile(char *, int, s_BF_FindFile *);
__declspec(dllimport) char *BF_FindNextFile(s_BF_FindFile *);
__declspec(dllimport) void BF_FindFileStop(s_BF_FindFile *);
__declspec(dllimport) void *BF_FileOpen(char *, unsigned long);
__declspec(dllimport) void *BF_FileOpen(char *, unsigned long, int);
__declspec(dllimport) unsigned __int64 BF_FileSize(void *);
__declspec(dllimport) unsigned __int64 BF_FileSize(char *);
__declspec(dllimport) unsigned long BF_FileRead(void *, void *, unsigned long);
__declspec(dllimport) void BF_FileClose(void *);
__declspec(dllimport) void COM_TXT_ConvertToSmallCaseString(char *);
__declspec(dllimport) void COM_TXT_leave_filename(char *);
__declspec(dllimport) void COM_TXT_CutFilename(char *);
__declspec(dllimport) int COM_TXT_strings_same_len(char *, char *, unsigned long);
__declspec(dllimport) int COM_TXT_strings_compare(char *, char *);
__declspec(dllimport) int COM_TXT_strings_same(char *, char *);
__declspec(dllimport) void LDT_AddRef(unsigned long);
__declspec(dllimport) void LDT_Release(unsigned long);
__declspec(dllimport) void COM_EXCP_SetTxtProc(unsigned long, char *);
__declspec(dllimport) void COM_LDR_UpdTxt(char *);
__declspec(dllimport) int COM_DXTN_CompressData(void *, unsigned long, unsigned long, void *, unsigned long *, unsigned long);
__declspec(dllimport) int COM_DXTN_DeCompressData(void *, unsigned long, unsigned long, void *, unsigned long);
__declspec(dllimport) void LDT_GetLMapIDs(unsigned long, unsigned long *, unsigned long *, unsigned __int64 *);
__declspec(dllimport) void LDT_GetMetrics(unsigned long, unsigned long *, unsigned long *);
__declspec(dllimport) void *LDT_GetEngData(unsigned long);
__declspec(dllimport) void LDT_Render(unsigned long, void *, unsigned long, unsigned long, s_lig_scene_lighting *);

struct s_BF_BF {
    void *m_00;
    unsigned long _04[3];
};
__declspec(dllimport) int BF_GetFileInfo(void *, s_BF_BF *);
__declspec(dllimport) struct _iobuf *fopen_safe(const char *, const char *);
__declspec(dllimport) unsigned int fwrite_safe(void *, unsigned int, unsigned int, struct _iobuf *);
__declspec(dllimport) int fclose_safe(struct _iobuf *);
extern "C" HRESULT __stdcall DirectDrawCreateEx(GUID *lpGuid, void **lplpDD, const GUID &iid, void *pUnkOuter);

class c_Vector3;
class c_Bbox;
struct I3D_CreateObjectProp;
__declspec(dllimport) void COM_SHM_InitPos(c_Vector3 *);
__declspec(dllimport) float COM_SHM_IsLightActive(unsigned char);
__declspec(dllimport) void BES_CalculateBSphere(I3D_CreateObjectProp *, unsigned long, c_Vector3 *, float *, c_Bbox *);
__declspec(dllimport) void COM_CSM_Tick(unsigned long, unsigned long);
__declspec(dllimport) int IMG_LoadDDSFromNthMipmap(char *, st_img_imageinfo *, unsigned long);
__declspec(dllimport) int COM_is_pow2(unsigned long);

struct s_NOD;
struct s_SPO_Location;
struct s_I3D_LM_loaded {
    unsigned int m_numFaces;        // +0x00
    float *m_uvs;                   // +0x04
    unsigned long *m_faceLmIds;     // +0x08
};
__declspec(dllimport) s_NOD *COM_SPO_GetSPOSectorNOD(void *);
__declspec(dllimport) void *COM_SPO_FindSectorFromPoint(c_Vector3 *);
__declspec(dllimport) void *COM_SPO_InsertItem(void *, void *, _collision_design_template *, s_SPO_Location *);
__declspec(dllimport) s_I3D_LM_loaded *LDT_LoadLightData(char *, unsigned long, unsigned __int64, void *);
__declspec(dllimport) void LDT_ReleaseLoaded(s_I3D_LM_loaded *);

struct s_EFF {
    unsigned int m_type;            // +0x00
    PD8_frame *m_frame;             // +0x04
    S_vector m_pos;                 // +0x08
    unsigned long _14[3];
    BYTE **m_ptcArrays;             // +0x20
    unsigned int *m_ptcCounts;      // +0x24
    unsigned long _28;
    void *m_sector;                 // +0x2c
};
struct s_TEFF {
    unsigned long _00[3];
    unsigned int m_numEmitters;     // +0x0c
    BYTE *m_emitters;               // +0x10 (stride 0x78)
    unsigned long _14[2];
    float m_rad;                    // +0x1c
    unsigned long _20[4];
};
struct s_PTC_SPRITE {
    unsigned int *m_frames;         // +0x00
    unsigned int m_numFrames;       // +0x04 (also tex idx when !m_frames)
    float m_u0;                     // +0x08
    float m_v0;                     // +0x0c
    float m_u1;                     // +0x10
    float m_v1;                     // +0x14
    float m_aspectOrDur;            // +0x18
};
struct s_COM_SceneLightFog {
    unsigned char _00[0x24];
    float m_24;                     // +0x24
};
__declspec(dllimport) char *COM_Get_GUID_str(GUID *);
__declspec(dllimport) int REN_sphere_visible(c_Vector3 *, float);
__declspec(dllimport) s_COM_SceneLightFog *COM_REN_GetSceneLightFog();
__declspec(dllimport) int COM_REN_GetHelpLightState();
__declspec(dllimport) s_EFF eff[];
__declspec(dllimport) s_TEFF teff[];
__declspec(dllimport) s_PTC_SPRITE PTC_sprite[];
__declspec(dllimport) unsigned long PTC_tex[];

extern IDirect3D8 *g_d3d;
extern IDirect3DDevice8 *g_d3dDevice;
extern I3D_Driver *g_driver;
extern HWND g_hwnd;
extern HANDLE g_heap;
extern int g_10035d2c;
extern unsigned long g_cullMode;
extern PD8_item *g_lightSearchBuf[500];
extern PD8_list g_list;
extern char g_iatError[1024];
extern PD8_link g_1003a948;
extern unsigned long g_1003b188;
extern unsigned long g_1003b1b8;
extern unsigned long g_100628d8;
extern int g_1003ab04;
extern int g_1003ab08;
extern int g_100321f0;
extern HRESULT g_sceneResult;
extern int g_1006295c;
extern int g_10062960;
extern int g_10062944;
extern int g_10062958;
extern int g_1008ba60;
extern D3DPRESENT_PARAMETERS g_present;
extern PD8_sprite g_sprites[100];
extern PD8_movieBuf g_movieBuf;
extern unsigned int g_movieFrame;
extern int g_movieActive;
extern int g_movieNum;
extern unsigned int g_numMeshes;
extern unsigned int g_maxMeshes;
extern PD8_mesh **g_meshes;
extern PD8_texture *g_mtex[2500];
extern PD8_texRefList g_texRefs;
extern I3D_state g_state;
extern int g_1003b184;
extern int g_1003b1a0;
extern int g_100729e8;
extern int g_10072af0;
extern HRESULT g_lastResult;
extern HRESULT g_transformResult;
extern IDirect3DBaseTexture8 *g_100729c0;
extern IDirect3DBaseTexture8 *g_10062f20;
extern unsigned long g_shaders[2][3];
extern DWORD g_vsh[64];
extern float g_ptcRotTable[360][4];
extern int g_10036078;
extern HRESULT g_texResult;
extern int g_10083388;
extern unsigned int g_maxTextureWidth;
extern unsigned int g_maxTextureHeight;
extern unsigned int g_10083178;
extern unsigned long g_1008317c;
extern D3DFORMAT g_texFmtTable[2][2][8];
extern unsigned int g_texBppTable[2][2][8];
extern unsigned int g_texBpp[2];
extern int g_boundTex[8];
extern unsigned int g_squareOnlyTex;
extern unsigned int g_texInitFlags;
extern D3DFORMAT g_texFmt[2];
extern char g_texExts[3][5];
extern unsigned int g_numTexdbs;
extern PD8_texdb *g_texdbs[1024];
extern char g_levelDir[0x200];
extern char g_subLevelDir[0x200];
extern int g_numMaterials;
extern I3D_material *g_matList[16384];
extern int g_texPending[100];
extern unsigned int g_vidmemTotal;
extern int g_10036190;
extern char g_1008ba6c[1];
extern int g_100321fc;
extern D3DPRESENT_PARAMETERS g_savedPresent;
extern D3DDISPLAYMODE g_displayMode;
extern RECT g_savedWinRect;
extern RECT g_savedClientRect;
extern unsigned char g_1005b1f8[0x40];
extern unsigned char g_1005bb38[0x40];
extern float g_100321f4;
extern float g_1003618c;
extern int g_gpuQuirk;
extern float g_scaleX;
extern PD8_tlVertex g_ptcVerts[1500];
extern int g_1003ab14[9];
extern PD8_font *g_fonts[10];
extern int g_fontTex[10];
extern PD8_tlVertex g_fontVerts[1000];
extern unsigned int g_1003ab38;
extern unsigned short g_charMap[0x10000];
extern int g_10062968;
extern float g_100321c8[10];
extern int g_1005bac0;
extern unsigned long g_1005bb0c;
extern unsigned int g_10062f1c;
extern unsigned char g_10062dd0[20 * 16];
extern unsigned long g_10062980[276];
extern int g_10072af8;
extern PD8_fog g_fog;
extern unsigned long g_fogEnable;

#endif
