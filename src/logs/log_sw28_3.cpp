// logs.dll: CryptoAPI hashes and signed certificates (CRPT_*).
#define _WIN32_WINNT 0x0400
#include <windows.h>
#include <wincrypt.h>
#include <stdio.h>
#include <string.h>

struct s_BF_FindFile {
    int _00[4];
};

extern HANDLE g_110cb9f0;
extern HCRYPTPROV g_1036d874;

void *BF_FileOpen(char *name, unsigned long mode, int flag); // 0x1001a120
void BF_FileClose(void *f); // 0x1001a2c0
unsigned __int64 BF_FileSize(void *f); // 0x1001a4e0
unsigned long BF_FileRead(void *f, void *buf, unsigned long n); // 0x1001a7a0
unsigned __int64 BF_FileSize(char *name); // 0x1001c780
char *BF_FindFirstFile(char *path, int mode, s_BF_FindFile *ff); // 0x1001cb70
char *BF_FindNextFile(s_BF_FindFile *ff); // 0x1001d4b0
void COM_CreateDirForFile(char *path); // 0x10138f40

class c_LogPrivKey {
public:
    virtual ~c_LogPrivKey();
    unsigned long DeCrypt(unsigned char *in, void *out, unsigned long n); // 0x100f0aa0
};

class c_LogPubKey {
public:
    virtual ~c_LogPubKey();
    void EnCrypt(void *in, unsigned long n, void *out, unsigned long *outLen); // 0x100f0a10
    void Save(char *a, char *b); // 0x100f02d0
};

class c_CRPT_Key {
public:
    c_LogPrivKey *m_0;          // +0x00
    c_LogPubKey *m_4;           // +0x04
    c_CRPT_Key() { m_4 = 0; m_0 = 0; }
    int Generate(); // 0x100442e0
    int Load(char *name, int pub); // 0x100444a0
    void Release()
    {
        if (m_4) {
            delete m_4;
            m_4 = 0;
        }
        if (m_0) {
            delete m_0;
            m_0 = 0;
        }
    }
    int Save(char *a, char *b)
    {
        if (!m_4)
            return 0;
        m_4->Save(a, b);
        return 1;
    }
};

static inline int Init()
{
    if (!g_1036d874) {
        if (!CryptAcquireContextA(&g_1036d874, "HB", "Microsoft Enhanced Cryptographic Provider v1.0", PROV_RSA_FULL, 0)) {
            if (!CryptAcquireContextA(&g_1036d874, "HB", "Microsoft Enhanced Cryptographic Provider v1.0", PROV_RSA_FULL, CRYPT_NEWKEYSET)) {
                g_1036d874 = 0;
                return 0;
            }
        }
    }
    return 1;
}

// FUNCTION: LOGS 0x10043110
int CRPT_Init()
{
    return Init();
}

// FUNCTION: LOGS 0x10043160
int CRPT_Release()
{
    if (g_1036d874) {
        int r = CryptReleaseContext(g_1036d874, 0);
        g_1036d874 = 0;
        return r;
    }
    return 1;
}

static inline int HashData(unsigned char *data, unsigned long n, unsigned char *hash)
{
    HCRYPTHASH h;
    DWORD size, len;
    int ok;
    if (!CryptCreateHash(g_1036d874, CALG_SHA, 0, 0, &h))
        return 0;
    ok = 0;
    if (CryptHashData(h, data, n, 0)) {
        len = 4;
        if (CryptGetHashParam(h, HP_HASHSIZE, (BYTE *)&size, &len, 0) && size == 20) {
            if (CryptGetHashParam(h, HP_HASHVAL, hash, &size, 0) && size == 20)
                ok = 1;
        }
    }
    CryptDestroyHash(h);
    return ok;
}

static inline int GetHash(unsigned char *data, unsigned long n, unsigned char *hash)
{
    Init();
    if (!g_1036d874)
        return 0;
    return HashData(data, n, hash);
}

// FUNCTION: LOGS 0x10043190
int CRPT_GetHash(unsigned char *data, unsigned long n, unsigned char *hash)
{
    return GetHash(data, n, hash);
}

static inline int EnCryptData(unsigned char *in, unsigned long n, unsigned char *out, unsigned long *outLen, c_CRPT_Key *key)
{
    if (!key->m_4)
        return 0;
    key->m_4->EnCrypt(in, n, out, outLen);
    return 1;
}

static inline int DeCryptData(unsigned char *in, unsigned long n, unsigned char *out, unsigned long *outLen, c_CRPT_Key *key)
{
    if (!key->m_0)
        return 0;
    *outLen = key->m_0->DeCrypt(in, out, n);
    return 1;
}

// FUNCTION: LOGS 0x10043290
int CRPT_EnCryptData(unsigned char *in, unsigned long n, unsigned char *out, unsigned long *outLen, c_CRPT_Key *key)
{
    return EnCryptData(in, n, out, outLen, key);
}

// FUNCTION: LOGS 0x100432c0
int CRPT_DeCryptData(unsigned char *in, unsigned long n, unsigned char *out, unsigned long *outLen, c_CRPT_Key *key)
{
    return DeCryptData(in, n, out, outLen, key);
}

