// logs.dll: physics engine ("fs_world"), layouts shared by the PHS sources (0x100a7000-0x100dd000).
//
// Overview
//
// fs_world (name from error strings, called c_PHS_engine in log_sw17_1.cpp): the world, global object g_10f1f658. Every
//   exported PHS_* function (0x100a24e0-0x100a4a10) passes a c_PHS_obj * on to one of its methods.
// c_PHS_obj: one physics object (body), 0x438 bytes. Mesh arrays are shared between copies and counted by *m_ref, world space
//   data is per object. Objects form trees (m_parent, m_child); fields ending in "All" are for the whole tree.
// c_PHS_do: the handle the game sees; m_obj is the c_PHS_obj, m_nod the scene node with the world matrix.
// c_PHS_cell: octree cell. An object is listed in the deepest cell that contains its sphere, or in fs_world::m_outside.
// s_PHS_face: world space collision triangle. s_Grid: bounding box grid over the faces (0x1013dfc0-0x1013e570).
//
// Addresses (sure up to 0x100aec00; after that from the callers in com_phs.cpp, "?" = not looked at)
//   100a70f0-100a7390  com_phs.cpp helpers, constructor and atexit thunks of g_10f1f658
//   100a73a0 100a8f30  c_PHS_obj constructors: from a mesh, as a copy of another object (exception frames)
//   100aa660           c_PHS_obj destructor
//   100aad10-100ab150  force points: AddForce (object space), AddForceW, SetForceW (world space)
//   100ab4e0-100abb10  object tree: AddChild, RemoveChild, GetSphere, SetSphere
//   100abe20           AddWheel
//   100ac9d0           release of an object that is not in the world lists
//   100aca00-100acd30  c_PHS_cell: Add, Remove, Get; choice of the child cell for a box
//   100acec0-100ad2d0  fs_world constructor, Release; sound tables and their tokenizer
//   100add30-100aebe0  fs_world: ReindexMats, Init, Create 100ade30, CreateCopy 100ae450 (both exception frames), Remove, SetParent
//   100aec30-100b0840  debug drawing: object 100aec30, cell 100b07a0, world 100b0840
//   100b08c0-100b3060  time step of all awake objects (Step)
//   100b3130-100b3870  object was teleported
//   100b9ab0-100ba460  objects in a sphere or box
//   100bb000-100bdbf0  collision of an object with a sphere or line, bounding sphere, faces near a sphere
//   100be010-100c1660  add momentum, move object
//   100c2a20-100c4e20  get and set state: kinetics, children, parent, faces, net info, flags, static data, collision items
//   100c4ea0           second collision query (PHS_Object_GetCollision)
//   100cee90-100cf3c0  wheel data, air resistance, rest time
//   100d3c30-100d3d00  floating in water, stabilizing
//   100d4210-100d4e10  objects and faces hit by a line
//   100d53a0-100d5d10  any face in a sphere, wet area, collision with the player
//   100d6600-100d6a20  euler angle flag, normals test, sound info, move to free space
#ifndef VC_LOG_PHS_H
#define VC_LOG_PHS_H

#include <math.h>
#include <string.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;

    c_Vector3() {}
    c_Vector3 Sub(c_Vector3 b); // 0x10010ec0
    c_Vector3 Add(c_Vector3 b); // 0x10029dc0
    c_Vector3 Cross(c_Vector3 b); // 0x10012930
    void Normalize(); // 0x10012990
    float Dot(c_Vector3 b); // 0x10029920
    c_Vector3(float ax, float ay, float az); // 0x10003280
    c_Vector3 Neg(); // 0x100298e0
    void Inc(c_Vector3 b); // 0x100298c0
    float Length(); // 0x1002e440
    c_Vector3 Div(float f); // 0x1004b170
    void Dec(c_Vector3 b); // 0x10078ed0
    void Scale(float f); // 0x100b0690
};

struct s_sphere { c_Vector3 m_pos; float m_r; };

class c_Matrix {
public:
    float m[16];

    c_Matrix() {}
    c_Matrix(const c_Matrix &a) { memcpy(this, &a, sizeof(c_Matrix)); }
    c_Matrix &Mul(const c_Matrix &b); // 0x1004c980
};

class c_COM_ColMat;
class c_PHS_obj;
class c_PHS_do;
class c_PHS_cell;
struct s_Grid;                  // bounding box grid, 0x1013dfc0-0x1013e570, 0xc bytes, malloc'ed
class c_SPO_Walker;             // 0x100fe330 is its Release

void LOG_10006b60(c_Matrix *m, float rx, float ry, float rz, float sx, float sy, float sz, float px, float py, float pz); // 0x10006b60
c_Matrix LOG_10005920(c_Matrix a, c_Matrix b); // 0x10005920
void LOG_100a3180(c_Matrix *m, int *idx, float *d); // 0x100a3180
void LOG_100250a0(c_Matrix *m, int *idx, float *b); // 0x100250a0
c_Vector3 LOG_10012a70(const c_Vector3 &v, const c_Matrix &m); // 0x10012a70
c_Vector3 LOG_10005de0(const c_Vector3 &v, const c_Matrix *m); // 0x10005de0
c_Vector3 LOG_10010810(c_Matrix *m); // 0x10010810
c_Vector3 LOG_10029940(const c_Vector3 &v, float f); // 0x10029940
// matrix to rotation, scale and position
void LOG_1000f570(c_Matrix *m, float *rx, float *ry, float *rz, float *sx, float *sy, float *sz, float *px, float *py, float *pz); // 0x1000f570

// rotation, scale and position a node matrix is built from (sure)
struct s_NODtrs { c_Vector3 m_pos, m_rot, m_scale; };

// scene node, position part (sure; same as c_LogNode in log_sw17_1.cpp)
class c_LogNode {
public:
    c_LogNode *m_parent;        // +0x00
    unsigned int m_num;         // +0x04
    unsigned int **m_childFlags; // +0x08
    c_Matrix m_mat;             // +0x0c  world matrix, valid after Update()
    int _4c[4];
    s_NODtrs *m_trs;            // +0x5c
    int _60;
    unsigned int m_flags;       // +0x64  2 = fixed, 4 = matrix out of date
    c_Matrix *m_local;          // +0x68
    int _6c[8];
    c_PHS_do *m_phs;            // +0x8c

