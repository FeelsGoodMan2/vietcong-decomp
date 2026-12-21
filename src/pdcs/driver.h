// pdcs.dll - "Faked driver": an I3D driver implementation that renders nothing
// (reports 640x480, ignores most calls). Used by the dedicated server.
//
// The real I3D interface method names are unknown for now, so virtual methods
// are named by their vtable slot (VfNNN). Many slots share one body because
// the linker folded identical functions (/OPT:ICF); each body is defined once,
// under the lowest slot that uses it.
#ifndef PDCS_DRIVER_H
#define PDCS_DRIVER_H

#include <windows.h>
#include <string.h>
#include "vector.h"
#include "matrix.h"

// logs.dll
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void LG(unsigned long level, char *fmt, ...);
struct _collision_design_template;
__declspec(dllimport) void LDT_AddRef(unsigned long id);
__declspec(dllimport) void LDT_Release(unsigned long id);
__declspec(dllimport) void COM_TXT_ConvertToSmallCaseString(char *s);
__declspec(dllimport) void COM_TXT_leave_filename(char *s);
__declspec(dllimport) int COM_TXT_strings_compare(char *a, char *b);
__declspec(dllimport) int COM_TXT_strings_same(char *a, char *b);
__declspec(dllimport) void COM_SPO_RemoveItem(void *item, void *owner);
__declspec(dllimport) _collision_design_template *COM_SPO_FreeCollisionDesignTemplate(_collision_design_template *tmpl);

class I3D_obj;
extern HANDLE g_hHeap;

// SIZE 0x3c+ (only the fields used so far)
struct I3DINIT {
    unsigned char _pad0[0x88];
    unsigned long m_088;            // +0x88, stored by Vf001
};

// SIZE 0x38
struct PDCS_state {
    unsigned long m_data[14];
};

struct PDCS_counted {
    unsigned char _pad0[0x74];
    unsigned long m_074;            // +0x74, incremented by Vf047
};

// Texture handles are valid when 0 < h < 0xffffffff.
#define TEX_VALID(h) ((h) < 0xffffffff && (h) > 0)

// SIZE 0x78
struct PDCS_material {
    unsigned long _00;              // +0x00
    unsigned long _04;              // +0x04
    char m_name[0x20];              // +0x08
    char *m_28;                     // +0x28 additional texture names
    char *m_2c;                     // +0x2c
    char *m_30;                     // +0x30
    char *m_34;                     // +0x34
    char *m_38;                     // +0x38
    unsigned long m_3c;             // +0x3c LDT id
    unsigned long m_40;             // +0x40 texture handles
    unsigned long m_44;             // +0x44
    unsigned long m_48;             // +0x48
    unsigned long m_4c;             // +0x4c
    unsigned long m_50;             // +0x50
    unsigned long m_54;             // +0x54
    float m_58;                     // +0x58
    unsigned long m_5c;             // +0x5c
    unsigned long m_60;             // +0x60
    unsigned long m_64;             // +0x64
    unsigned long _68[3];
    int m_refs;                     // +0x74
};

// Camera passed to PDCS_driver::Vf027.
// SIZE 0x40
struct I3D_camera {
    S_vector m_pos;                 // +0x00
    float m_fov;                    // +0x0c
    float m_near;                   // +0x10
    float m_far;                    // +0x14
    float m_aspect;                 // +0x18
    unsigned long _1c;
    unsigned long _20;
    S_vector m_dir;                 // +0x24
    S_vector m_up;                  // +0x30
    unsigned long _3c;
};

// Collision mesh built by PDCS_driver::Vf091 (3 vertices per face).
// SIZE 0x18
struct PDCS_mesh {
    unsigned int m_numVerts;        // +0x00
    S_vector *m_verts;              // +0x04
    PDCS_material **m_faceMats;     // +0x08 material of each face
    unsigned int m_numMats;         // +0x0c
    PDCS_material **m_mats;         // +0x10
    int m_refs;                     // +0x14
};

// Input of PDCS_driver::Vf091.
// SIZE 0x1c
struct I3D_meshPart {
    const PDCS_material *m_mat;     // +0x00
    unsigned long _04;
    unsigned long _08;
    unsigned int m_stride;          // +0x0c vertex stride in bytes
    unsigned int m_numFaces;        // +0x10
    unsigned char *m_verts;         // +0x14
    unsigned long *m_indices;       // +0x18 3 per face
};