// FUNCTION: LOGS 0x100432f0
int CRPT_EnCryptData(unsigned char *in, unsigned long n, unsigned char *out, unsigned long *outLen, char *keyName)
{
    c_CRPT_Key key;
    int r;
    if (key.Load(keyName, 1)) {
        unsigned int v = EnCryptData(in, n, out, outLen, &key);
        r = v;
        key.Release();
    }
    return r;
}

// FUNCTION: LOGS 0x10043380
int CRPT_DeCryptData(unsigned char *in, unsigned long n, unsigned char *out, unsigned long *outLen, char *keyName)
{
    c_CRPT_Key key;
    int r = 0;
    if (key.Load(keyName, 0)) {
        r = DeCryptData(in, n, out, outLen, &key);
        key.Release();
    }
    return r;
}

struct s_LogCert {
    unsigned char m_hash[20];   // +0x00
    unsigned long m_date;       // +0x14
    char _18[0x3e8];
};

static inline int CreateHashCertificate(unsigned char *data, unsigned long n, unsigned char *out, unsigned long *outLen, c_CRPT_Key *key, unsigned long date)
{
    s_LogCert c;
    Init();
    if (!g_1036d874)
        return 0;
    if (!GetHash(data, n, c.m_hash))
        return 0;
    c.m_date = date;
    return EnCryptData((unsigned char *)&c, 24, out, outLen, key);
}

// FUNCTION: LOGS 0x10043410
int CRPT_CreateHashCertificate(unsigned char *data, unsigned long n, unsigned char *out, unsigned long *outLen, c_CRPT_Key *key, unsigned long date)
{
    return CreateHashCertificate(data, n, out, outLen, key, date);
}

static inline int CheckCert(unsigned char *hash, unsigned char *cert, unsigned long certLen, c_CRPT_Key *key, unsigned long *date)
{
    s_LogCert c;
    unsigned long len;
    unsigned int i;
    if (!DeCryptData(cert, certLen, (unsigned char *)&c, &len, key))
        return 0;
    if (len != 24)
        return 0;
    for (i = 0; i < 20; i++)
        if (hash[i] != c.m_hash[i])
            return 0;
    if (date)
        *date = c.m_date;
    return 1;
}

// FUNCTION: LOGS 0x10043570
int CRPT_CheckHashCertificate(unsigned char *data, unsigned long n, unsigned char *cert, unsigned long certLen, c_CRPT_Key *key, unsigned long *date)
{
    unsigned char hash[20];
    Init();
    if (!g_1036d874)
        return 0;
    if (!GetHash(data, n, hash))
        return 0;
    return CheckCert(hash, cert, certLen, key, date);
}

static inline int CheckHashCertificate(unsigned char *data, unsigned long n, unsigned char *cert, unsigned long certLen, c_CRPT_Key *key, unsigned long *date)
{
    unsigned char hash[20];
    Init();
    if (!g_1036d874)
        return 0;
    CRPT_Init();
    if (!g_1036d874)
        return 0;
    if (!HashData(data, n, hash))
        return 0;
    return CheckCert(hash, cert, certLen, key, date);
}

// FUNCTION: LOGS 0x100436f0
int CRPT_CreateCertificateFile(char *name, char *certName, char *keyName, unsigned long date)
{
    c_CRPT_Key key;
    void *f;
    unsigned long size, len;
    unsigned char *buf;
    int ret;
    unsigned char out[0x400];
    if (!key.Load(keyName, 1))
        return 0;
    f = BF_FileOpen(name, 0, 0);
    if (!f)
        return 0;
    size = (unsigned long)BF_FileSize(f);
    buf = (unsigned char *)HeapAlloc(g_110cb9f0, 0, size);
    BF_FileRead(f, buf, size);
    BF_FileClose(f);
    ret = 0;
    len = 0x400;
    if (CreateHashCertificate(buf, size, out, &len, &key, date)) {
        SetFileAttributesA(certName, FILE_ATTRIBUTE_NORMAL);
        COM_CreateDirForFile(certName);
        FILE *o = fopen(certName, "wb");
        if (o) {
            fwrite(out, 1, len, o);
            fclose(o);
            ret = 1;
        }
    }
    if (buf)
        HeapFree(g_110cb9f0, 0, buf);
    return ret;
}

// FUNCTION: LOGS 0x10043920
int CRPT_CheckCertificateFile(char *name, char *certName, char *keyName, unsigned long *date)
{
    c_CRPT_Key key;
    void *f;
    unsigned long size, certSize;
    unsigned char *buf, *cert;
    int ret;
    if (!key.Load(keyName, 0))
        return 0;
    f = BF_FileOpen(name, 0, 0);
    if (!f)
        return 0;
    size = (unsigned long)BF_FileSize(f);
    buf = (unsigned char *)HeapAlloc(g_110cb9f0, 0, size);
    BF_FileRead(f, buf, size);
    BF_FileClose(f);
    f = BF_FileOpen(certName, 0, 0);
    if (f) {
        certSize = (unsigned long)BF_FileSize(f);
        cert = (unsigned char *)HeapAlloc(g_110cb9f0, 0, certSize);
        BF_FileRead(f, cert, certSize);
        BF_FileClose(f);
        ret = 0;
        if (CheckHashCertificate(buf, size, cert, certSize, &key, date))
            ret = 1;
        if (cert)
            HeapFree(g_110cb9f0, 0, cert);
    }
    key.Release();
    if (buf)
        HeapFree(g_110cb9f0, 0, buf);
    return ret;
}

