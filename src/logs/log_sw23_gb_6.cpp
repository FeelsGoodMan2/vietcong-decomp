// logs.dll: GameSpy SDK, dynamic array (darray.c), hash table (hashtable.c), small platform helpers (nonport.c).
#include <winsock.h>
#include <stdlib.h>
#include <string.h>

typedef void (*ArrayElementFreeFn)(void *elem);
typedef int (*ArrayCompareFn)(const void *a, const void *b);
typedef int (*TableHashFn)(const void *elem, int numbuckets);

struct DArrayImplementation {
    int count;                  // +0x00
    int capacity;               // +0x04
    int elemsize;               // +0x08
    int growby;                 // +0x0c
    ArrayElementFreeFn elemfreefn; // +0x10
    void *list;                 // +0x14
};
typedef DArrayImplementation *DArray;

struct HashImplementation {
    DArray *buckets;            // +0x00
    int nbuckets;               // +0x04
    ArrayElementFreeFn freefn;  // +0x08
    TableHashFn hashfn;         // +0x0c
    ArrayCompareFn compfn;      // +0x10
};
typedef HashImplementation *HashTable;

DArray ArrayNew(int elemSize, int numElemsToAllocate, ArrayElementFreeFn elemFreeFn); // 0x1014c150
void ArrayFree(DArray array); // 0x1014c1b0
void FreeElement(DArray array, int n); // 0x1014c1f0
void *ArrayNth(DArray array, int n); // 0x1014c210
void ArrayAppend(DArray array, const void *newElem); // 0x1014c230
void ArrayInsertAt(DArray array, const void *newElem, int n); // 0x1014c250
void ArrayGrow(DArray array); // 0x1014c2c0
void SetElement(DArray array, const void *elem, int pos); // 0x1014c2f0
void ArrayReplaceAt(DArray array, const void *newElem, int n); // 0x1014c330
int ArraySearch(DArray array, const void *key, ArrayCompareFn comparator, int fromIndex, int isSorted); // 0x1014c360
void *mylsearch(const void *key, void *base, int count, int size, ArrayCompareFn comparator); // 0x1014c400
void *mybsearch(const void *elem, void *base, int num, int elemsize, ArrayCompareFn comparator, int *found); // 0x1014c450
long nextlongrand(long seed); // 0x1014bf70
long longrand(); // 0x1014bf50

extern long g_10189280;

// FUNCTION: LOGS 0x1014bc50
void msleep(unsigned long msec)
{
    Sleep(msec);
}

// FUNCTION: LOGS 0x1014bc60
void SocketStartUp()
{
    WSADATA data;
    WSAStartup(0x0101, &data);
}

// FUNCTION: LOGS 0x1014bc90
char *goastrdup(const char *src)
{
    char *res;
    if (src == NULL)
        return NULL;
    res = (char *)malloc(strlen(src) + 1);
    if (res != NULL)
        strcpy(res, src);
    return res;
}

// FUNCTION: LOGS 0x1014bce0
int SetSockBlocking(SOCKET sock, int isblocking)
{
    int rcode;
    unsigned long argp;
    if (isblocking)
        argp = 0;
    else
        argp = 1;
    rcode = ioctlsocket(sock, FIONBIO, &argp);
    return rcode == 0;
}

// FUNCTION: LOGS 0x1014bd10
int SetReceiveBufferSize(SOCKET sock, int size)
{
    int rcode;
    rcode = setsockopt(sock, SOL_SOCKET, SO_RCVBUF, (const char *)&size, sizeof(int));
    return rcode != -1;
}

// FUNCTION: LOGS 0x1014bf10
void Util_RandSeed(unsigned long seed)
{
    g_10189280 = seed ? (seed & 0x7fffffff) : 1;
}

// FUNCTION: LOGS 0x1014bf30
int Util_RandInt(int low, int high)
{
    int range = high - low;
    int num;
    num = longrand() % range;
    return num + low;
}

// FUNCTION: LOGS 0x1014bf50
long longrand()
{
    g_10189280 = nextlongrand(g_10189280);
    return g_10189280;
}

// FUNCTION: LOGS 0x1014bf70
long nextlongrand(long seed)
{
    unsigned long lo, hi;
    lo = 16807 * (long)(seed & 0xffff);
    hi = 16807 * (long)((unsigned long)seed >> 16);
    lo += (hi & 0x7fff) << 16;
    if (lo > 2147483647) {
        lo &= 2147483647;
        ++lo;
    }
    lo += hi >> 15;
    if (lo > 2147483647) {
        lo &= 2147483647;
        ++lo;
    }
    return (long)lo;
}

// FUNCTION: LOGS 0x1014bff0
HashTable HashNew(int elemSize, int nBuckets, int nChains, TableHashFn hashFn, ArrayCompareFn compFn, ArrayElementFreeFn freeFn)
{
    HashTable table;
    int i;
    table = (HashTable)malloc(sizeof(HashImplementation));
    table->buckets = (DArray *)malloc(nBuckets * sizeof(DArray));
    for (i = 0; i < nBuckets; i++)
        table->buckets[i] = ArrayNew(elemSize, nChains, freeFn);
    table->nbuckets = nBuckets;
    table->freefn = freeFn;
    table->compfn = compFn;
    table->hashfn = hashFn;
    return table;
}