    c_Vector3 ToWorld(c_Vector3 v); // 0x100b06b0
    int M_10008790(); // 0x10008790
    c_Matrix M_100087b0(); // 0x100087b0
    void SetPos(float x, float y, float z); // 0x10012b20
    void SetRot(float x, float y, float z); // 0x10012b50

    __forceinline void Rebuild();
    // the original inlines the recursive flag test one level or not at all
    __forceinline void Update() { if (!(m_flags & 2) && ((m_flags & 4) || (m_parent && m_parent->M_10008790()))) Rebuild(); }
    __forceinline void UpdateC() { if (!(m_flags & 2) && M_10008790()) Rebuild(); }
    // matrix out of date; as ?: the compare after the call uses the zero register (cmp eax, esi)
    __forceinline int IsOld() { return (m_flags & 2) ? 0 : (m_flags & 4) ? 1 : m_parent ? m_parent->M_10008790() : 0; }
    __forceinline c_Matrix GetMatT() { if (IsOld()) Rebuild(); return m_mat; }
    __forceinline c_Matrix GetMat() { Update(); return m_mat; }
    __forceinline c_Matrix &RefMatC() { UpdateC(); return m_mat; }
    __forceinline c_Matrix &RefMat() { Update(); return m_mat; }
    __forceinline c_Matrix GetMatC() { UpdateC(); return m_mat; }
};

__forceinline void c_LogNode::Rebuild()
{
    for (unsigned int i = 0; i < m_num; i++)
        *m_childFlags[i] |= 4;
    m_flags &= ~4;
    if (m_parent) {
        c_Matrix t;
        if (m_trs) {
            LOG_10006b60(&t, m_trs->m_rot.x, m_trs->m_rot.y, m_trs->m_rot.z, m_trs->m_scale.x, m_trs->m_scale.y, m_trs->m_scale.z, m_trs->m_pos.x, m_trs->m_pos.y, m_trs->m_pos.z);
            m_mat = LOG_10005920(m_parent->M_100087b0(), t);
        } else {
            m_mat = LOG_10005920(m_parent->M_100087b0(), *m_local);
        }
    } else {
        if (m_trs)
            LOG_10006b60(&m_mat, m_trs->m_rot.x, m_trs->m_rot.y, m_trs->m_rot.z, m_trs->m_scale.x, m_trs->m_scale.y, m_trs->m_scale.z, m_trs->m_pos.x, m_trs->m_pos.y, m_trs->m_pos.z);
        else
            m_mat = *m_local;
    }
}

// dynamic object of the PHS_* interface (com_phs.cpp, 0x28 bytes)
class c_PHS_do {
public:
    c_LogNode *m_nod;           // +0x00
    int m_4;                    // +0x04
    c_PHS_obj *m_obj;           // +0x08
    void *m_c;                  // +0x0c
    int m_flags;                // +0x10
    int m_14, m_18;             // +0x14
    void *m_blocker;            // +0x1c
    int m_ref;                  // +0x20
    int m_extRef;               // +0x24
};

// box with the two ends of each axis next to each other (sure, 0x100a7210)
struct s_LogBox { float x0, x1, y0, y1, z0, z1; };

// collision triangle in world space, 0x4c bytes
struct s_PHS_face {
    c_Vector3 m_v[3];           // +0x00  sure
    c_Vector3 m_n;              // +0x24  sure: unit normal
    float m_30;                 // +0x30
    int m_34;                   // +0x34  -1 at creation
    c_COM_ColMat *m_mat;        // +0x38  sure
    c_PHS_obj *m_obj;           // +0x3c  sure: owner
    int m_40[3];                // +0x40
};

struct s_PHS_edge { int m_a, m_b; }; // vertex indices (sure)
struct s_PHS_tri { int m_v[3]; };    // vertex indices (sure)

// collision triangle of the second set (0x378): object space corners only
struct s_PHS_tri3 { c_Vector3 m_v[3]; };

// per wheel record, 0x20 bytes
struct s_PHS_wheelx {
    int _00[6];
    float m_18;                 // +0x18  sure: last two arguments of AddWheel
    float m_1c;                 // +0x1c
};