// lists the files of a folder in descending order
// FUNCTION: LOGS 0x10043ba0
int LOG_10043ba0(char *path, char **names, unsigned long *count)
{
    s_BF_FindFile ff;
    char *s;
    unsigned int n, i, j;
    s = BF_FindFirstFile(path, 1, &ff);
    n = 0;
    while (s) {
        if (*count == n)
            return 0;
        names[n] = (char *)HeapAlloc(g_110cb9f0, 0, strlen(s) + 1);
        strcpy(names[n], s);
        n++;
        s = BF_FindNextFile(&ff);
    }
    *count = n;
    for (j = n; j > 0; j--) {
        for (i = 0; i < n - 1; i++) {
            if (_stricmp(names[i], names[i + 1]) < 0) {
                char *t = names[i];
                names[i] = names[i + 1];
                names[i + 1] = t;
            }
        }
    }
    return 1;
}

// STUB: LOGS 0x10043c80 add ecx,ebp vs lea edx
int CRPT_CreateCertificateFolder(char *folder, char *certName, char *keyName, unsigned long date)
{
    c_CRPT_Key key;
    void *f;
    unsigned long size, len, count, pos, i;
    unsigned char *buf;
    int ret;
    unsigned char out[0x400];
    char *names[0x800];
    if (!key.Load(keyName, 1))
        return 0;
    count = 0x800;
    if (!LOG_10043ba0(folder, names, &count))
        return 0;
    size = 0;
    for (i = 0; i < count; i++)
        size += (unsigned long)BF_FileSize(names[i]);
    buf = (unsigned char *)HeapAlloc(g_110cb9f0, 0, size);
    pos = 0;
    for (i = 0; i < count; i++) {
        f = BF_FileOpen(names[i], 0, 0);
        size = (unsigned long)BF_FileSize(f);
        BF_FileRead(f, (void *)((unsigned long)buf + pos), size);
        BF_FileClose(f);
        pos += size;
        if (names[i]) {
            HeapFree(g_110cb9f0, 0, names[i]);
            names[i] = 0;
        }
    }
    ret = 0;
    len = 0x400;
    if (CreateHashCertificate(buf, pos, out, &len, &key, date)) {
        SetFileAttributesA(certName, FILE_ATTRIBUTE_NORMAL);
        COM_CreateDirForFile(certName);
        FILE *o = fopen(certName, "wb");
        if (o) {
            fwrite(out, 1, len, o);
            fclose(o);
            ret = 1;
        }
    }
    if (buf)
        HeapFree(g_110cb9f0, 0, buf);
    return ret;
}

// STUB: LOGS 0x10043f50 add ecx,ebp vs lea edx, registers
int CRPT_CheckCertificateFolder(char *folder, char *certName, char *keyName, unsigned long *date)
{
    c_CRPT_Key key;
    void *f;
    unsigned long size, count, pos, i;
    unsigned char *buf, *cert;
    int ret;
    char *names[0x800];
    if (!key.Load(keyName, 0))
        return 0;
    count = 0x800;
    if (!LOG_10043ba0(folder, names, &count))
        return 0;
    size = 0;
    for (i = 0; i < count; i++)
        size += (unsigned long)BF_FileSize(names[i]);
    buf = (unsigned char *)HeapAlloc(g_110cb9f0, 0, size);
    pos = 0;
    for (i = 0; i < count; i++) {
        f = BF_FileOpen(names[i], 0, 0);
        size = (unsigned long)BF_FileSize(f);
        BF_FileRead(f, (void *)((unsigned long)buf + pos), size);
        BF_FileClose(f);
        pos += size;
        if (names[i]) {
            HeapFree(g_110cb9f0, 0, names[i]);
            names[i] = 0;
        }
    }
    f = BF_FileOpen(certName, 0, 0);
    if (f) {
        size = (unsigned long)BF_FileSize(f);
        cert = (unsigned char *)HeapAlloc(g_110cb9f0, 0, size);
        BF_FileRead(f, cert, size);
        BF_FileClose(f);
        ret = 0;
        if (CheckHashCertificate(buf, pos, cert, size, &key, date))
            ret = 1;
        if (cert)
            HeapFree(g_110cb9f0, 0, cert);
    }
    key.Release();
    if (buf)
        HeapFree(g_110cb9f0, 0, buf);
    return ret;
}

// FUNCTION: LOGS 0x10044270
int CRPT_GenerateKey(char *a, char *b)
{
    c_CRPT_Key key;
    int r;
    if (!key.Generate())
        return 0;
    r = key.Save(a, b);
    key.Release();
    return r;
}