// FUNCTION: LOGS 0x1014c060
void HashFree(HashTable table)
{
    int i;
    for (i = 0; i < table->nbuckets; i++)
        ArrayFree(table->buckets[i]);
    free(table->buckets);
    free(table);
}

// FUNCTION: LOGS 0x1014c0a0
void HashEnter(HashTable table, const void *newElem)
{
    int hash, itempos;
    hash = table->hashfn(newElem, table->nbuckets);
    itempos = ArraySearch(table->buckets[hash], newElem, table->compfn, 0, 0);
    if (itempos == -1)
        ArrayAppend(table->buckets[hash], newElem);
    else
        ArrayReplaceAt(table->buckets[hash], newElem, itempos);
}

// FUNCTION: LOGS 0x1014c100
void *HashLookup(HashTable table, const void *elemKey)
{
    int hash, itempos;
    hash = table->hashfn(elemKey, table->nbuckets);
    itempos = ArraySearch(table->buckets[hash], elemKey, table->compfn, 0, 0);
    if (itempos == -1)
        return NULL;
    else
        return ArrayNth(table->buckets[hash], itempos);
}

// FUNCTION: LOGS 0x1014c150
DArray ArrayNew(int elemSize, int numElemsToAllocate, ArrayElementFreeFn elemFreeFn)
{
    DArray array;
    array = (DArray)malloc(sizeof(DArrayImplementation));
    if (numElemsToAllocate == 0)
        numElemsToAllocate = 8;
    array->count = 0;
    array->capacity = numElemsToAllocate;
    array->elemsize = elemSize;
    array->growby = numElemsToAllocate;
    array->elemfreefn = elemFreeFn;
    if (array->capacity != 0)
        array->list = malloc(array->capacity * array->elemsize);
    else
        array->list = NULL;
    return array;
}

// FUNCTION: LOGS 0x1014c1b0
void ArrayFree(DArray array)
{
    int i;
    for (i = 0; i < array->count; i++)
        FreeElement(array, i);
    free(array->list);
    free(array);
}

// FUNCTION: LOGS 0x1014c1f0
void FreeElement(DArray array, int n)
{
    if (array->elemfreefn != NULL)
        array->elemfreefn(ArrayNth(array, n));
}

// FUNCTION: LOGS 0x1014c210
void *ArrayNth(DArray array, int n)
{
    return (char *)array->list + array->elemsize * n;
}

// FUNCTION: LOGS 0x1014c230
void ArrayAppend(DArray array, const void *newElem)
{
    if (array)
        ArrayInsertAt(array, newElem, array->count);
}

// FUNCTION: LOGS 0x1014c250
void ArrayInsertAt(DArray array, const void *newElem, int n)
{
    if (array->count == array->capacity)
        ArrayGrow(array);
    array->count++;
    if (n < array->count - 1)
        memmove(ArrayNth(array, n + 1), ArrayNth(array, n), (array->count - 1 - n) * array->elemsize);
    SetElement(array, newElem, n);
}

// FUNCTION: LOGS 0x1014c2c0
void ArrayGrow(DArray array)
{
    array->capacity += array->growby;
    array->list = realloc(array->list, array->capacity * array->elemsize);
}

// FUNCTION: LOGS 0x1014c2f0
void SetElement(DArray array, const void *elem, int pos)
{
    memcpy(ArrayNth(array, pos), elem, array->elemsize);
}

// FUNCTION: LOGS 0x1014c330
void ArrayReplaceAt(DArray array, const void *newElem, int n)
{
    FreeElement(array, n);
    SetElement(array, newElem, n);
}

// FUNCTION: LOGS 0x1014c360
int ArraySearch(DArray array, const void *key, ArrayCompareFn comparator, int fromIndex, int isSorted)
{
    void *res;
    int found = 1;
    if (!array || array->count == 0)
        return -1;
    if (isSorted)
        res = mybsearch(key, ArrayNth(array, fromIndex), array->count - fromIndex, array->elemsize, comparator, &found);
    else
        res = mylsearch(key, ArrayNth(array, fromIndex), array->count - fromIndex, array->elemsize, comparator);
    if (res != NULL && found)
        return ((char *)res - (char *)array->list) / array->elemsize;
    else
        return -1;
}

// FUNCTION: LOGS 0x1014c400
void *mylsearch(const void *key, void *base, int count, int size, ArrayCompareFn comparator)
{
    int i;
    for (i = 0; i < count; i++) {
        if (comparator(key, (char *)base + size * i) == 0)
            return (char *)base + size * i;
    }
    return NULL;
}

// FUNCTION: LOGS 0x1014c450
void *mybsearch(const void *elem, void *base, int num, int elemsize, ArrayCompareFn comparator, int *found)
{
    int L, H, I, C;
    L = 0;
    H = num - 1;
    *found = 0;
    while (L <= H) {
        I = (L + H) >> 1;
        C = comparator((char *)base + I * elemsize, elem);
        if (C == 0)
            *found = 1;
        if (C < 0)
            L = I + 1;
        else
            H = I - 1;
    }
    return (char *)base + L * elemsize;
}