// physics object, 0x438 bytes
class c_PHS_obj {
public:
    c_PHS_do *m_do;             // +0x000  sure; 0 for a dummy object made of world faces only
    unsigned char m_4;          // +0x004  sure: 1 = asleep, not in the m_all list
    unsigned char m_5;          // +0x005
    unsigned char m_6;          // +0x006  last constructor argument
    int m_nVert;                // +0x008  sure: distinct vertices
    int m_nEdge;                // +0x00c  sure
    int m_nFace;                // +0x010  sure
    c_Vector3 *m_vert;          // +0x014  sure: object space
    c_Vector3 *m_vertW;         // +0x018  sure: world space, own copy per instance
    s_PHS_edge *m_edge;         // +0x01c  sure
    s_PHS_tri *m_tri;           // +0x020  sure
    s_sphere m_sph;             // +0x024  sure: collision sphere when there are no faces
    int m_nExtFace;             // +0x034  sure: face count of a dummy object
    s_PHS_face **m_extFace;     // +0x038  sure: one block, pointers into it
    s_PHS_face *m_face;         // +0x03c  sure: world space faces
    c_Vector3 m_center;         // +0x040  sure: centre of mass, object space
    c_Vector3 m_centerAll;      // +0x04c  sure: centre including child objects (SetSphere)
    c_Vector3 m_58;             // +0x058  sure: world position of m_centerAll, set by Step
    float m_radius;             // +0x064  sure: bounding radius around m_center
    float m_radiusAll;          // +0x068  sure: same including child objects
    c_Vector3 m_min;            // +0x06c  sure: object space box
    c_Vector3 m_max;            // +0x078  sure
    float m_mass;               // +0x084  sure
    float m_massAll;            // +0x088  sure: including child objects
    float m_8c;                 // +0x08c  1.0, constructor argument 8
    c_Vector3 m_90;             // +0x090  guess: velocity
    int m_nForce;               // +0x09c  sure: at most 20
    c_Vector3 m_force[20];      // +0x0a0  object space points
    float m_forceVal[20];       // +0x190
    float m_1e0;                // +0x1e0
    c_Vector3 m_centerW;        // +0x1e4  sure: world position of m_center
    float m_1f0;                // +0x1f0  0.1
    float m_1f4;                // +0x1f4  seconds until the next test whether the object moved
    c_Vector3 m_1f8;            // +0x1f8  -1e20 = not set; world centre at the last test, see m_1f4
    c_Vector3 m_204[3];         // +0x204  contact points, m_234 of them
    float m_228[3];             // +0x228  their distances from the centre
    int m_234;                  // +0x234
    int m_nWheel;               // +0x238  sure: size of the arrays below
    c_Vector3 *m_23c;           // +0x23c  sure: AddWheel argument 1 (mount point)
    c_Vector3 *m_240;           // +0x240  sure: argument 2 (suspension direction)
    c_Vector3 *m_244;           // +0x244  sure: m_23c + m_240 * m_25c
    c_Vector3 *m_248;           // +0x248  argument 3 (axle direction, guess)
    c_Vector3 *m_24c;           // +0x24c
    c_Vector3 *m_250;           // +0x250
    float *m_254;               // +0x254  argument 4
    float *m_258;               // +0x258  argument 5
    float *m_25c;               // +0x25c  sure: starts as m_258, current suspension length
    float *m_260;               // +0x260
    float *m_264;               // +0x264  argument 7
    float *m_268;               // +0x268  argument 8
    float *m_26c;               // +0x26c  argument 9
    float *m_270;               // +0x270  argument 10
    float *m_274;               // +0x274  argument 16
    float *m_278;               // +0x278  argument 14
    float *m_27c;               // +0x27c  argument 15
    float *m_280;               // +0x280  argument 11
    float *m_284;               // +0x284  argument 12
    float *m_288;               // +0x288  argument 13
    float *m_28c;               // +0x28c  argument 18
    float *m_290;               // +0x290  argument 19
    float *m_294;               // +0x294  5.0
    s_PHS_wheelx *m_298;        // +0x298  arguments 20 and 21
    int *m_29c;                 // +0x29c
    bool m_2a0;                 // +0x2a0
    unsigned char *m_2a4;       // +0x2a4  argument 17
    int *m_wheelId;             // +0x2a8  sure: running number g_1017cb04
    c_Vector3 m_2ac;            // +0x2ac
    float m_2b8;                // +0x2b8  2.5
    float m_2bc;                // +0x2bc  1.0
    float m_2c0;                // +0x2c0  19.4444...
    int _2c4[4];
    int m_2d4;                  // +0x2d4
    int _2d8[7];
    int m_2f4;                  // +0x2f4
    int _2f8[7];
    int m_314;                  // +0x314
    int _318[7];
    int m_334;                  // +0x334
    int _338[7];
    int m_354;                  // +0x354
    int _358[3];
    float m_364;                // +0x364
    unsigned int m_flags;       // +0x368  sure: 2 = not in the world lists, 0x400 = set by PHS_DO_Create
    c_COM_ColMat *m_mat;        // +0x36c  sure: material of all faces
    c_COM_ColMat **m_faceMat;   // +0x370  sure: or one per face
    int m_nTri3;                // +0x374  sure: second face set
    s_PHS_tri3 *m_tri3;         // +0x378  sure
    c_COM_ColMat **m_tri3Mat;   // +0x37c  sure
    int m_nSph;                 // +0x380  sure: second sphere set
    s_sphere *m_sphs;           // +0x384  sure
    int *m_ref;                 // +0x388  sure: number of objects sharing the mesh arrays
    float m_38c;                // +0x38c  time since the last step
    float m_390;                // +0x390  length of a step, 0 = every frame
    float m_dens;               // +0x394  sure: density, default 2000
    float m_398;                // +0x398  sure: radius of a ball of that mass and density
    int m_39c;                  // +0x39c
    float m_3a0;                // +0x3a0  2 * m_radiusAll
    float m_3a4;                // +0x3a4  0.00025
    c_Vector3 m_3a8;            // +0x3a8
    unsigned char m_3b4;        // +0x3b4
    c_Vector3 m_3b8;            // +0x3b8  (0, 0, 1)
    float m_rot[9];             // +0x3c4  identity, guess: rotation
    c_Vector3 m_3e8;            // +0x3e8
    c_Vector3 m_3f4;            // +0x3f4
    int m_400, m_404;           // +0x400
    c_PHS_obj *m_next;          // +0x408  sure: list of the octree cell or of the outside objects
    c_PHS_obj *m_prev;          // +0x40c  sure
    c_PHS_obj *m_allNext;       // +0x410  sure: list of all objects of the world
    c_PHS_obj *m_allPrev;       // +0x414  sure
    c_PHS_cell *m_cell;         // +0x418  sure: 0 = outside of the world box
    int m_nChild;               // +0x41c  sure
    c_PHS_obj *m_parent;        // +0x420  sure
    c_PHS_obj **m_child;        // +0x424  sure
    int m_428;                  // +0x428  argument of the instance constructor
    s_Grid *m_grid;             // +0x42c  sure: faces
    s_Grid *m_grid3;            // +0x430  sure: second face set
    c_SPO_Walker *m_434;        // +0x434  sure: has a Release

    c_PHS_obj(c_PHS_do *d, int nExt, s_PHS_face **ext, int, int, int, float mass, float, c_Vector3 *center, int flags, c_COM_ColMat *mat,
              int nFace, c_Vector3 *corners, c_COM_ColMat **faceMat, int nTri3, c_Vector3 *tri3, c_COM_ColMat **tri3Mat, int nSph, s_sphere *sph,
              int *ref, s_sphere *own, float dens, int, float, float, c_Vector3 *, bool); // 0x100a73a0
    c_PHS_obj(c_PHS_do *d, c_PHS_obj *from, int flags, int a); // 0x100a8f30
    ~c_PHS_obj(); // 0x100aa660