struct I3D_meshDesc {
    unsigned int m_numParts;        // +0x00
    unsigned long _04;
    unsigned long _08;
    I3D_meshPart *m_parts;          // +0x0c
};

// Message 25 of I3D_obj::Vf011.
struct I3D_blockData {
    int m_valid;                    // +0x00
    unsigned int m_force;           // +0x04 only 0xffffffff is supported
    unsigned int m_numFaces;        // +0x08 in: capacity, out: count
    S_vector *m_verts;              // +0x0c
    void **m_faceMats;              // +0x10 optional
};

// Reference-counted node of a hierarchy; parents keep an array of their
// children's m_childKey addresses.
// SIZE 0x6c
struct PDCS_volume {
    PDCS_volume *m_parent;          // +0x00
    unsigned int m_numChildren;     // +0x04
    void **m_children;              // +0x08
    unsigned char _0c[0x50];
    void *m_5c;                     // +0x5c
    int m_refs;                     // +0x60
    unsigned long m_childKey;       // +0x64
    void *m_68;                     // +0x68

    void Release(void *child);
};

// FUNCTION: PDCS 0x100034c0
inline void PDCS_volume::Release(void *child)
{
    if (child) {
        unsigned int i;
        for (i = 0; i < m_numChildren; i++) {
            if (m_children[i] == child)
                break;
        }
        m_numChildren--;
        m_children[i] = m_children[m_numChildren];
    }
    if (--m_refs == 0) {
        if (m_parent)
            m_parent->Release(&m_childKey);
        if (m_children) {
            HeapFree(g_hHeap, 0, m_children);
            m_children = NULL;
        }
        if (m_68) {
            HeapFree(g_hHeap, 0, m_68);
            m_68 = NULL;
        }
        if (m_5c) {
            HeapFree(g_hHeap, 0, m_5c);
            m_5c = NULL;
        }
        if (this)
            HeapFree(g_hHeap, 0, this);
    }
}

struct PDCS_collision {
    unsigned long _00;
    unsigned long _04;
    _collision_design_template *m_tmpl; // +0x08
    unsigned long _0c;
    PDCS_volume *m_volume;          // +0x10
    unsigned long m_childKey;       // +0x14
};

struct PDCS_node {
    unsigned char _00[0x10];
    PDCS_node *m_next;              // +0x10
};

struct PDCS_link {
    void *m_item;                   // +0x00
    PDCS_link *m_next;              // +0x04
};

// Scene object created by PDCS_driver::Vf090. Slots whose body was folded
// with a PDCS_driver method are defined without an annotation.
// VTABLE: PDCS 0x10009460
// SIZE 0x48
class I3D_obj {
public:
    virtual void Vf000();
    virtual void Vf001(int a, int b);
    virtual void Vf002(int a, int b);
    virtual void Vf003(int *a, int *b);
    virtual int Vf004(int a, int b, int c);
    virtual int Vf005(int a);
    virtual int Vf006(int a);
    virtual int Vf007(int a, int b);
    virtual void Vf008(void *desc);
    virtual int Vf009(int a);
    virtual void Vf010(int a, int b, int c, int d, int e, int f, int g);
    virtual void Vf011(int msg, void *data);
    virtual short Vf012(int a, int b);
    virtual short Vf013(int a, int b);
    virtual short Vf014(int a, int b, int c);

    void _GetBlockData(I3D_blockData *data);
    void Destroy();

    unsigned char _04[0x18];
    PDCS_mesh *m_1c;                // +0x1c
    PDCS_mesh *m_20;                // +0x20
    unsigned char _24[0x14];
    PDCS_node *m_38;                // +0x38
    PDCS_link *m_3c;                // +0x3c
    PDCS_collision *m_40;           // +0x40
    unsigned long _44;
};

// VTABLE: PDCS 0x10009118
// SIZE 0x10
class PDCS_driver {
public:
    PDCS_driver() { m_004 = 0; }

