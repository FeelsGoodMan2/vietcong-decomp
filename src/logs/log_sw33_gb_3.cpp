// logs.dll: GameSpy SDK, list encryption, base64, unique id, critical section and socket helpers.
#include <windows.h>
#include <winsock.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

struct crypt_key {
    unsigned int F[256];        // +0x000
    unsigned int x_stack[16];   // +0x400
    unsigned int y_stack[16];   // +0x440
    unsigned int z_stack[16];   // +0x480
    int index;                  // +0x4c0
    unsigned int x, y, z;       // +0x4c4
    unsigned int tree_num;      // +0x4d0
    unsigned int keystream[16]; // +0x4d4
    unsigned char *keyptr;      // +0x514
};

#define ROTL8(v) (((v) << 8) | ((v) >> 24))
#define ROTR8(v) (((v) << 24) | ((v) >> 8))
#define MIX(key, x, y) x ^= key->F[x & 0xff]; y ^= key->F[y & 0xff];

unsigned char encode_ct(unsigned char c); // 0x101495e0
void swap_byte(unsigned char *a, unsigned char *b); // 0x1014c6e0
void Util_RandSeed(unsigned long seed); // 0x1014bf10
int Util_RandInt(int low, int high); // 0x1014bf30
unsigned int crypt_seek(crypt_key *key, unsigned int tree_num, unsigned int block); // 0x1014c700
void crypt_encrypt(crypt_key *key, unsigned int *buffer, int len); // 0x1014c840
void GenerateID(char *keyval); // 0x1014be70
CRITICAL_SECTION *gsiNewLock(); // 0x1014caf0
void gsiEnterLock(CRITICAL_SECTION *cs); // 0x1014cb30
void gsiLeaveLock(CRITICAL_SECTION *cs); // 0x1014cb60

extern char g_110d0e7c[256];    // unique id
extern CRITICAL_SECTION *g_110d0f80;

// FUNCTION: LOGS 0x1014bd40
char *GetUniqueID()
{
    HKEY key;
    DWORD disp;
    DWORD type = REG_SZ;
    DWORD len = 260;
    int failed;
    failed = RegOpenKeyExA(HKEY_CURRENT_USER, "Software\\GameSpy\\GameSpy 3D\\Registration", 0, KEY_ALL_ACCESS, &key) != 0;
    if (RegQueryValueExA(key, "Crypt", 0, &type, (BYTE *)g_110d0e7c, &len) != 0 || strlen(g_110d0e7c) != 19) {
        GenerateID(g_110d0e7c);
        if (failed)
            RegCreateKeyExA(HKEY_CURRENT_USER, "Software\\GameSpy\\GameSpy 3D\\Registration", 0, NULL, 0, KEY_ALL_ACCESS, NULL, &key, &disp);
        RegSetValueExA(key, "Crypt", 0, REG_SZ, (BYTE *)g_110d0e7c, strlen(g_110d0e7c) + 1);
    }
    RegCloseKey(key);
    memmove(g_110d0e7c + 4, g_110d0e7c + 5, 4);
    memmove(g_110d0e7c + 8, g_110d0e7c + 10, 4);
    memmove(g_110d0e7c + 12, g_110d0e7c + 15, 4);
    g_110d0e7c[16] = 0;
    return g_110d0e7c;
}

// FUNCTION: LOGS 0x1014be70
void GenerateID(char *keyval)
{
    int i;
    LARGE_INTEGER li;
    unsigned int seed;
    char crypttab[63] = "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
    if (QueryPerformanceCounter(&li))
        seed = li.LowPart ^ li.HighPart;
    else
        seed = 0;
    Util_RandSeed(seed ^ GetTickCount() ^ time(NULL) ^ clock());
    for (i = 0; i < 19; i++) {
        if (i == 4 || i == 9 || i == 14)
            keyval[i] = '-';
        else
            keyval[i] = crypttab[Util_RandInt(0, 62)];
    }
    keyval[19] = 0;
}