    int AddForce(c_Vector3 p, float f); // 0x100aad10
    int AddForceW(c_Vector3 p, float f); // 0x100aad70
    int SetForceW(c_Vector3 p, float f, int i); // 0x100ab150
    c_PHS_obj *AddChild(c_PHS_obj *o); // 0x100ab4e0
    c_PHS_obj *RemoveChild(c_PHS_obj *o); // 0x100ab5c0
    int GetSphere(c_Vector3 *c, float *mass, float *r, int n); // 0x100ab720
    void SetSphere(c_Vector3 *c, float mass, float r, int n); // 0x100abb10
    int AddWheel(c_Vector3 *a, c_Vector3 *b, c_Vector3 *c, float d, float e, float, float g, float h, float i, float j, float k, float l,
                 float m, float n, float o, float p, unsigned char q, float r, float s, float t, float u); // 0x100abe20
};

// octree cell, 0x10 bytes
class c_PHS_cell {
public:
    c_PHS_obj *m_first;         // +0x00  sure: objects that do not fit into one child cell
    unsigned char m_mask;       // +0x04  sure: bit per existing child
    unsigned char m_num;        // +0x05  sure: number of bits in m_mask
    c_PHS_cell **m_child;       // +0x08  sure: m_num pointers in bit order
    c_PHS_cell *m_parent;       // +0x0c  sure

    c_PHS_cell() { m_first = 0; m_mask = 0; m_num = 0; m_child = 0; m_parent = 0; }
    ~c_PHS_cell() { FreeObjs(); m_mask = 0; m_num = 0; if (m_child) delete[] m_child; m_child = 0; m_parent = 0; }

    void FreeObjs()
    {
        while (m_first) {
            c_PHS_obj *o = m_first;
            m_first = o->m_next;
            delete o;
        }
    }
    void Clear()
    {
        FreeObjs();
        for (int i = 0; i < 8; i++)
            Remove(i);
    }
    void Unlink(c_PHS_obj *o)
    {
        if (m_first == o)
            m_first = o->m_next;
        if (o->m_prev)
            o->m_prev->m_next = o->m_next;
        if (o->m_next)
            o->m_next->m_prev = o->m_prev;
    }
    inline c_PHS_cell *Child(int i);
    // same without the local for the mask
    c_PHS_cell *ChildM(int i)
    {
        if (m_child && (m_mask & (1 << i))) {
            int k = 0;
            int n = 0;
            for (; k < i; k++)
                n += (m_mask & (1 << k)) >> k;
            return m_child[n];
        }
        return 0;
    }

    c_PHS_cell *Get(int i); // 0x100acce0
    c_PHS_cell *Add(int i); // 0x100aca00
    void Remove(int i); // 0x100acb80
};

inline c_PHS_cell *c_PHS_cell::Child(int i)
{
    if (m_child) {
        int mask = m_mask;
        if (mask & (1 << i)) {
            int k = 0;
            int n = 0;
            for (; k < i; k++)
                n += (mask & (1 << k)) >> k;
            return m_child[n];
        }
    }
    return 0;
}

// sounds of a rolling or driving material (snd\povrchy.txt), 0xc bytes
struct s_PHS_matsnd {
    int m_loop;                 // +0x00  sure: mat_loop, first number
    int m_loop2;                // +0x04  sure: mat_loop, second number
    int m_prior;                // +0x08  sure: mat_prior
};

struct s_PHS_Init { s_LogBox m_box; int m_depth; };

// the world, one global object g_10f1f658 (c_PHS_engine in log_sw17_1.cpp)
class fs_world {
public:
    void *m_tex0, *m_tex1;      // +0x0000  sure: debug drawing
    s_LogBox m_box;             // +0x0008  sure: extent of the octree
    unsigned int m_depth;       // +0x0020  sure: levels of the octree
    c_PHS_cell *m_root;         // +0x0024  sure
    c_PHS_obj *m_all;           // +0x0028  sure: m_allNext list
    c_PHS_obj *m_outside;       // +0x002c  sure: m_next list
    int m_30, m_34;             // +0x0030  really floats: x and y of the gravity vector, m_gravity is its z
    float m_gravity;            // +0x0038  -10, guess
    int m_snd[23][23];          // +0x003c  sure: snd\physics.txt, one value per pair of materials
    int m_snd2[23][23];         // +0x0880
    int m_snd3[23][23];         // +0x10c4
    int m_1908;                 // +0x1908
    int m_sndB[23][23];         // +0x190c  sure: snd\physics2.txt
    int m_sndB2[23][23];        // +0x2150
    int m_sndB3[23][23];        // +0x2994
    s_PHS_matsnd m_matSnd[23];  // +0x31d8  sure

