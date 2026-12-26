// logs.dll: scene graph helpers: removing bad objects, matrix product, finding a duplicated node.
#include <string.h>

class c_Matrix {
public:
    float m[16];
};

class c_LogMat4 : public c_Matrix {
public:
    c_LogMat4() {}
    c_LogMat4 Mult(const c_Matrix &b);
};

struct s_robjPart {
    unsigned int m_id;          // +0x00
    int _04[4];
    unsigned long *m_flags;     // +0x14
    int _18;
};

class c_Robj {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10();
    virtual void v14(); virtual void v18();
    virtual unsigned int GetCount(int a, int b); // +0x1c
    virtual void GetPart(s_robjPart *p); // +0x20
    int _04[6];
    int m_1c;                   // +0x1c
};

struct s_NOD {
    s_NOD *m_parent;            // +0x00
    void *m_pos;                // +0x04
    char m_name[64];            // +0x08
    int _48[8];
    unsigned int m_nChild;      // +0x68
    s_NOD **m_child;            // +0x6c
    int _70[3];
    unsigned long m_type;       // +0x7c
    c_Robj *m_data;             // +0x80
};

struct s_NodDup {
    s_NOD *m_root;              // +0x00
    unsigned int m_n;           // +0x04
    int _08;
    s_NOD **m_nod;              // +0x0c
};

extern int g_1022c638[1000];

void LG(unsigned long level, char *fmt, ...);
void COM_message(char *fmt, ...);
void BES_ReleaseNOD(s_NOD *n);

// STUB: LOGS 0x100121b0 order of the argument setup before GetPart
void LOG_100121b0(s_NOD *n)
{
    for (unsigned int i = 0; i < n->m_nChild; i++) {
        s_NOD *c = n->m_child[i];
        if (c->m_type == 1) {
            c_Robj *o = c->m_data;
            if (o->m_1c) {
                if (o->GetCount(0, 0) <= 0)
                    goto recurse;
                s_robjPart part;
                s_robjPart *pp = &part;
                pp->m_id = 0;
                o->GetPart(pp);
                if (!(*part.m_flags & 2))
                    goto recurse;
            } else
                LG(2, "Invalid obj: %s", c->m_name);
            LG(1, "Delete object, parent: %x  (%s)", n, n->m_child[i]->m_name);
            BES_ReleaseNOD(n->m_child[i]);
            --n->m_nChild;
            for (unsigned int j = i; j < n->m_nChild; j++)
                n->m_child[j] = n->m_child[j + 1];
            i--;
            continue;
        }
    recurse:
        LOG_100121b0(n->m_child[i]);
    }
}

// FUNCTION: LOGS 0x100129e0
c_LogMat4 c_LogMat4::Mult(const c_Matrix &b)
{
    c_LogMat4 r;
    memset(&r, 0, sizeof(r));
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            for (int k = 0; k < 4; k++)
                r.m[i * 4 + j] += m[i * 4 + k] * b.m[k * 4 + j];
    return r;
}

// FUNCTION: LOGS 0x10012c90
int LOG_10012c90(void *p)
{
    s_NodDup *d = (s_NodDup *)p;
    unsigned int n = 0;
    for (unsigned int i = 0; i < d->m_n; i++) {
        while (d->m_nod[i]->m_type != 0x12) {
            s_NOD *c = d->m_nod[i];
            unsigned int k;
            for (k = 0; k < c->m_parent->m_nChild; k++)
                if (c->m_parent->m_child[k] == c)
                    break;
            if (k == c->m_parent->m_nChild) {
                COM_message("ERROR: BES_SearchForNOD() - duplication mismatch!");
                return 0;
            }
            if (n == 1000) {
                COM_message("ERROR: BES_SearchForNOD() - stack overflow!");
                return 0;
            }
            g_1022c638[n] = k;
            d->m_nod[i] = d->m_nod[i]->m_parent;
            n++;
        }
        d->m_nod[i] = d->m_root;
        while (n > 0) {
            n--;
            d->m_nod[i] = d->m_nod[i]->m_child[g_1022c638[n]];
        }
    }
    return 1;
}
