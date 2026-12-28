// logs.dll: debug drawing of a node's axes (six arrows of length 3 with cross strokes).
#include <math.h>
#include <string.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;

    c_Vector3() {}
    c_Vector3 Sub(c_Vector3 b); // 0x10010ec0
};

class c_Matrix {
public:
    float m[16];
};

class c_LogNode {
public:
    c_LogNode *m_parent;        // +0x00
    int _04[2];
    c_Matrix m_mat;             // +0x0c

    c_Matrix M_100087b0(); // 0x100087b0
};

c_Vector3 LOG_10010810(c_Matrix *m); // 0x10010810

class c_RenDev {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26();
    virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36();
    virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41();
    virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46();
    virtual void v47(); virtual void v48(); virtual void v49();
    virtual void DrawPrim(void *v, int n, ulong fvf, int type, int a, int b, int c, int d); // +0xc8
    virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60();
    virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65();
    virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70();
    virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75();
    virtual void SetWorldMatrix(void *m); // +0x130
};
extern c_RenDev *g_1036f8a0;

struct s_Vtx94 {
    c_Vector3 m_p;
    ulong m_color;
};

static __forceinline c_Vector3 Add94(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static __forceinline c_Vector3 Minus94(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static __forceinline c_Vector3 Mul94(const c_Vector3 &a, float f)
{
    c_Vector3 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    return r;
}

// STUB: LOGS 0x10010940 temporaries of the vector sums are laid out differently
void LOG_10010940(c_LogNode *nod)
{
    nod->M_100087b0();
    c_Vector3 pos = LOG_10010810(&nod->m_mat);
    s_Vtx94 v[256];
    int n = 0;

    for (unsigned int i = 0; i < 6; i++) {
        c_Vector3 dir;
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 0.0f;
        c_Vector3 side[2];
        memset(side, 0, sizeof(side));
        switch (i) {
        case 0:
            dir.z = 1.0f;
            side[0].x = 0.1f;
            side[1].y = 0.1f;
            break;
        case 1:
            dir.z = -1.0f;
            break;
        case 2:
            dir.x = 1.0f;
            side[0].y = 0.1f;
            side[1].z = 0.1f;
            break;
        case 3:
            dir.x = -1.0f;
            break;
        case 4:
            dir.y = 1.0f;
            side[0].x = 0.1f;
            side[1].z = 0.1f;
            break;
        case 5:
            dir.y = -1.0f;
            break;
        }
        v[n].m_p = pos;
        v[n].m_color = 0xffbb00bb;
        n++;
        v[n].m_p = Add94(pos, Mul94(dir, 3.0f));
        v[n].m_color = 0xffbb00bb;
        n++;

        float t = 0.5f;
        do {
            s_Vtx94 *p = &v[n];
            n += 4;
            for (int k = 0; k < 2; k++, p += 2) {
                if (fmod(t, 1.0) > 0.1f) {
                    c_Vector3 h = Mul94(side[k], 0.5f);
                    c_Vector3 d = Mul94(dir, t);
                    p[0].m_p = Add94(Add94(pos, d), h);
                    p[1].m_p = Minus94(Add94(pos, d), h);
                    p[1].m_color = 0xb0bb00bb;
                    p[0].m_color = 0xb0bb00bb;
                } else {
                    c_Vector3 s = side[k];
                    c_Vector3 d = Mul94(dir, t);
                    p[0].m_p = Add94(s, Add94(pos, d));
                    p[1].m_p = Add94(pos, d).Sub(side[k]);
                    p[1].m_color = 0xffbb00bb;
                    p[0].m_color = 0xffbb00bb;
                }
            }
            t += 0.5f;
        } while (t < 3.1f);
    }
    g_1036f8a0->SetWorldMatrix(0);
    g_1036f8a0->DrawPrim(v, (unsigned int)n >> 1, 0x42, 2, 0, 6, 1, 1);
}
