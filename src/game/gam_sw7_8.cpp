// Swarm 7, part 8: key track searches.
class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3 Add(c_Vector3 b);                     // 0x10020a10
};
struct s_ED_key {
    int m_0;
    c_Vector3 m_4;
    c_Vector3 m_10;
    c_Vector3 m_1c;
    float m_28;
    int m_2c;
};
struct s_ED_ang { int m_0; c_Vector3 m_4; int m_10; };
int ED_KeyAdd(s_ED_key *a, s_ED_key *b, s_ED_key *out); // 0x1002a650
struct s_ED_keyArr { s_ED_key **m_0; unsigned int m_4; unsigned int m_8; };
struct s_ED_angArr { s_ED_ang **m_0; unsigned int m_4; unsigned int m_8; };
class c_ED_tracks {
public:
    int _000[64];
    s_ED_key m_100;
    int _130[12];
    s_ED_ang m_160;
    int _174[5];
    int m_188;
    int m_18c;
    int _190[5];
    int m_1a4;
    int _1a8[2];
    s_ED_keyArr m_1b0;
    s_ED_angArr m_1bc;
    int Near(int frame, s_ED_key *out, int dir);    // 0x10026090
    void KeyBase(s_ED_key *k) { if (k) *k = m_100; }
};
inline int ED_KeyAddI(s_ED_key *a, s_ED_key *b, s_ED_key *out)
{
    if (a && b && out) {
        out->m_28 = a->m_28 + b->m_28;
        c_Vector3 v;
        v.x = a->m_4.x + b->m_4.x;
        v.y = a->m_4.y + b->m_4.y;
        v.z = a->m_4.z + b->m_4.z;
        out->m_4 = v;
        out->m_10 = b->m_10.Add(a->m_10);
        out->m_1c = b->m_1c.Add(a->m_1c);
        return 1;
    }
    return 0;
}

// STUB: GAME 0x10026090 register allocation (this in ebx) and block order
int c_ED_tracks::Near(int frame, s_ED_key *out, int dir)
{
    s_ED_key k;
    int i;
    switch (dir) {
    case 2:
        for (i = 0; i < (int)m_1b0.m_8; i++) {
            if (&k && i < m_1b0.m_8) {
                s_ED_key b;
                k = *m_1b0.m_0[i];
                KeyBase(&b);
                ED_KeyAddI(&k, &b, &k);
            }
            if (k.m_0 > frame)
                goto found;
        }
        break;
    case 1:
        for (i = m_1b0.m_8 - 1; i >= 0; i--) {
            if (&k && i < m_1b0.m_8) {
                s_ED_key b;
                k = *m_1b0.m_0[i];
                KeyBase(&b);
                ED_KeyAdd(&k, &b, &k);
            }
            if (k.m_0 <= frame)
                goto found;
        }
        break;
    }
    return 0x80000002;
found:
    if (out)
        *out = k;
    return k.m_0;
}
