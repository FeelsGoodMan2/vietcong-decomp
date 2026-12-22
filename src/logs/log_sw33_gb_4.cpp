// logs.dll: GameSpy SDK, HTTP client: entry points, message of the day, sockets, connection list.
#include <winsock.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef void (*ArrayElementFreeFn)(void *elem);
typedef struct DArrayImplementation *DArray;
struct GHIConnection;

typedef void (*ghttpProgressCallback)(int connection, int state, const char *buffer, int bufferLen, int bytesReceived, int totalSize, void *param);
typedef int (*ghttpCompletedCallback)(int connection, int result, char *buffer, int bufferLen, void *param);
typedef void (*ghttpPostCallback)(int connection, int bytesPosted, int totalBytes, int objectsPosted, int totalObjects, void *param);

struct GHIBuffer {
    GHIConnection *connection;  // +0x00
    char *data;                 // +0x04
    int size;                   // +0x08
    int len;                    // +0x0c
    int pos;                    // +0x10
    int sizeIncrement;          // +0x14
    int fixed;                  // +0x18
    int dontFree;               // +0x1c
};

struct GHIPost {
    DArray data;                // +0x00
    ghttpPostCallback callback; // +0x04
    void *param;                // +0x08
    int hasFiles;               // +0x0c
    int autoFree;               // +0x10
};

struct GHIConnection {
    int inUse;                  // +0x00
    int connection;             // +0x04
    int uniqueID;               // +0x08
    int request;                // +0x0c
    int state;                  // +0x10
    char *URL;                  // +0x14
    char *serverAddress;        // +0x18
    unsigned int serverIP;      // +0x1c
    unsigned short serverPort;  // +0x20
    char *requestPath;          // +0x24
    char *sendHeaders;          // +0x28
    FILE *saveFile;             // +0x2c
    int blocking;               // +0x30
    int result;                 // +0x34
    ghttpProgressCallback progressCallback; // +0x38
    ghttpCompletedCallback completedCallback; // +0x3c
    void *callbackParam;        // +0x40
    SOCKET socket;              // +0x44
    int socketError;            // +0x48
    GHIBuffer sendBuffer;       // +0x4c
    GHIBuffer recvBuffer;       // +0x6c
    GHIBuffer getFileBuffer;    // +0x8c
    int userBufferSupplied;     // +0xac
    int statusMajorVersion;     // +0xb0
    int statusMinorVersion;     // +0xb4
    int statusCode;             // +0xb8
    int statusStringIndex;      // +0xbc
    int completed;              // +0xc0
    int fileBytesReceived;      // +0xc4
    int totalSize;              // +0xc8
    char *redirectURL;          // +0xcc
    int redirectCount;          // +0xd0
    int chunkedTransfer;        // +0xd4
    char chunkHeader[11];       // +0xd8
    int chunkHeaderLen;         // +0xe4
    int chunkBytesLeft;         // +0xe8
    int chunkReadingState;      // +0xec
    int processing;             // +0xf0
    int connectionClosed;       // +0xf4
    int throttle;               // +0xf8
    unsigned int lastThrottleRecv; // +0xfc
    GHIPost *post;              // +0x100
    DArray postStates;          // +0x104
    int postIndex;              // +0x108
    int postBytesPosted;        // +0x10c
    int postTotalBytes;         // +0x110
    ghttpPostCallback postCallback; // +0x114
    void *postParam;            // +0x118
};

DArray ArrayNew(int elemSize, int numElemsToAllocate, ArrayElementFreeFn elemFreeFn); // 0x1014c150
void ArrayFree(DArray array); // 0x1014c1b0
int ArrayLength(DArray array); // 0x1014b1c0
void *ArrayNth(DArray array, int n); // 0x1014c210
void ArrayAppend(DArray array, const void *newElem); // 0x1014c230
void SocketStartUp(); // 0x1014bc60
void msleep(unsigned long msec); // 0x1014bc50
unsigned long current_time(); // 0x10130d40
char *goastrdup(const char *src); // 0x1014bc90
int SetSockBlocking(SOCKET sock, int isblocking); // 0x1014bce0
int SetReceiveBufferSize(SOCKET sock, int size); // 0x1014bd10
void gsiInitLock(); // 0x1014cae0
void gsiLock(); // 0x1014cb10
void gsiUnlock(); // 0x1014cb40
int SocketSelect(SOCKET s, int *readFlag, int *writeFlag, int *exceptFlag); // 0x1014cb70