    fs_world(); // 0x100acec0
    void Release(); // 0x100acf40
    void LoadSounds(); // 0x100ad2d0
    void ReindexMats(c_PHS_obj *o); // 0x100add30
    int Init(s_PHS_Init *p); // 0x100addd0
    // new object from a mesh, or as a copy of another one; put into the world lists unless flags & 2
    c_PHS_obj *Create(c_PHS_do *d, int nExt, s_PHS_face **ext, float mass, float f, c_Vector3 *center, int flags, c_COM_ColMat *mat, int nFace,
                      c_Vector3 *corners, c_COM_ColMat **faceMat, int nTri3, c_Vector3 *tri3, c_COM_ColMat **tri3Mat, int nSph, s_sphere *sph,
                      s_sphere *own, float dens, int q, float r, float t, c_Vector3 *u, bool s); // 0x100ade30
    c_PHS_obj *CreateCopy(c_PHS_do *d, c_PHS_obj *from, int flags, int a); // 0x100ae450
    int Remove(c_PHS_obj *o); // 0x100ae9b0
    void SetParent(c_PHS_obj *o, c_PHS_obj *parent); // 0x100aebe0
    void DrawObj(c_PHS_obj *o, bool a, bool b); // 0x100aec30
    void DrawCell(c_PHS_cell *c, bool a, bool b); // 0x100b07a0
    void Draw(bool a, bool b); // 0x100b0840
    int Step(float t); // 0x100b08c0
    c_Vector3 Accel(c_PHS_obj *o); // 0x100d2530
    void M_100d3090(c_PHS_obj *o); // 0x100d3090
    void M_100c93e0(c_PHS_obj *o, float t, c_Vector3 *d); // 0x100c93e0
    void M_100ca5b0(c_PHS_obj *o); // 0x100ca5b0
    bool M_100c6cd0(c_PHS_obj *o, int wheel); // 0x100c6cd0
    // moves o by d until the first hit; returns the free part of the way, 1 = no hit
    float MoveObj(c_PHS_obj *o, c_Vector3 d, c_Vector3 *hit, c_Vector3 *n, c_PHS_obj **other, c_PHS_obj **other2, c_COM_ColMat **mats); // 0x100b48e0
    float TurnObj(c_PHS_obj *o, float t, int a, int b, int c, int d, int e); // 0x100b6990
    void M_100be010(c_PHS_obj *o, c_Vector3 *hit, c_Vector3 *n, c_Vector3 *c, float d, float e, c_PHS_obj *other, c_PHS_obj *other2, c_COM_ColMat **mats); // 0x100be010
    void Relist(c_PHS_obj *o); // 0x100b3130
    bool NotRelated(c_PHS_obj *o, c_PHS_obj *other, c_PHS_obj *from); // 0x100b37f0
    void VertsToFaces(c_PHS_obj *o, bool tree); // 0x100b3c60
    void UpdateFaces(c_PHS_obj *o, bool tree); // 0x100b3870
    int GetFaces(c_PHS_obj *o, s_PHS_face **out, int flags); // 0x100b3e60
    int GetFacesSphere(c_PHS_obj *o, c_Vector3 *pos, float r, s_PHS_face **out, int flags); // 0x100b3f20
    int GetCollFaces(c_PHS_obj *o, c_Vector3 *pos, float r, s_PHS_face **out); // 0x100b4010
    float ApplyForces(c_PHS_obj *o, float dt); // 0x100b9500
    float MoveSphere(s_sphere *s, c_Vector3 *v, c_PHS_obj *o, c_Vector3 *hit, c_Vector3 *n); // 0x100bc0e0
    int GridFaces(c_PHS_obj *o, s_sphere *s, float r, s_PHS_face *out, int max); // 0x100bc520
    int GetSpheresNear(c_PHS_obj *o, c_Vector3 *pos, float r, s_sphere *out, c_PHS_obj **objs); // 0x100b4550
    int ObjectsInSphere(s_sphere *s, c_LogNode **out, unsigned int max, int flags); // 0x100b9ab0
    int CellInSphere(c_PHS_cell *c, s_sphere *s, c_LogNode **out, unsigned int max, int flags); // 0x100ba070
    int CellHitLine(c_PHS_cell *c, c_Vector3 *p, c_Vector3 *d, c_LogNode **out, unsigned int max, int flags); // 0x100bac40
    int HitFaces(c_PHS_obj *o, c_Vector3 *p, c_Vector3 *d, int *idx, float *t, c_Vector3 *n, int flags); // 0x100bb9d0
    int HitTris(s_PHS_tri3 *tri, unsigned int num, c_Vector3 *p, c_Vector3 *d, int *idx, float *t, c_Vector3 *n); // 0x100bbbf0
    int HitSpheres(s_sphere *s, unsigned int num, c_Vector3 *p, c_Vector3 *d, float *t, c_Vector3 *n, int *idx); // 0x100bbda0
    void GetSphereW(c_PHS_obj *o, s_sphere *s); // 0x100bbed0
    ulong ObjectsHitLine(c_Vector3 *p, c_Vector3 *d, c_LogNode **out, ulong max, ulong flags); // 0x100ba460
    bool SphereHitsFaces(c_PHS_obj *o, s_sphere *s, float r); // 0x100bcb40
    bool SphereInBox(c_PHS_obj *o, s_sphere *s, float r); // 0x100bcdd0
    void SetForceTree(c_PHS_obj *o, c_Vector3 *vel, c_Vector3 *p, float f, int i, bool clear, c_PHS_obj *from); // 0x100bdbf0
    void AddMomentum(c_PHS_obj *o, c_Vector3 *dir, c_Vector3 *pos, float f); // 0x100c1660
    void GetKinetics(c_PHS_obj *o, c_Vector3 *pos, float *mass, c_Vector3 *vel, int *num, float *f, c_Vector3 *p, c_Vector3 *acc); // 0x100c2a20
    void SetKinetics(c_PHS_obj *o, c_Vector3 *pos, float mass, c_Vector3 *vel, int num, float *f, c_Vector3 *p); // 0x100c2dd0
    bool GetChildren(c_PHS_obj *o, c_PHS_do **out, ulong *n); // 0x100c31b0
    bool GetObjFaces(c_PHS_obj *o, c_Vector3 *v, c_COM_ColMat **mat, ulong *n); // 0x100c3220
    int GetColSphere(c_PHS_obj *o, s_sphere *s, c_COM_ColMat **mat); // 0x100c3300
    bool GetNetInfo(c_PHS_obj *o, struct s_PHS_netinfo *p, ulong *size); // 0x100c3420
    bool SetNetInfo(c_PHS_obj *o, struct s_PHS_netinfo *p); // 0x100c3820
    bool SetNetInfo2(c_PHS_obj *o, struct s_PHS_netinfo *a, struct s_PHS_netinfo *b, float t); // 0x100c3a20
    bool SetRest(c_PHS_obj *o, bool rest); // 0x100c3c50
    void SetStatic(c_PHS_obj *o, struct s_PHS_static *a, struct s_PHS_static *b, float t); // 0x100c3d90
    void GetStatic(c_PHS_obj *o, struct s_PHS_static *s); // 0x100c44c0
    bool GetColFace(c_PHS_obj *o, int i, struct s_PHS_colface *f, c_COM_ColMat **mat); // 0x100c47b0
    bool GetColTri3(c_PHS_obj *o, int i, struct s_PHS_colface *f, c_COM_ColMat **mat); // 0x100c4af0
    bool GetColSph(c_PHS_obj *o, int i, s_sphere *s, c_COM_ColMat **mat); // 0x100c4e20
    int HitObject(c_PHS_obj *o, int second, c_Vector3 *p, c_Vector3 *d, float *t, c_COM_ColMat **mat, c_Vector3 *n, int *item, float r, int flags); // 0x100bb000
    bool LineHitsBox(c_PHS_obj *o, c_Vector3 *a, c_Vector3 *b, float r); // 0x100bd0f0
    int M_100d5d10(s_sphere *s); // 0x100d5d10
    int M_100d62b0(c_PHS_cell *c, s_sphere *s); // 0x100d62b0
    ulong M_100d4e10(c_PHS_obj *o, c_Vector3 *a, c_Vector3 *b, s_PHS_face *f, ulong n); // 0x100d4e10
    bool RestTest(c_PHS_obj *o, c_Vector3 p, c_Vector3 n, float dt, ulong *mats, int soft); // 0x100c1b60
    int HitItem(c_PHS_obj *o, int second, c_Vector3 *p, c_Vector3 *d, float *t, c_COM_ColMat **mat, c_Vector3 *n, int *item, float r); // 0x100c4ea0
    // box (lo, hi) that o sweeps while moving by d, in the object space given by inv
    void M_100d14d0(c_PHS_obj *o, c_Vector3 *d, c_Matrix *inv, c_Vector3 *hi, c_Vector3 *lo); // 0x100d14d0
    // drops the faces outside of the box, returns the new count
    int M_100d1220(s_PHS_face **f, int n, c_Matrix *inv, c_Vector3 *hi, c_Vector3 *lo); // 0x100d1220
    void M_100d1dd0(c_PHS_obj *o, c_Vector3 *d); // 0x100d1dd0
    // same as M_100d14d0 for turning during t seconds
    void M_100d1690(c_PHS_obj *o, float t, c_Vector3 *hi, c_Vector3 *lo); // 0x100d1690
    // sound of o hitting something at pos with the change of speed v; m0, m1: material numbers of both sides
    void M_100cf8d0(c_PHS_obj *o, c_Vector3 *pos, c_Vector3 *v, unsigned long m0, unsigned long m1); // 0x100cf8d0
    c_Vector3 M_100cc570(c_PHS_obj *o, c_Vector3 *a); // 0x100cc570

