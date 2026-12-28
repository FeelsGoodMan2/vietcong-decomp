// logs.dll: GameSpy SDK, server object (key/value table of one server).
#include <winsock.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef void (*ArrayElementFreeFn)(void *elem);
typedef int (*ArrayCompareFn)(const void *a, const void *b);
typedef int (*TableHashFn)(const void *elem, int numbuckets);
typedef struct HashImplementation *HashTable;

struct GServer {
    unsigned long ip;           // +0x00
    unsigned short port;        // +0x04
    short ping;                 // +0x06
    int querytype;              // +0x08
    HashTable keyvals;          // +0x0c
    HashTable keylist;          // +0x10
};

struct KeyValuePair {
    char *key;                  // +0x00
    char *value;                // +0x04
};

HashTable HashNew(int elemSize, int nBuckets, int nChains, TableHashFn hashFn, ArrayCompareFn compFn, ArrayElementFreeFn freeFn); // 0x1014bff0
void HashEnter(HashTable table, const void *newElem); // 0x1014c0a0
void *HashLookup(HashTable table, const void *elemKey); // 0x1014c100
char *goastrdup(const char *src); // 0x1014bc90

GServer *ServerNew(unsigned long ip, unsigned short port, int querytype, HashTable keylist); // 0x1014b470
char *mytok(char *instr, char delim); // 0x1014b380
char *ServerRegisterKey(GServer *server, char *keyval); // 0x1014b3e0
void ServerSetAddress(GServer *server, char *addr); // 0x1014b430
void ServerParseKeyVals(GServer *server, char *keyvals); // 0x1014b510
int CheckValidKey(char *key); // 0x1014b5a0
int ServerGetPing(GServer *server); // 0x1014b620
char *ServerGetAddress(GServer *server); // 0x1014b630
KeyValuePair *ServerFindKey(GServer *server, char *key); // 0x1014b6d0
unsigned int StringHash(const char *s, unsigned int numbuckets); // 0x1014b7c0
int KeyValHash(const void *elem, int numbuckets); // 0x1014b800
int KeyValCompare(const void *a, const void *b); // 0x1014b840

extern char g_102411a0[];       // ""
extern char *g_110d0b74;        // tokenizer position

// Same address as ArrayLength of the dynamic array.
// FUNCTION: LOGS 0x1014b1c0
unsigned long ServerGetIP(GServer *server)
{
    return server->ip;
}

// FUNCTION: LOGS 0x1014b210
GServer *ServerNewData(char **fields, int nfields, char *buf, int querytype, HashTable keylist)
{
    GServer *server;
    char *value, *p;
    KeyValuePair kv;
    int i = 0;
    server = ServerNew(0, 0, querytype, keylist);
    value = mytok(buf + 1, '\\');
    while (i < nfields) {
        char *field = fields[i];
        if (!value)
            value = g_102411a0;
        if (strcmp(field, "ip") == 0) {
            ServerSetAddress(server, value);
        } else if (querytype == 6 && strcmp(field, "other") == 0) {
            for (p = value; *p; p++) {
                if (*p == 1)
                    *p = '\\';
            }
            ServerParseKeyVals(server, value);
        } else {
            kv.key = ServerRegisterKey(server, field);
            kv.value = ServerRegisterKey(server, value);
            HashEnter(server->keyvals, &kv);
        }
        i++;
        if (i < nfields)
            value = mytok(NULL, '\\');
    }
    return server;
}

// FUNCTION: LOGS 0x1014b380
char *mytok(char *instr, char delim)
{
    char *result;
    if (instr)
        g_110d0b74 = instr;
    result = g_110d0b74;
    if (!*g_110d0b74)
        result = NULL;
    else {
        while (*g_110d0b74 && *g_110d0b74 != delim)
            g_110d0b74++;
        if (g_110d0b74 == result)
            result = NULL;
    }
    if (*g_110d0b74) {
        *g_110d0b74 = 0;
        g_110d0b74++;
    }
    return result;
}

// FUNCTION: LOGS 0x1014b3e0
char *ServerRegisterKey(GServer *server, char *keyval)
{
    char **val = (char **)HashLookup(server->keylist, &keyval);
    if (val)
        return *val;
    keyval = goastrdup(keyval);
    HashEnter(server->keylist, &keyval);
    return keyval;
}

// FUNCTION: LOGS 0x1014b430
void ServerSetAddress(GServer *server, char *addr)
{
    char *p = strchr(addr, ':');
    if (!p)
        return;
    *p = 0;
    server->ip = inet_addr(addr);
    server->port = (unsigned short)atoi(p + 1);
}

