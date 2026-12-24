// logs.dll: the vertices around a triangle that belong to its neighbours (triangle strips).

struct s_STtri {                // 0x10 bytes
    int m_v[3];                 // +0x00
    int m_on;                   // +0x0c
};

struct s_STadj {                // 0x10 bytes
    int m_0;
    int m_n[3];                 // +0x04  neighbour across each edge, -1 = none
};

struct s_STmesh {
    int m_0;
    s_STadj *m_adj;             // +0x04
};

class c_STgen {
public:
    int _00[2];
    s_STtri *m_tri;             // +0x08
    int _0c[3];
    s_STmesh *m_mesh;           // +0x18

    __forceinline int Cur(int s, int t)
    {
        if (m_mesh->m_adj[s].m_n[0] == t)
            return m_tri[s].m_v[0];
        if (m_mesh->m_adj[s].m_n[1] == t)
            return m_tri[s].m_v[1];
        return m_tri[s].m_v[2];
    }
    __forceinline int Next(int s, int t)
    {
        if (m_mesh->m_adj[s].m_n[0] == t)
            return m_tri[s].m_v[1];
        if (m_mesh->m_adj[s].m_n[1] == t)
            return m_tri[s].m_v[2];
        return m_tri[s].m_v[0];
    }
    __forceinline int On(int s) { return s >= 0 && m_tri[s].m_on; }

    void M_1004e220(int t, int *a, int *b, int *c);
};

// STUB: LOGS 0x1004e220 register allocation; emutest OK 94/94 branches
void c_STgen::M_1004e220(int t, int *a, int *b, int *c)
{
    int n0 = m_mesh->m_adj[t].m_n[0];
    if (On(n0)) {
        if (On(m_mesh->m_adj[t].m_n[1])) {
            if (On(m_mesh->m_adj[t].m_n[2])) {
                *a = Next(n0, t);
                *b = Cur(n0, t);
                *c = Cur(m_mesh->m_adj[t].m_n[1], t);
            } else {
                *a = Next(n0, t);
                *b = Cur(n0, t);
                *c = Cur(m_mesh->m_adj[t].m_n[1], t);
            }
        } else if (On(m_mesh->m_adj[t].m_n[2])) {
            *a = Next(n0, t);
            *b = Cur(n0, t);
            *c = Next(m_mesh->m_adj[t].m_n[2], t);
        } else {
            *a = Next(n0, t);
            *b = Cur(n0, t);
            *c = -1;
        }
    } else {
        int n1 = m_mesh->m_adj[t].m_n[1];
        if (On(n1)) {
            int n2 = m_mesh->m_adj[t].m_n[2];
            if (On(n2)) {
                *a = Cur(n2, t);
                *b = Next(m_mesh->m_adj[t].m_n[1], t);
                *c = Cur(m_mesh->m_adj[t].m_n[1], t);
            } else {
                *a = -1;
                *b = Next(n1, t);
                *c = Cur(n1, t);
            }
        } else {
            int n2 = m_mesh->m_adj[t].m_n[2];
            if (On(n2)) {
                *a = Cur(n2, t);
                *b = -1;
                *c = Next(n2, t);
            } else {
                *a = -1;
                *b = -1;
                *c = -1;
            }
        }
    }
}