// FUNCTION: LOGS 0x1014c4c0
void gs_encode2(unsigned char *ins, int size, unsigned char *result)
{
    int i, pos;
    unsigned char trip[3];
    unsigned char kwart[4];
    i = 0;
    while (i < size) {
        for (pos = 0; pos <= 2; pos++, i++) {
            if (i < size)
                trip[pos] = *ins++;
            else
                trip[pos] = '\0';
        }
        kwart[0] = trip[0] >> 2;
        kwart[1] = ((trip[0] & 3) << 4) + (trip[1] >> 4);
        kwart[2] = ((trip[1] & 15) << 2) + (trip[2] >> 6);
        kwart[3] = trip[2] & 63;
        for (pos = 0; pos <= 3; pos++)
            *result++ = encode_ct(kwart[pos]);
    }
    *result = '\0';
}

// FUNCTION: LOGS 0x1014c570
void gs_encrypt2(unsigned char *key, int key_len, unsigned char *buffer_ptr, int buffer_len)
{
    short counter;
    unsigned char x, y, xorIndex;
    unsigned char state[256];
    for (counter = 0; counter < 256; counter++)
        state[counter] = (unsigned char)counter;
    x = 0;
    y = 0;
    for (counter = 0; counter < 256; counter++) {
        y = (key[x] + state[counter] + y) % 256;
        x = (x + 1) % key_len;
        swap_byte(&state[counter], &state[y]);
    }
    x = 0;
    y = 0;
    for (counter = 0; counter < buffer_len; counter++) {
        x = (x + buffer_ptr[counter] + 1) % 256;
        y = (state[x] + y) % 256;
        swap_byte(&state[x], &state[y]);
        xorIndex = (state[x] + state[y]) % 256;
        buffer_ptr[counter] ^= state[xorIndex];
    }
}

// FUNCTION: LOGS 0x1014c6e0
void swap_byte(unsigned char *a, unsigned char *b)
{
    unsigned char t = *a;
    *a = *b;
    *b = t;
}

// FUNCTION: LOGS 0x1014c700
unsigned int crypt_seek(crypt_key *key, unsigned int tree_num, unsigned int block)
{
    unsigned int x, y, z;
    int i;
    x = tree_num;
    y = 0;
    i = 1 << 15;
    z = 1;
    key->index = 0;
    for (; i > 0; i >>= 1) {
        x += z;
        y += x;
        x += y;
        if (block & i) {
            x = ~x;
            z = 2 * z + 1;
            x = ROTR8(x);
            MIX(key, x, y)
            x = ROTR8(x);
            y = ROTL8(y);
            MIX(key, x, y)
            y = ROTL8(y);
        } else {
            key->x_stack[key->index] = x;
            key->y_stack[key->index] = y;
            key->z_stack[key->index] = z;
            key->index++;
            y = ROTR8(y);
            MIX(key, x, y)
            y = ROTR8(y);
            x = ROTL8(x);
            MIX(key, x, y)
            x = ROTL8(x);
            z *= 2;
        }
    }
    key->x = x;
    key->y = y;
    key->z = z;
    key->tree_num = tree_num;
    return x ^ y;
}

// FUNCTION: LOGS 0x1014c840
void crypt_encrypt(crypt_key *key, unsigned int *buffer, int len)
{
    unsigned int x, y, z;
    unsigned int *end = buffer + len;
    int index;
    index = key->index;
    x = key->x;
    y = key->y;
    z = key->z;
    while (buffer < end) {
        while (z < 0x10000) {
            x += z;
            y += x;
            x += y;
            key->x_stack[index] = x;
            key->y_stack[index] = y;
            key->z_stack[index] = z;
            index++;
            y = ROTR8(y);
            MIX(key, x, y)
            y = ROTR8(y);
            x = ROTL8(x);
            MIX(key, x, y)
            x = ROTL8(x);
            z *= 2;
        }
        *buffer++ = x ^ y;
        index--;
        if (index < 0)
            index = 0;
        x = ~key->x_stack[index];
        y = key->y_stack[index];
        x = ROTR8(x);
        MIX(key, x, y)
        x = ROTR8(x);
        y = ROTL8(y);
        MIX(key, x, y)
        y = ROTL8(y);
        z = 2 * key->z_stack[index] + 1;
    }
    key->index = index;
    key->x = x;
    key->y = y;
    key->z = z;
}