    virtual int Vf000(int a, int b);
    virtual int Vf001(const I3DINIT *init);
    virtual int Vf002();
    virtual int Vf003();
    virtual unsigned long Vf004();
    virtual int Vf005();
    virtual int Vf006(int a, int b);
    virtual int Vf007();
    virtual int Vf008();
    virtual int Vf009(int a, int b, int c, int d, int e, int f);
    virtual int Vf010(int a, int b, int c, int d, int e, int f, int g);
    virtual void Vf011(const PDCS_state *state);
    virtual void Vf012(PDCS_state *state);
    virtual const char *Vf013();
    virtual int Vf014();
    virtual int Vf015();
    virtual int Vf016();
    virtual int Vf017(int a, int b);
    virtual int Vf018();
    virtual void Vf019(int a);
    virtual void Vf020();
    virtual int Vf021(int a);
    virtual int Vf022();
    virtual void Vf023();
    virtual int Vf024();
    virtual unsigned long Vf025();
    virtual void *Vf026();
    virtual void Vf027(const I3D_camera *cam);
    virtual void *Vf028();
    virtual int Vf029(int a);
    virtual float Vf030();
    virtual void Vf031(int a, int b, int c, int d, int e, int f, int g, int h);
    virtual int Vf032();
    virtual void Vf033(float *x, float *y, float *sx, float *sy);
    virtual int Vf034(int a);
    virtual int Vf035();
    virtual void Vf036(int a);
    virtual int Vf037();
    virtual int Vf038();
    virtual void Vf039(int a);
    virtual int Vf040();
    virtual void Vf041(int a, int b, int c);
    virtual void Vf042();
    virtual PDCS_material *Vf043(const PDCS_material *mat);
    virtual PDCS_material *Vf044(const PDCS_material *mat);
    virtual void Vf045();
    virtual void Vf046();
    virtual void Vf047(PDCS_counted *obj);
    virtual void Vf048(PDCS_material *mat);
    virtual void Vf049(void (*callback)(const char *path));
    virtual int Vf050(int a, int b, int c, int d, int e, int f, int g, int h);
    virtual int Vf051();
    virtual void Vf052();
    virtual void Vf053();
    virtual void Vf054(int a);
    virtual void Vf055(int a);
    virtual void Vf056(int a);
    virtual void Vf057();
    virtual void Vf058(int a);
    virtual int Vf059(int a);
    virtual float Vf060(int a, int b, int c);
    virtual int Vf061(int a, int b, int c, int d);
    virtual void Vf062(int a, int b, int c, int d, int e, int f, int g);
    virtual void Vf063();
    virtual float Vf064(int a, int b, int c);
    virtual int Vf065(int a, int b, int c, int d);
    virtual void Vf066(int a, int b, int c, int d, int e, int f, int g);
    virtual int Vf067(int a);
    virtual int Vf068(int a);
    virtual void Vf069(int a);
    virtual void Vf070(int a);
    virtual void Vf071(int a);
    virtual int Vf072();
    virtual void Vf073(int a, int b);
    virtual void Vf074(int a);
    virtual void Vf075(int a, int b);
    virtual void Vf076(int a);
    virtual void Vf077(int a, int b);
    virtual void Vf078(int a);
    virtual int Vf079();
    virtual void Vf080(int a);
    virtual void Vf081(int a);
    virtual void Vf082(int a);
    virtual int Vf083();
    virtual void Vf084(int a);
    virtual int Vf085();
    virtual void Vf086(int a);
    virtual int Vf087();
    virtual void Vf088(int a);
    virtual int Vf089();
    virtual I3D_obj *Vf090();
    virtual void Vf091(const I3D_meshDesc *desc, I3D_obj *obj, int c);
    virtual void Vf092(PDCS_mesh *mesh, int b, int c);
    virtual void Vf093(PDCS_mesh *mesh, I3D_obj *obj);
    virtual void Vf094(int a);
    virtual int Vf095(int a);
    virtual void Vf096();
    virtual int Vf097();
    virtual void Vf098(int a);
    virtual int Vf099(const char *name, char *path);
    virtual void Vf100(int a, int b, int c, int d);
    virtual int Vf101(int a, int b, int c);
    virtual int Vf102(int a, int b);
    virtual void Vf103(int a);
    virtual void Vf104(int a);
    virtual int Vf105(int a, int b, int c);
    virtual int Vf106(int a, int b);
    virtual void Vf107(int a);
    virtual int Vf108(int a);
    virtual int Vf109();
    virtual int Vf110();
    virtual void Vf111();
    virtual void Vf112(int a, int b, int c, int d);
    virtual void Vf113();
    virtual void TEX_SetLevelDirectory(const char *dir);
    virtual void TEX_SetSubLevelDirectory(const char *dir);
    virtual int Vf116(int a);
    virtual void Vf117(int a);
    virtual void Vf118(int a);
    virtual void Vf119();
    virtual void Vf120();
    virtual void Vf121();
    virtual int Vf122();
    virtual void Vf123(int a);
    virtual int Vf124();
    virtual void Vf125(int a, int b);
    virtual void Vf126(int a, int b, int c);
    virtual int Vf127(const char *name);
    virtual void Vf128();
    virtual int Vf129(const char *name, char *path);
    virtual void Vf130(int a, int b);
    virtual int Vf131();
    virtual int Vf132(int a);
    virtual int Vf133(int a);
    virtual int Vf134();
    virtual void Vf135();
    virtual void Vf136();
    virtual int Vf137();
    virtual void Vf138(int a, int b, int c, int d, int e);
    virtual void Vf139(int a, int b, int c, int d, int e, int f);
    virtual int Vf140(int a, int b, int c);
    virtual int Vf141(int a, int b, int c, int d, int e);
    virtual void Vf142();
    virtual void Vf143();
    virtual void Vf144();
    virtual void Vf145();
    virtual void Vf146(char *buf, int size);
    virtual int Vf147(int a);
    virtual void Vf148(int a);
    virtual void Vf149(const char **info);
    virtual unsigned long Vf150(int a, int b);
    virtual void Vf151(int a, int b, int c, int d, int e);
    virtual unsigned long Vf152(int a, int b, int c, int d);
    virtual unsigned long Vf153(int a);
    virtual void Vf154(int a);
    virtual void Vf155(int a);
    virtual unsigned long Vf156(int a, int b, int c);
    virtual unsigned long Vf157(int a, int b, int c, int d);
    virtual void Vf158(int a);
    virtual void Vf159(int a);
    virtual unsigned long Vf160(int a, int b);
    virtual void Vf161(int a);
    virtual void Vf162(int a);
    virtual unsigned long Vf163(int a, int b);
    virtual void Vf164(int a);
    virtual void Vf165(int a);
    virtual int Vf166(int a, int b);
    virtual void Vf167(int a, int b);
    virtual void Vf168(int a, int b);
    virtual void Vf169(int a);
    virtual void Vf170(int a, int b);
    virtual void Vf171(int a);
    virtual void Vf172();
    virtual void Vf173();
    virtual void Vf174();
    virtual unsigned long Vf175(int a);
    virtual int Vf176(int a, int b, int c, int d);
    virtual int Vf177(int a, int b, int c, int d);
    virtual int Vf178(int a, int b, int c);
    virtual int Vf179(int a, int b, int c);
    virtual int Vf180(int a, int b, int c, int d);
    virtual int Vf181(int a, int b);
    virtual int Vf182(int a, int b, int c, int d);
    virtual int Vf183(int a);
    virtual int Vf184(int a, int b, int c);
    virtual int Vf185(int a);
    virtual int Vf186(int a, int b, int c);
    virtual void Vf187(int a, int b);
    virtual void Vf188(int a, int b);
    virtual void Vf189(int a, int b);
    virtual int Vf190(int a);
    virtual int Vf191(int a);
    virtual void Vf192(int a, int b);
    virtual void Vf193(int a, int b);
    virtual int Vf194(int a);
    virtual void Vf195(int a, int b);
    virtual void Vf196(int a, int b);
    virtual void Vf197(int a, int b, int c);
    virtual void Vf198(int a, int b, int c);
    virtual int Vf199(int a, int b, int c);
    virtual int Vf200(int a, int b);
    virtual int Vf201();
    virtual int Vf202(int a);
    virtual int Vf203(int a, int b, int c);
    virtual int Vf204(int a, int b, int c);

    unsigned long m_004;    // +0x04
    unsigned long m_008;    // +0x08
    unsigned long m_00c;    // +0x0c
};

extern PDCS_driver *g_driver;
extern unsigned long g_initValue;

#endif