void ghttpStartup(); // 0x1014b860
int ghttpGetEx(const char *URL, const char *headers, char *buffer, int bufferSize, GHIPost *post, int throttle, int blocking,
               ghttpProgressCallback progressCallback, ghttpCompletedCallback completedCallback, void *param); // 0x1014b8d0
int ghttpGet(const char *URL, int blocking, ghttpCompletedCallback completedCallback, void *param); // 0x1014b8a0
int ghiProcessConnection(GHIConnection *connection); // 0x1014ba30
void ghiSetStatusResult(GHIConnection *connection); // 0x1014bb30

int ghiDoReceive(GHIConnection *connection, char *buffer, int *bufferLen); // 0x1014cce0
int ghiDoSend(GHIConnection *connection, const char *buffer, int len); // 0x1014cda0
int ghiTrySendThenBuffer(GHIConnection *connection, const char *buffer, int len); // 0x1014ce00
GHIConnection *ghiNewConnection(); // 0x1014ce60
int ghiFindFreeSlot(); // 0x1014cfa0
int ghiFreeConnection(GHIConnection *connection); // 0x1014d050
void ghiEnumConnections(int (*callback)(GHIConnection *connection)); // 0x1014d160
void ghiRedirectConnection(GHIConnection *connection); // 0x1014d1b0

int ghiIsPostAutoFree(GHIPost *post); // 0x1014d260
void ghiFreePost(GHIPost *post); // 0x1014d270
const char *ghiPostGetContentType(GHIConnection *connection); // 0x1014d290
int ghiPostInitState(GHIConnection *connection); // 0x1014d2c0
void ghiPostCleanupState(GHIConnection *connection); // 0x1014d690
int ghiPostDoPosting(GHIConnection *connection); // 0x1014d710

int ghiInitBuffer(GHIConnection *connection, GHIBuffer *buffer, int initialSize, int sizeIncrement); // 0x1014dba0
int ghiResizeBuffer(GHIBuffer *buffer, int sizeIncrement); // 0x1014dc10
int ghiInitFixedBuffer(GHIConnection *connection, GHIBuffer *buffer, char *userBuffer, int size); // 0x1014dc60
void ghiFreeBuffer(GHIBuffer *buffer); // 0x1014dcc0
int ghiAppendDataToBuffer(GHIBuffer *buffer, const char *data, int dataLen); // 0x1014dcf0
int ghiAppendHeaderToBuffer(GHIBuffer *buffer, const char *name, const char *value); // 0x1014ddc0
int ghiAppendCharToBuffer(GHIBuffer *buffer, int c); // 0x1014de20
int ghiAppendIntToBuffer(GHIBuffer *buffer, int i); // 0x1014deb0
void ghiResetBuffer(GHIBuffer *buffer); // 0x1014dee0
int ghiSendBufferedData(GHIBuffer *buffer, GHIConnection *connection); // 0x1014df00

void ghiCallCompletedCallback(GHIConnection *connection); // 0x1014dfb0
void ghiCallProgressCallback(GHIConnection *connection, const char *buffer, int bufferLen); // 0x1014e000
void ghiCallPostCallback(GHIConnection *connection); // 0x1014e040

void ghiDoSocketInit(GHIConnection *connection); // 0x1014e090
int ghiParseURL(GHIConnection *connection); // 0x1014e120
void ghiDoConnecting(GHIConnection *connection); // 0x1014e210
void ghiDoSendingRequest(GHIConnection *connection); // 0x1014e380
void ghiDoPosting(GHIConnection *connection); // 0x1014e540
void ghiDoWaiting(GHIConnection *connection); // 0x1014e5a0
void ghiDoReceivingStatus(GHIConnection *connection); // 0x1014e600
int ghiParseStatus(GHIConnection *connection); // 0x1014e6d0
void ghiDoReceivingHeaders(GHIConnection *connection); // 0x1014e7b0
int ghiProcessIncomingFileData(GHIConnection *connection, char *data, int len); // 0x1014eb10
int ghiAppendFileData(GHIConnection *connection, const char *data, int len); // 0x1014ec80
int ghiReadChunkSize(GHIConnection *connection); // 0x1014ed80
void ghiAppendToChunkHeader(GHIConnection *connection, const char *data, int len); // 0x1014edb0
void ghiDoReceivingFile(GHIConnection *connection); // 0x1014ee20