    // slip of a wheel on the ground, 0 while it is in the air
    float M_100cf3d0(c_PHS_obj *o, int wheel); // 0x100cf3d0
    float M_100cd890(c_PHS_obj *o, int wheel); // 0x100cd890

    bool OnGround(c_PHS_obj *o, int wheel); // inline
    c_Vector3 M_100c69e0(c_PHS_obj *o, int wheel); // 0x100c69e0  acceleration by one spring
    c_Vector3 M_100c6f20(c_PHS_obj *o); // 0x100c6f20  acceleration by all wheels
    c_Vector3 M_100cde90(c_PHS_obj *o, int wheel); // 0x100cde90  acceleration by motor, brakes and grip of one wheel
    int M_100c59a0(c_PHS_obj *o, int wheel); // 0x100c59a0
    c_Vector3 M_100c7210(c_PHS_obj *o); // 0x100c7210
    void M_100c8560(c_PHS_obj *o); // 0x100c8560
    c_Vector3 M_100caa10(c_PHS_obj *o); // 0x100caa10  turning (axis times speed) around the point the axles aim at
    void M_100c8b80(c_PHS_obj *o, float t); // 0x100c8b80
    void M_100c9020(c_PHS_obj *o, float t); // 0x100c9020

    bool SetWheel(c_PHS_obj *o, int id, c_Vector3 *a, c_Vector3 *b, c_Vector3 *c, float *d, float *e, float *f, float *g, float *h, float *i, float *j, float *k,
                  float *l, float *m, float *n, float *p, float *q, unsigned char *r, float *s, float *t, float *u, float *v); // 0x100cef10
    bool GetWheel(c_PHS_obj *o, int id, c_Vector3 *a, c_Vector3 *b, c_Vector3 *c, float *d, float *e, float *f, float *g, float *h, float *i, float *j, float *k,
                  float *l, float *m, float *n, float *p, float *q, unsigned char *r, float *s, float *t, float *u, float *v); // 0x100cf120

    // out of the list of all objects, all motion cleared
    __forceinline void Stop(c_PHS_obj *o)
    {
        o->m_4 = 1;
        if (m_all == o)
            m_all = o->m_allNext;
        if (o->m_allPrev)
            o->m_allPrev->m_allNext = o->m_allNext;
        if (o->m_allNext)
            o->m_allNext->m_allPrev = o->m_allPrev;
        o->m_allNext = 0;
        o->m_allPrev = 0;
        o->m_90.x = 0;
        o->m_90.y = 0;
        o->m_90.z = 0;
        o->m_nForce = 0;
        o->m_1e0 = 1.0f;
    }
    // back into the list of all objects
    void Wake(c_PHS_obj *o)
    {
        o->m_4 = 0;
        o->m_allPrev = 0;
        o->m_allNext = m_all;
        if (m_all)
            m_all->m_allPrev = o;
        m_all = o;
        o->m_1f4 = 0;
        o->m_1f8.x = -1e20f;
        o->m_1f8.y = -1e20f;
        o->m_1f8.z = -1e20f;
        o->m_90.x = 0;
        o->m_90.y = 0;
        o->m_90.z = 0;
        o->m_nForce = 0;
    }
};

// inverse by LU decomposition
__forceinline c_Matrix PHS_Inverse(const c_Matrix &src)
{
    c_Matrix m = src;
    c_Matrix r;
    int idx[4];
    float col[4];
    float d;
    LOG_100a3180(&m, idx, &d);
    for (int i = 0; i < 4; i++) {
        memset(col, 0, sizeof(col));
        col[i] = 1.0f;
        LOG_100250a0(&m, idx, col);
        for (int j = 0; j < 4; j++)
            r.m[j * 4 + i] = col[j];
    }
    return r;
}