// FUNCTION: LOGS 0x1014b470
GServer *ServerNew(unsigned long ip, unsigned short port, int querytype, HashTable keylist)
{
    GServer *server;
    int nbuckets, nchains;
    server = (GServer *)malloc(sizeof(GServer));
    server->ip = ip;
    server->port = port;
    server->ping = 9999;
    server->querytype = querytype;
    switch (querytype) {
    case 0:
        nbuckets = 4;
        nchains = 2;
        break;
    case 1:
        nbuckets = 6;
        nchains = 2;
        break;
    case 2:
    case 3:
        nbuckets = 8;
        nchains = 2;
        break;
    default:
        nbuckets = 8;
        nchains = 4;
    }
    server->keyvals = HashNew(sizeof(KeyValuePair), nbuckets, nchains, KeyValHash, KeyValCompare, NULL);
    server->keylist = keylist;
    return server;
}

// FUNCTION: LOGS 0x1014b510
void ServerParseKeyVals(GServer *server, char *keyvals)
{
    KeyValuePair kv;
    char *k, *v;
    k = mytok(keyvals + 1, '\\');
    while (k) {
        v = mytok(NULL, '\\');
        if (!v)
            v = g_102411a0;
        if (CheckValidKey(k)) {
            kv.key = ServerRegisterKey(server, k);
            kv.value = ServerRegisterKey(server, v);
            HashEnter(server->keyvals, &kv);
        }
        k = mytok(NULL, '\\');
    }
}

// FUNCTION: LOGS 0x1014b5a0
int CheckValidKey(char *key)
{
    const char *InvalidKeys[] = {"queryid", "final"};
    unsigned int i;
    for (i = 0; i < 2; i++) {
        if (strcmp(key, InvalidKeys[i]) == 0)
            return 0;
    }
    return 1;
}

// FUNCTION: LOGS 0x1014b620
int ServerGetPing(GServer *server)
{
    return server->ping;
}

// FUNCTION: LOGS 0x1014b630
char *ServerGetAddress(GServer *server)
{
    return inet_ntoa(*(in_addr *)&server->ip);
}

// FUNCTION: LOGS 0x1014b640
int ServerGetQueryPort(GServer *server)
{
    return server->port;
}

// FUNCTION: LOGS 0x1014b650
char *ServerGetStringValue(GServer *server, char *key, char *sdefault)
{
    KeyValuePair *kv;
    if (!server)
        return sdefault;
    if (strcmp(key, "hostaddr") == 0)
        return ServerGetAddress(server);
    kv = ServerFindKey(server, key);
    if (!kv)
        return sdefault;
    return kv->value;
}

// FUNCTION: LOGS 0x1014b6d0
KeyValuePair *ServerFindKey(GServer *server, char *key)
{
    KeyValuePair kv;
    char **reg;
    if (!server)
        return NULL;
    reg = (char **)HashLookup(server->keylist, &key);
    if (!reg)
        return NULL;
    kv.key = *reg;
    return (KeyValuePair *)HashLookup(server->keyvals, &kv);
}

// FUNCTION: LOGS 0x1014b720
int ServerGetIntValue(GServer *server, char *key, int idefault)
{
    KeyValuePair *kv;
    if (strcmp(key, "ping") == 0)
        return ServerGetPing(server);
    kv = ServerFindKey(server, key);
    if (!kv)
        return idefault;
    return atoi(kv->value);
}

// FUNCTION: LOGS 0x1014b7a0
int KeyValHashKeyHash(const void *elem, int numbuckets)
{
    return StringHash(*(char **)elem, numbuckets);
}

// FUNCTION: LOGS 0x1014b7c0
unsigned int StringHash(const char *s, unsigned int numbuckets)
{
    unsigned int hash = 0;
    while (*s) {
        hash = hash * 0x9ccf9319 + tolower(*s);
        s++;
    }
    return hash % numbuckets;
}

// FUNCTION: LOGS 0x1014b800
int KeyValHash(const void *elem, int numbuckets)
{
    return StringHash(((KeyValuePair *)elem)->key, numbuckets);
}

// FUNCTION: LOGS 0x1014b820
int KeyValHashKeyCompare(const void *a, const void *b)
{
    return _stricmp(*(char **)a, *(char **)b);
}

// FUNCTION: LOGS 0x1014b840
int KeyValCompare(const void *a, const void *b)
{
    return ((KeyValuePair *)a)->key - ((KeyValuePair *)b)->key;
}

// FUNCTION: LOGS 0x1014b850
void KeyValHashFree(void *elem)
{
    free(*(char **)elem);
}