extern int g_101892fc;          // throttle buffer size
extern int g_10189300;          // throttle time delay
extern char g_102411a0[];       // ""

extern int g_110d0b78;          // startup reference count
extern int g_110d0f84;          // slots allocated
extern int g_110d0f88;          // connections in use
extern GHIConnection **g_110d0f8c;
extern int g_110d0f90;          // next unique id
extern char *(*g_10189284)();   // GetUniqueID
extern char g_110d0d7c[256];

// FUNCTION: LOGS 0x1014b860
void ghttpStartup()
{
    gsiLock();
    g_110d0b78++;
    if (g_110d0b78 == 1) {
        gsiInitLock();
        g_101892fc = 125;
        g_10189300 = 250;
    } else {
        gsiUnlock();
    }
}

// FUNCTION: LOGS 0x1014b8a0
int ghttpGet(const char *URL, int blocking, ghttpCompletedCallback completedCallback, void *param)
{
    return ghttpGetEx(URL, NULL, NULL, 0, NULL, 0, blocking, NULL, completedCallback, param);
}

// FUNCTION: LOGS 0x1014b8d0
int ghttpGetEx(const char *URL, const char *headers, char *buffer, int bufferSize, GHIPost *post, int throttle, int blocking,
               ghttpProgressCallback progressCallback, ghttpCompletedCallback completedCallback, void *param)
{
    GHIConnection *connection;
    int result;
    if (!URL || !URL[0])
        return -1;
    if (bufferSize < 0)
        return -1;
    if (buffer && !bufferSize)
        return -1;
    if (!g_110d0b78)
        ghttpStartup();
    connection = ghiNewConnection();
    if (!connection)
        return -1;
    connection->request = 0;
    connection->URL = goastrdup(URL);
    if (!connection->URL) {
        ghiFreeConnection(connection);
        return -1;
    }
    if (headers && *headers) {
        connection->sendHeaders = goastrdup(headers);
        if (!connection->sendHeaders) {
            ghiFreeConnection(connection);
            return -1;
        }
    }
    connection->post = post;
    connection->blocking = blocking;
    connection->progressCallback = progressCallback;
    connection->completedCallback = completedCallback;
    connection->callbackParam = param;
    connection->throttle = throttle;
    connection->userBufferSupplied = buffer != NULL;
    if (connection->userBufferSupplied)
        result = ghiInitFixedBuffer(connection, &connection->getFileBuffer, buffer, bufferSize);
    else
        result = ghiInitBuffer(connection, &connection->getFileBuffer, 0x800, 0x800);
    if (!result) {
        ghiFreeConnection(connection);
        return -1;
    }
    if (post && !ghiPostInitState(connection)) {
        ghiFreeConnection(connection);
        return -1;
    }
    if (blocking) {
        while (!ghiProcessConnection(connection))
            msleep(10);
        return 0;
    }
    return connection->connection;
}

// FUNCTION: LOGS 0x1014ba30
int ghiProcessConnection(GHIConnection *connection)
{
    int completed;
    if (connection->processing)
        return 0;
    connection->processing = 1;
    if (connection->state == 0)
        ghiDoSocketInit(connection);
    if (connection->state == 1)
        ghiDoConnecting(connection);
    if (connection->state == 2)
        ghiDoSendingRequest(connection);
    if (connection->state == 3)
        ghiDoPosting(connection);
    if (connection->state == 4)
        ghiDoWaiting(connection);
    if (connection->state == 5)
        ghiDoReceivingStatus(connection);
    if (connection->state == 6)
        ghiDoReceivingHeaders(connection);
    if (connection->state == 7)
        ghiDoReceivingFile(connection);
    if (connection->redirectURL)
        ghiRedirectConnection(connection);
    completed = connection->completed;
    if (completed) {
        ghiSetStatusResult(connection);
        if (connection->saveFile) {
            fclose(connection->saveFile);
            connection->saveFile = NULL;
        }
        ghiCallCompletedCallback(connection);
        ghiFreeConnection(connection);
    } else {
        connection->processing = 0;
    }
    return completed;
}