// FUNCTION: LOGS 0x1014c9b0
void crypt_init(unsigned char *data, unsigned int len, crypt_key *key)
{
    int i, j, k;
    unsigned int c, temp;
    key->keyptr = NULL;
    memset(key->F, 0, sizeof(key->F));
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 256; j++)
            key->F[j] = (key->F[j] << 8) + j;
        c = i;
        for (k = 0; k < 2; k++) {
            for (j = 0; j < 256; j++) {
                temp = key->F[j];
                c = (data[j % len] + temp + c) & 0xff;
                key->F[j] = key->F[c];
                key->F[c] = temp;
            }
        }
    }
    for (j = 0; j < 256; j++)
        key->F[j] ^= j;
    crypt_seek(key, 0, 0);
}

// FUNCTION: LOGS 0x1014ca70
void crypt_docrypt(crypt_key *key, unsigned char *data, int len)
{
    int i;
    for (i = 0; i < len; i++) {
        if (!key->keyptr || (unsigned int)(key->keyptr - (unsigned char *)key->keystream) >= 63) {
            key->keyptr = (unsigned char *)key->keystream;
            crypt_encrypt(key, key->keystream, 16);
        }
        data[i] ^= *key->keyptr;
        key->keyptr++;
    }
}

// FUNCTION: LOGS 0x1014cae0
void gsiInitLock()
{
    g_110d0f80 = gsiNewLock();
}

// FUNCTION: LOGS 0x1014caf0
CRITICAL_SECTION *gsiNewLock()
{
    CRITICAL_SECTION *cs = (CRITICAL_SECTION *)malloc(sizeof(CRITICAL_SECTION));
    if (!cs)
        return NULL;
    InitializeCriticalSection(cs);
    return cs;
}

// FUNCTION: LOGS 0x1014cb10
void gsiLock()
{
    if (g_110d0f80)
        gsiEnterLock(g_110d0f80);
}

// FUNCTION: LOGS 0x1014cb30
void gsiEnterLock(CRITICAL_SECTION *cs)
{
    if (cs)
        EnterCriticalSection(cs);
}

// FUNCTION: LOGS 0x1014cb40
void gsiUnlock()
{
    if (g_110d0f80)
        gsiLeaveLock(g_110d0f80);
}

// FUNCTION: LOGS 0x1014cb60
void gsiLeaveLock(CRITICAL_SECTION *cs)
{
    if (cs)
        LeaveCriticalSection(cs);
}

// FUNCTION: LOGS 0x1014cb70
int SocketSelect(SOCKET s, int *readFlag, int *writeFlag, int *exceptFlag)
{
    fd_set readSet, writeSet, exceptSet;
    fd_set *readFds, *writeFds, *exceptFds;
    timeval timeout;
    int rcode;
    if (readFlag) {
        FD_ZERO(&readSet);
        FD_SET(s, &readSet);
        readFds = &readSet;
    } else {
        readFds = NULL;
    }
    if (writeFlag) {
        FD_ZERO(&writeSet);
        FD_SET(s, &writeSet);
        writeFds = &writeSet;
    } else {
        writeFds = NULL;
    }
    if (exceptFlag) {
        FD_ZERO(&exceptSet);
        FD_SET(s, &exceptSet);
        exceptFds = &exceptSet;
    } else {
        exceptFds = NULL;
    }
    timeout.tv_sec = 0;
    timeout.tv_usec = 0;
    rcode = select(FD_SETSIZE, readFds, writeFds, exceptFds, &timeout);
    if (rcode == SOCKET_ERROR)
        return 0;
    if (readFlag) {
        if (rcode > 0 && FD_ISSET(s, readFds))
            *readFlag = 1;
        else
            *readFlag = 0;
    }
    if (writeFlag) {
        if (rcode > 0 && FD_ISSET(s, writeFds))
            *writeFlag = 1;
        else
            *writeFlag = 0;
    }
    if (exceptFlag) {
        if (rcode > 0 && FD_ISSET(s, exceptFds))
            *exceptFlag = 1;
        else
            *exceptFlag = 0;
    }
    return 1;
}
