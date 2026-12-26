// logs.dll: RSA private key (Crypto++ 1.x InvertibleRSAFunction): key files.
#include <windows.h>
#include <stdio.h>
#include <string.h>

typedef unsigned int uint;

struct s_SecBlock {             // big number, 16 bit units
    uint m_size;                // +0x00
    unsigned short *m_ptr;      // +0x04

    inline void Set(unsigned char *in, uint len)
    {
        if (len <= m_size) {
            memset(m_ptr, 0, m_size * 2);
            memcpy(m_ptr, in, len);
        }
    }
};

// copies the bytes of a number without the leading zeros; *len: size of the buffer, then the length
static inline void GetBytes(uint size, unsigned char *p, unsigned char *out, uint *len)
{
    uint i = size * 2 - 1;
    while (i > 0 && !p[i])
        i--;
    i++;
    if (i <= *len)
        memcpy(out, p, i);
    *len = i;
}

void *BF_FileOpen(char *name, unsigned long mode, int flag); // 0x1001a120
void BF_FileClose(void *f); // 0x1001a2c0
unsigned long BF_FileRead(void *f, void *buf, unsigned long n); // 0x1001a7a0
void COM_CreateDirForFile(char *path); // 0x10138f40

class c_LogPubKey {
public:
    int _00[3];
    s_SecBlock m_pubN;          // +0x0c
    s_SecBlock m_pubE;          // +0x14
    int m_1c;                   // +0x1c
    int _20;
    s_SecBlock m_d;             // +0x24
    s_SecBlock m_p;             // +0x2c
    s_SecBlock m_q;             // +0x34
    s_SecBlock m_dp;            // +0x3c
    s_SecBlock m_dq;            // +0x44
    s_SecBlock m_u;             // +0x4c

    void Save(char *a, char *b);
};

class c_InvRSA {
public:
    int _00[7];
    int m_1c;                   // +0x1c
    int _20;
    s_SecBlock m_d;             // +0x24
    s_SecBlock m_p;             // +0x2c
    s_SecBlock m_q;             // +0x34
    s_SecBlock m_dp;            // +0x3c
    s_SecBlock m_dq;            // +0x44
    s_SecBlock m_u;             // +0x4c

    int Load(char *name);
};

#define SAVE(B) \
    len = 0x400; \
    GetBytes(B.m_size, (unsigned char *)B.m_ptr, buf, &len); \
    fwrite(&len, 1, 1, f); \
    fwrite(buf, 1, len, f);

// FUNCTION: LOGS 0x100f02d0
void c_LogPubKey::Save(char *a, char *b)
{
    unsigned char buf[0x400];
    uint len;
    SetFileAttributesA(a, FILE_ATTRIBUTE_NORMAL);
    COM_CreateDirForFile(a);
    FILE *f = fopen(a, "wb");
    SAVE(m_d)
    SAVE(m_p)
    SAVE(m_q)
    SAVE(m_dp)
    SAVE(m_dq)
    SAVE(m_u)
    fwrite(&m_1c, 1, 4, f);
    fclose(f);
    SetFileAttributesA(b, FILE_ATTRIBUTE_NORMAL);
    COM_CreateDirForFile(b);
    f = fopen(b, "wb");
    SAVE(m_pubN)
    SAVE(m_pubE)
    fwrite(&m_1c, 1, 4, f);
    fclose(f);
}

#define LOAD(B) \
    BF_FileRead(f, &len, 1); \
    BF_FileRead(f, buf, len); \
    B.Set(buf, len);

// FUNCTION: LOGS 0x100f0680
int c_InvRSA::Load(char *name)
{
    void *f = BF_FileOpen(name, 0, 0);
    if (!f)
        return 0;
    unsigned char buf[0x400];
    uint len = 0;
    LOAD(m_d)
    LOAD(m_p)
    LOAD(m_q)
    LOAD(m_dp)
    LOAD(m_dq)
    LOAD(m_u)
    BF_FileRead(f, &m_1c, 4);
    BF_FileClose(f);
    return 1;
}