// FUNCTION: LOGS 0x1014bb30
void ghiSetStatusResult(GHIConnection *connection)
{
    switch (connection->statusCode / 100) {
    case 1:
    case 2:
    case 3:
        return;
    case 4:
        switch (connection->statusCode) {
        case 401:
            connection->result = 9;
            break;
        case 403:
            connection->result = 10;
            break;
        case 404:
        case 410:
            connection->result = 11;
            break;
        default:
            connection->result = 8;
        }
        break;
    case 5:
        connection->result = 12;
        break;
    }
}

// FUNCTION: LOGS 0x1014bbe0
void ghttpThink()
{
    ghiEnumConnections(ghiProcessConnection);
}

// FUNCTION: LOGS 0x1014bbf0
int GOAGetMOTD(int userid, int productid, char *versionuniqueid, int distid, ghttpCompletedCallback callback)
{
    if (!versionuniqueid)
        return 0;
    sprintf(g_110d0d7c, "http://motd.gamespy.com/motd/motd.asp?userid=%d&productid=%d&versionuniqueid=%s&distid=%d&uniqueid=%s",
            userid, productid, versionuniqueid, distid, g_10189284());
    return ghttpGet(g_110d0d7c, (int)callback, NULL, NULL) != -1;
}

// FUNCTION: LOGS 0x1014cce0
int ghiDoReceive(GHIConnection *connection, char *buffer, int *bufferLen)
{
    int rcode, len, error;
    unsigned int now;
    len = *bufferLen - 1;
    if (connection->throttle) {
        now = current_time();
        if (now < connection->lastThrottleRecv + g_10189300)
            return 1;
        connection->lastThrottleRecv = now;
        if (len >= g_101892fc)
            len = g_101892fc;
    }
    rcode = recv(connection->socket, buffer, len, 0);
    if (rcode == SOCKET_ERROR) {
        error = WSAGetLastError();
        if (error == WSAEWOULDBLOCK || error == WSAEINPROGRESS)
            return 1;
        connection->completed = 1;
        connection->result = 5;
        connection->socketError = error;
        connection->connectionClosed = 1;
        return 3;
    }
    if (rcode == 0) {
        connection->connectionClosed = 1;
        return 2;
    }
    buffer[rcode] = 0;
    *bufferLen = rcode;
    return 0;
}

// FUNCTION: LOGS 0x1014cda0
int ghiDoSend(GHIConnection *connection, const char *buffer, int len)
{
    int rcode, error;
    rcode = send(connection->socket, buffer, len, 0);
    if (rcode == SOCKET_ERROR) {
        error = WSAGetLastError();
        if (error == WSAEWOULDBLOCK)
            return 0;
        connection->completed = 1;
        connection->result = 5;
        connection->socketError = error;
        return -1;
    }
    if (connection->state == 3)
        connection->postBytesPosted += rcode;
    return rcode;
}

// FUNCTION: LOGS 0x1014ce00
int ghiTrySendThenBuffer(GHIConnection *connection, const char *buffer, int len)
{
    int rcode = 0;
    if (!connection->sendBuffer.len) {
        rcode = ghiDoSend(connection, buffer, len);
        if (rcode == -1)
            return 0;
        if (rcode == len)
            return 1;
    }
    return ghiAppendDataToBuffer(&connection->sendBuffer, buffer + rcode, len - rcode) ? 2 : 0;
}

// FUNCTION: LOGS 0x1014ce60
GHIConnection *ghiNewConnection()
{
    int i, result;
    GHIConnection *connection;
    gsiLock();
    i = ghiFindFreeSlot();
    if (i == -1) {
        gsiUnlock();
        return NULL;
    }
    connection = g_110d0f8c[i];
    memset(connection, 0, sizeof(GHIConnection));
    connection->inUse = 1;
    connection->connection = i;
    connection->uniqueID = g_110d0f90++;
    connection->request = 0;
    connection->state = 0;
    connection->URL = NULL;
    connection->serverAddress = NULL;
    connection->serverIP = 0;
    connection->serverPort = 0;
    connection->requestPath = NULL;
    connection->sendHeaders = NULL;
    connection->saveFile = NULL;
    connection->blocking = 0;
    connection->result = 0;
    connection->progressCallback = NULL;
    connection->completedCallback = NULL;
    connection->callbackParam = NULL;
    connection->socket = INVALID_SOCKET;
    connection->socketError = 0;
    connection->userBufferSupplied = 0;
    connection->statusMajorVersion = 0;
    connection->statusMinorVersion = 0;
    connection->statusCode = 0;
    connection->statusStringIndex = 0;
    connection->completed = 0;
    connection->fileBytesReceived = 0;
    connection->totalSize = -1;
    connection->redirectURL = NULL;
    connection->redirectCount = 0;
    connection->chunkedTransfer = 0;
    connection->processing = 0;
    connection->throttle = 0;
    connection->lastThrottleRecv = 0;
    connection->post = NULL;
    result = ghiInitBuffer(connection, &connection->sendBuffer, 0x800, 0x1000);
    if (result)
        result = ghiInitBuffer(connection, &connection->recvBuffer, 0x800, 0x800);
    if (!result) {
        ghiFreeConnection(connection);
        gsiUnlock();
        return NULL;
    }
    g_110d0f88++;
    gsiUnlock();
    return connection;
}