// point times matrix with the division by w (inline copy of 0x10012a70)
__forceinline c_Vector3 PHS_MulCoord(const c_Vector3 &v, const c_Matrix &m)
{
    c_Vector3 r;
    float w = 1.0f / (m.m[3] * v.x + m.m[7] * v.y + m.m[11] * v.z + m.m[15]);
    r.x = (m.m[0] * v.x + m.m[4] * v.y + m.m[8] * v.z + m.m[12]) * w;
    r.y = (m.m[1] * v.x + m.m[5] * v.y + m.m[9] * v.z + m.m[13]) * w;
    r.z = (m.m[2] * v.x + m.m[6] * v.y + m.m[10] * v.z + m.m[14]) * w;
    return r;
}

// same through a local alias pointer: the terms are evaluated in another order (this one matches more often)
__forceinline c_Vector3 PHS_MulCoordP(const c_Vector3 &vv, const c_Matrix &m)
{
    const c_Vector3 *v = &vv;
    float w = 1.0f / (m.m[3] * v->x + m.m[7] * v->y + m.m[11] * v->z + m.m[15]);
    c_Vector3 r;
    r.x = (m.m[0] * v->x + m.m[4] * v->y + m.m[8] * v->z + m.m[12]) * w;
    r.y = (m.m[1] * v->x + m.m[5] * v->y + m.m[9] * v->z + m.m[13]) * w;
    r.z = (m.m[2] * v->x + m.m[6] * v->y + m.m[10] * v->z + m.m[14]) * w;
    return r;
}

// state sent over the network (size 0x25 + 4 + 16 per force point; without them while at rest)
#pragma pack(push, 1)
struct s_PHS_netinfo {
    unsigned char m_rest;       // +0x00  sure: c_PHS_obj::m_4
    float m_rot[3];             // +0x01  sure
    float m_pos[3];             // +0x0d  sure
    float m_vel[3];             // +0x19  sure: c_PHS_obj::m_90
    float m_nForce;             // +0x25  sure
    float m_force[1];           // +0x29  sure: per force point its value and x, y, z
};
#pragma pack(pop)

// s_PHS_do_static: place of an object at rest
struct s_PHS_static {
    int m_0;
    c_Vector3 m_pos;            // +0x04  sure
    c_Vector3 m_rot;            // +0x10  sure
};

// world space collision triangle for the callers outside of the engine
struct s_PHS_colface {
    c_Vector3 m_v[3];           // +0x00  sure
    c_Vector3 m_n;              // +0x24  sure: unit normal
    float m_d;                  // +0x30  sure: m_n * m_v[0]
};

// Vector helpers in several equivalent forms: arguments by value or by reference and the way of the temporaries decide which x87
// code the compiler makes, so each call site uses the form that comes closest to the original.
__forceinline c_Vector3 V_Make(float x, float y, float z)
{
    c_Vector3 r;
    r.x = x;
    r.y = y;
    r.z = z;
    return r;
}