// FUNCTION: LOGS 0x1014cfa0
int ghiFindFreeSlot()
{
    int i, oldLen, newLen;
    GHIConnection **tmp;
    for (i = 0; i < g_110d0f84; i++) {
        if (!g_110d0f8c[i]->inUse)
            return i;
    }
    oldLen = g_110d0f84;
    newLen = g_110d0f84 + 4;
    tmp = (GHIConnection **)realloc(g_110d0f8c, newLen * sizeof(GHIConnection *));
    if (!tmp)
        return -1;
    g_110d0f8c = tmp;
    for (i = oldLen; i < newLen; i++) {
        g_110d0f8c[i] = (GHIConnection *)malloc(sizeof(GHIConnection));
        if (!g_110d0f8c[i]) {
            for (i--; i >= oldLen; i--)
                free(g_110d0f8c[i]);
            return -1;
        }
        g_110d0f8c[i]->inUse = 0;
    }
    g_110d0f84 = newLen;
    return oldLen;
}

// FUNCTION: LOGS 0x1014d050
int ghiFreeConnection(GHIConnection *connection)
{
    if (!connection)
        return 0;
    if (!connection->inUse)
        return 0;
    if (connection->connection < 0)
        return 0;
    if (connection->connection >= g_110d0f84)
        return 0;
    gsiLock();
    free(connection->URL);
    free(connection->serverAddress);
    free(connection->requestPath);
    free(connection->sendHeaders);
    free(connection->redirectURL);
    if (connection->saveFile)
        fclose(connection->saveFile);
    if (connection->socket != INVALID_SOCKET) {
        shutdown(connection->socket, 2);
        closesocket(connection->socket);
    }
    ghiFreeBuffer(&connection->sendBuffer);
    ghiFreeBuffer(&connection->recvBuffer);
    ghiFreeBuffer(&connection->getFileBuffer);
    if (connection->postStates)
        ghiPostCleanupState(connection);
    if (connection->post && ghiIsPostAutoFree(connection->post)) {
        ghiFreePost(connection->post);
        connection->post = NULL;
    }
    connection->inUse = 0;
    g_110d0f88--;
    gsiUnlock();
    return 1;
}

// FUNCTION: LOGS 0x1014d160
void ghiEnumConnections(int (*callback)(GHIConnection *connection))
{
    int i;
    if (g_110d0f88 <= 0)
        return;
    gsiLock();
    for (i = 0; i < g_110d0f84; i++) {
        if (g_110d0f8c[i]->inUse)
            callback(g_110d0f8c[i]);
    }
    gsiUnlock();
}

// FUNCTION: LOGS 0x1014d1b0
void ghiRedirectConnection(GHIConnection *connection)
{
    connection->state = 0;
    free(connection->URL);
    connection->URL = connection->redirectURL;
    connection->redirectURL = NULL;
    free(connection->serverAddress);
    connection->serverAddress = NULL;
    connection->serverIP = 0;
    connection->serverPort = 0;
    free(connection->requestPath);
    connection->requestPath = NULL;
    shutdown(connection->socket, 2);
    closesocket(connection->socket);
    connection->socket = INVALID_SOCKET;
    ghiResetBuffer(&connection->sendBuffer);
    ghiResetBuffer(&connection->recvBuffer);
    connection->statusMajorVersion = 0;
    connection->statusMinorVersion = 0;
    connection->statusCode = 0;
    connection->statusStringIndex = 0;
    connection->connectionClosed = 0;
    connection->redirectCount++;
}