__forceinline c_Vector3 V_Add(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

__forceinline c_Vector3 V_AddR(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

__forceinline c_Vector3 V_AddV(c_Vector3 a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

__forceinline c_Vector3 V_AddM(const c_Vector3 &a, const c_Vector3 &b) { return V_Make(a.x + b.x, a.y + b.y, a.z + b.z); }

__forceinline c_Vector3 V_Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

__forceinline c_Vector3 V_SubR(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

__forceinline c_Vector3 V_SubV(c_Vector3 a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

__forceinline c_Vector3 V_SubM(const c_Vector3 &a, const c_Vector3 &b) { return V_Make(a.x - b.x, a.y - b.y, a.z - b.z); }

__forceinline c_Vector3 V_Mul(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    return r;
}

__forceinline c_Vector3 V_MulK(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = f * a.x;
    r.y = f * a.y;
    r.z = f * a.z;
    return r;
}

__forceinline c_Vector3 V_MulV(c_Vector3 a, float f)
{
    c_Vector3 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    return r;
}

__forceinline c_Vector3 V_MulM(const c_Vector3 &a, float f) { return V_Make(a.x * f, a.y * f, a.z * f); }

__forceinline float V_Dot(const c_Vector3 &a, c_Vector3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
__forceinline float V_DotR(const c_Vector3 &a, const c_Vector3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
__forceinline float V_DotL(c_Vector3 a, c_Vector3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
__forceinline float V_DotP(const c_Vector3 *a, const c_Vector3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }
__forceinline float V_Len3(float x, float y, float z) { return (float)sqrt(x * x + y * y + z * z); }
__forceinline float V_Len(c_Vector3 v) { return (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z); }
__forceinline float V_LenR(const c_Vector3 &v) { return (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z); }
__forceinline float V_LenX(const c_Vector3 &v) { return V_Len3(v.x, v.y, v.z); }

__forceinline c_Vector3 V_Cross(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

__forceinline c_Vector3 V_CrossV(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

__forceinline void V_Scale(c_Vector3 *v, float f)
{
    v->x *= f;
    v->y *= f;
    v->z *= f;
}

__forceinline void V_Norm(c_Vector3 *v)
{
    float l = (float)sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
    if (l > 0.0f)
        V_Scale(v, 1.0f / l);
}

__forceinline void V_NormX(c_Vector3 *v)
{
    float l = V_Len3(v->x, v->y, v->z);
    if (l > 0.0f)
        V_Scale(v, 1.0f / l);
}

__forceinline void V_NormK(c_Vector3 *v)
{
    float l = (float)sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
    if (l > 0.0f) {
        l = 1.0f / l;
        v->x = l * v->x;
        v->y = l * v->y;
        v->z = l * v->z;
    }
}

__forceinline void V_NormM(c_Vector3 *v)
{
    float l = (float)sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
    if (l > 0.0f)
        *v = V_Mul(*v, 1.0f / l);
}

// *a += b, *a -= b, through a copy of b
__forceinline void V_Inc(c_Vector3 *a, c_Vector3 b) { a->x += b.x; a->y += b.y; a->z += b.z; }
__forceinline void V_Dec(c_Vector3 *a, c_Vector3 b) { a->x -= b.x; a->y -= b.y; a->z -= b.z; }

// *a = b, by single words, through a copy, as floats
__forceinline void V_Set(c_Vector3 *a, const c_Vector3 &b) { *a = b; }
__forceinline void V_SetV(c_Vector3 *a, c_Vector3 b) { *a = b; }
__forceinline void V_SetW(c_Vector3 *a, const c_Vector3 &b) { a->x = b.x; a->y = b.y; a->z = b.z; }
__forceinline void V_SetM(c_Vector3 *a, const c_Vector3 &b) { *a = V_Make(b.x, b.y, b.z); }
// *v = (x, y, z)
__forceinline void V_Put(c_Vector3 *v, float x, float y, float z) { v->x = x; v->y = y; v->z = z; }
__forceinline void V_PutM(c_Vector3 *v, float x, float y, float z) { *v = V_Make(x, y, z); }

// point times matrix, the forms of PHS_MulCoord
__forceinline c_Vector3 V_Point(const c_Vector3 &vv, const c_Matrix &m) { return PHS_MulCoordP(vv, m); }
__forceinline c_Vector3 V_PointC(const c_Vector3 &v, const c_Matrix &m) { return PHS_MulCoord(v, m); }
__forceinline c_Vector3 V_PointM(const c_Vector3 &vv, const c_Matrix &mm)
{
    const c_Matrix *m = &mm;
    const c_Vector3 *v = &vv;
    float w = 1.0f / (m->m[3] * v->x + m->m[7] * v->y + m->m[11] * v->z + m->m[15]);
    c_Vector3 r;
    r.x = (m->m[0] * v->x + m->m[4] * v->y + m->m[8] * v->z + m->m[12]) * w;
    r.y = (m->m[1] * v->x + m->m[5] * v->y + m->m[9] * v->z + m->m[13]) * w;
    r.z = (m->m[2] * v->x + m->m[6] * v->y + m->m[10] * v->z + m->m[14]) * w;
    return r;
}
__forceinline c_Vector3 V_PointV(c_Vector3 v, const c_Matrix &m)
{
    c_Vector3 r;
    float w = 1.0f / (m.m[3] * v.x + m.m[7] * v.y + m.m[11] * v.z + m.m[15]);
    r.x = (m.m[0] * v.x + m.m[4] * v.y + m.m[8] * v.z + m.m[12]) * w;
    r.y = (m.m[1] * v.x + m.m[5] * v.y + m.m[9] * v.z + m.m[13]) * w;
    r.z = (m.m[2] * v.x + m.m[6] * v.y + m.m[10] * v.z + m.m[14]) * w;
    return r;
}

// position in a matrix, the null pointer gives (0, 0, 0)
__forceinline c_Vector3 V_MatPos(const c_Matrix *m)
{
    c_Vector3 r;
    if (!m) {
        memset(&r, 0, sizeof(r));
        return r;
    }
    float w = 1.0f / m->m[15];
    r.x = w * m->m[12];
    r.y = w * m->m[13];
    r.z = w * m->m[14];
    return r;
}

// rotation (euler angles), scale and position as a matrix, inline copy of LOG_10006b60
__forceinline void V_Euler(float *m, float rx, float ry, float rz, float sx, float sy, float sz, float px, float py, float pz)
{
    float cx = (float)cos(rx);
    float cy = (float)cos(ry);
    float cz = (float)cos(rz);
    float nx = (float)sin(rx);
    float ny = (float)sin(ry);
    float nz = (float)sin(rz);
    m[0] = cz * cy * sx;
    m[1] = -nz * cy * sx;
    m[2] = ny * sx;
    m[3] = 0;
    m[4] = (ny * nx * cz + nz * cx) * sy;
    float t = nz * ny;
    m[5] = cz * cx * sy - nx * sy * t;
    m[6] = -nx * cy * sy;
    m[7] = 0;
    m[8] = nz * nx * sz - ny * cz * cx * sz;
    m[9] = (cx * t + nx * cz) * sz;
    m[10] = cy * cx * sz;
    m[11] = 0;
    m[12] = px;
    m[13] = py;
    m[14] = pz;
    m[15] = 1.0f;
}

// c_LogNode::GetMat with this inline copy for a node with a parent, and with ROOT also for one without
#define V_TRS(n) n->m_trs->m_rot.x, n->m_trs->m_rot.y, n->m_trs->m_rot.z, n->m_trs->m_scale.x, n->m_trs->m_scale.y, n->m_trs->m_scale.z, \
                 n->m_trs->m_pos.x, n->m_trs->m_pos.y, n->m_trs->m_pos.z
#define V_NODE(name, ROOT) \
__forceinline c_Matrix &name(c_LogNode *n) \
{ \
    if (!(n->m_flags & 2) && ((n->m_flags & 4) || (n->m_parent && n->m_parent->M_10008790()))) { \
        for (unsigned int i = 0; i < n->m_num; i++) \
            *n->m_childFlags[i] |= 4; \
        n->m_flags &= ~4; \
        if (n->m_parent) { \
            c_Matrix t; \
            if (n->m_trs) { \
                V_Euler(t.m, V_TRS(n)); \
                n->m_mat = LOG_10005920(n->m_parent->M_100087b0(), t); \
            } else { \
                n->m_mat = LOG_10005920(n->m_parent->M_100087b0(), *n->m_local); \
            } \
        } else { \
            if (n->m_trs) \
                ROOT; \
            else \
                n->m_mat = *n->m_local; \
        } \
    } \
    return n->m_mat; \
}
V_NODE(V_NodeMat, LOG_10006b60(&n->m_mat, V_TRS(n)))
V_NODE(V_NodeMatB, V_Euler(n->m_mat.m, V_TRS(n)))

#endif
