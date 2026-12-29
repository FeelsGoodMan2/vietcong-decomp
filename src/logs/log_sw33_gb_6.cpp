// logs.dll: GameSpy SDK, HTTP client: callbacks and the connection state machine.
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

// The C macro of ctype.h, which C++ does not get.
#undef isspace
#define isspace(c) (MB_CUR_MAX > 1 ? _isctype(c, _SPACE) : _pctype[c] & _SPACE)

extern char *g_110d1394;        // proxy address
extern unsigned short g_110d1398; // proxy port

// FUNCTION: LOGS 0x1014dfb0
void ghiCallCompletedCallback(GHIConnection *connection)
{
    char *buffer;
    int bufferLen, freeBuffer;
    if (!connection->completedCallback)
        return;
    if (connection->request != 0) {
        buffer = NULL;
        bufferLen = 0;
    } else {
        buffer = connection->getFileBuffer.data;
        bufferLen = connection->fileBytesReceived;
    }
    freeBuffer = connection->completedCallback(connection->connection, connection->result, buffer, bufferLen, connection->callbackParam);
    if (buffer && !freeBuffer)
        connection->getFileBuffer.dontFree = 1;
}

// FUNCTION: LOGS 0x1014e000
void ghiCallProgressCallback(GHIConnection *connection, const char *buffer, int bufferLen)
{
    if (connection->progressCallback)
        connection->progressCallback(connection->connection, connection->state, buffer, bufferLen, connection->fileBytesReceived,
                                     connection->totalSize, connection->callbackParam);
}

// FUNCTION: LOGS 0x1014e040
void ghiCallPostCallback(GHIConnection *connection)
{
    if (connection->postCallback)
        connection->postCallback(connection->connection, connection->postBytesPosted, connection->postTotalBytes, connection->postIndex,
                                 ArrayLength(connection->postStates), connection->callbackParam);
}

// FUNCTION: LOGS 0x1014e090
void ghiDoSocketInit(GHIConnection *connection)
{
    char *server;
    hostent *host;
    ghiCallProgressCallback(connection, NULL, 0);
    SocketStartUp();
    if (!ghiParseURL(connection)) {
        connection->completed = 1;
        connection->result = 3;
        return;
    }
    server = g_110d1394;
    if (!server)
        server = connection->serverAddress;
    connection->serverIP = inet_addr(server);
    if (connection->serverIP == INADDR_NONE) {
        host = gethostbyname(server);
        if (!host) {
            connection->completed = 1;
            connection->result = 4;
            return;
        }
        connection->serverIP = *(unsigned int *)host->h_addr_list[0];
    }
    connection->state = 1;
    ghiCallProgressCallback(connection, NULL, 0);
}

// FUNCTION: LOGS 0x1014e120
int ghiParseURL(GHIConnection *connection)
{
    char *URL, *str;
    char tempChar;
    int len;
    if (!connection)
        return 0;
    URL = connection->URL;
    if (!URL)
        return 0;
    if (strncmp(URL, "http://", 7) != 0)
        return 0;
    URL += 7;
    len = strcspn(URL, ":/");
    tempChar = URL[len];
    URL[len] = 0;
    connection->serverAddress = goastrdup(URL);
    if (!connection->serverAddress)
        return 0;
    URL[len] = tempChar;
    URL += len;
    if (*URL == ':') {
        URL++;
        connection->serverPort = (unsigned short)atoi(URL);
        if (!connection->serverPort)
            return 0;
        do {
            URL++;
        } while (*URL && *URL != '/');
    } else {
        connection->serverPort = 80;
    }
    if (!*URL)
        URL = "/";
    connection->requestPath = goastrdup(URL);
    while ((str = strchr(connection->requestPath, ' ')) != NULL)
        *str = '+';
    return connection->requestPath != NULL;
}

// FUNCTION: LOGS 0x1014e210
void ghiDoConnecting(GHIConnection *connection)
{
    int rcode, writeFlag, exceptFlag, error;
    sockaddr_in address;
    if (connection->socket == INVALID_SOCKET) {
        connection->socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (connection->socket == INVALID_SOCKET) {
            connection->completed = 1;
            connection->result = 5;
            connection->socketError = WSAGetLastError();
            return;
        }
        if (!SetSockBlocking(connection->socket, 0)) {
            connection->completed = 1;
            connection->result = 5;
            connection->socketError = WSAGetLastError();
            return;
        }
        if (connection->throttle)
            SetReceiveBufferSize(connection->socket, g_101892fc);
        memset(&address, 0, sizeof(address));
        address.sin_family = AF_INET;
        if (g_110d1394)
            address.sin_port = htons(g_110d1398);
        else
            address.sin_port = htons(connection->serverPort);
        address.sin_addr.s_addr = connection->serverIP;
        rcode = connect(connection->socket, (sockaddr *)&address, sizeof(address));
        if (rcode == SOCKET_ERROR) {
            error = WSAGetLastError();
            if (error != WSAEWOULDBLOCK && error != WSAEINPROGRESS) {
                connection->completed = 1;
                connection->result = 6;
                connection->socketError = error;
                return;
            }
        }
    }
    rcode = SocketSelect(connection->socket, NULL, &writeFlag, &exceptFlag);
    if (!rcode || exceptFlag) {
        connection->completed = 1;
        connection->result = 6;
        if (!rcode)
            connection->socketError = WSAGetLastError();
        return;
    }
    if (writeFlag) {
        connection->state = 2;
        ghiCallProgressCallback(connection, NULL, 0);
    }
}

// FUNCTION: LOGS 0x1014e380
void ghiDoSendingRequest(GHIConnection *connection)
{
    GHIBuffer *buffer;
    char *method;
    if (!connection->sendBuffer.len) {
        if (connection->post)
            method = "POST ";
        else if (connection->request == 3)
            method = "HEAD ";
        else
            method = "GET ";
        buffer = &connection->sendBuffer;
        ghiAppendDataToBuffer(buffer, method, 0);
        if (g_110d1394)
            ghiAppendDataToBuffer(buffer, connection->URL, 0);
        else
            ghiAppendDataToBuffer(buffer, connection->requestPath, 0);
        ghiAppendDataToBuffer(buffer, " HTTP/1.1\r\n", 0);
        if (connection->serverPort == 80) {
            ghiAppendHeaderToBuffer(buffer, "Host", connection->serverAddress);
        } else {
            ghiAppendDataToBuffer(buffer, "Host: ", 0);
            ghiAppendDataToBuffer(buffer, connection->serverAddress, 0);
            ghiAppendCharToBuffer(buffer, ':');
            ghiAppendIntToBuffer(buffer, connection->serverPort);
            ghiAppendDataToBuffer(buffer, "\r\n", 2);
        }
        ghiAppendHeaderToBuffer(buffer, "User-Agent", "GameSpyHTTP/1.0");
        ghiAppendHeaderToBuffer(buffer, "Connection", "close");
        if (connection->post) {
            char temp[16];
            sprintf(temp, "%d", connection->postTotalBytes);
            ghiAppendHeaderToBuffer(buffer, "Content-Length", temp);
            ghiAppendHeaderToBuffer(buffer, "Content-Type", ghiPostGetContentType(connection));
        }
        if (connection->sendHeaders)
            ghiAppendDataToBuffer(buffer, connection->sendHeaders, 0);
        ghiAppendDataToBuffer(buffer, "\r\n", 2);
    }
    if (!ghiSendBufferedData(&connection->sendBuffer, connection))
        return;
    if (connection->sendBuffer.pos < connection->sendBuffer.len)
        return;
    ghiResetBuffer(&connection->sendBuffer);
    if (connection->post) {
        connection->state = 3;
        ghiCallProgressCallback(connection, NULL, 0);
    } else {
        connection->state = 4;
        ghiCallProgressCallback(connection, NULL, 0);
    }
}

// FUNCTION: LOGS 0x1014e540
void ghiDoPosting(GHIConnection *connection)
{
    int oldBytesPosted = connection->postBytesPosted;
    int result = ghiPostDoPosting(connection);
    if (result == 0) {
        ghiPostCleanupState(connection);
        return;
    }
    if (oldBytesPosted != connection->postBytesPosted)
        ghiCallPostCallback(connection);
    if (result == 1) {
        ghiPostCleanupState(connection);
        connection->state = 4;
        ghiCallProgressCallback(connection, NULL, 0);
    }
}

// FUNCTION: LOGS 0x1014e5a0
void ghiDoWaiting(GHIConnection *connection)
{
    int readFlag;
    if (!SocketSelect(connection->socket, &readFlag, NULL, NULL)) {
        connection->completed = 1;
        connection->result = 5;
        connection->socketError = WSAGetLastError();
        return;
    }
    if (readFlag) {
        connection->state = 5;
        ghiCallProgressCallback(connection, NULL, 0);
    }
}

// FUNCTION: LOGS 0x1014e600
void ghiDoReceivingStatus(GHIConnection *connection)
{
    char buffer[1024];
    int bufferLen = sizeof(buffer);
    int result, len;
    char *end;
    result = ghiDoReceive(connection, buffer, &bufferLen);
    if (result == 3)
        return;
    if (result == 2) {
        connection->completed = 1;
        connection->result = 7;
        connection->socketError = WSAGetLastError();
        return;
    }
    if (result == 0) {
        if (!ghiAppendDataToBuffer(&connection->recvBuffer, buffer, bufferLen))
            return;
    }
    end = strstr(connection->recvBuffer.data, "\r\n");
    if (end) {
        *end = 0;
        len = end - connection->recvBuffer.data;
        if (!ghiParseStatus(connection))
            return;
        connection->recvBuffer.pos = len + 2;
        connection->state = 6;
        ghiCallProgressCallback(connection, NULL, 0);
    }
}

// FUNCTION: LOGS 0x1014e6d0
int ghiParseStatus(GHIConnection *connection)
{
    int majorVersion, minorVersion, statusCode, statusStringIndex;
    int rcode;
    rcode = sscanf(connection->recvBuffer.data, "HTTP/%d.%d %d%n", &majorVersion, &minorVersion, &statusCode, &statusStringIndex);
    while (connection->recvBuffer.data[statusStringIndex] && isspace(connection->recvBuffer.data[statusStringIndex]))
        statusStringIndex++;
    if (rcode == 3 && majorVersion >= 1 && statusCode >= 100 && statusCode < 600) {
        connection->statusMajorVersion = majorVersion;
        connection->statusMinorVersion = minorVersion;
        connection->statusCode = statusCode;
        connection->statusStringIndex = statusStringIndex;
        return 1;
    }
    connection->completed = 1;
    connection->result = 7;
    return 0;
}

// FUNCTION: LOGS 0x1014e7b0
void ghiDoReceivingHeaders(GHIConnection *connection)
{
    char buffer[4096];
    int bufferLen = sizeof(buffer);
    int result, fileLen;
    char *headers, *end, *body;
    result = ghiDoReceive(connection, buffer, &bufferLen);
    if (result == 3)
        return;
    if (result == 1) {
        if (connection->recvBuffer.pos == connection->recvBuffer.len)
            return;
    } else if (result == 0) {
        if (!ghiAppendDataToBuffer(&connection->recvBuffer, buffer, bufferLen))
            return;
    }
    headers = connection->recvBuffer.data + connection->recvBuffer.pos;
    end = strstr(headers, "\r\n\r\n");
    if (!end)
        end = strstr(headers, "\n\n");
    if (end) {
        char *contentLength;
        end += 2;
        *end = 0;
        body = end + 2;
        fileLen = connection->recvBuffer.len - (body - connection->recvBuffer.data);
        connection->recvBuffer.len = end - connection->recvBuffer.data;
        if (connection->statusCode / 100 == 1) {
            if (fileLen) {
                memmove(connection->recvBuffer.data, body, fileLen + 1);
                connection->recvBuffer.len = fileLen;
                connection->recvBuffer.pos = 0;
            } else {
                ghiResetBuffer(&connection->recvBuffer);
            }
            connection->state = 5;
            ghiCallProgressCallback(connection, NULL, 0);
            return;
        }
        if (connection->statusCode / 100 == 3) {
            char *location, *p;
            if (connection->redirectCount > 10) {
                connection->completed = 1;
                connection->result = 11;
                return;
            }
            location = strstr(headers, "Location:");
            if (location) {
                location += 9;
                while (isspace(*location))
                    location++;
                p = location;
                while (*p && !isspace(*p))
                    p++;
                *p = 0;
                if (*location == '/') {
                    connection->redirectURL = (char *)malloc(strlen(connection->serverAddress) + strlen(location) + 14);
                    if (!connection->redirectURL) {
                        connection->completed = 1;
                        connection->result = 1;
                    }
                    sprintf(connection->redirectURL, "http://%s:%d%s", connection->serverAddress, connection->serverPort, location);
                } else {
                    connection->redirectURL = goastrdup(location);
                    if (!connection->redirectURL) {
                        connection->completed = 1;
                        connection->result = 1;
                    }
                }
                return;
            }
        }
        contentLength = strstr(headers, "Content-Length:");
        if (contentLength)
            connection->totalSize = atoi(contentLength + 16);
        connection->chunkedTransfer = strstr(headers, "Transfer-Encoding: chunked") != NULL;
        if (connection->chunkedTransfer) {
            connection->chunkHeader[0] = 0;
            connection->chunkHeaderLen = 0;
            connection->chunkBytesLeft = 0;
            connection->chunkReadingState = 0;
        }
        if (connection->request == 3 || connection->request == 4) {
            connection->completed = 1;
            return;
        }
        connection->state = 7;
        if (contentLength && connection->totalSize == 0) {
            connection->completed = 1;
            return;
        }
        if (fileLen > 0)
            ghiProcessIncomingFileData(connection, body, fileLen);
    } else if (result == 2) {
        connection->completed = 1;
        connection->result = 7;
        connection->socketError = WSAGetLastError();
    }
}

// FUNCTION: LOGS 0x1014eb10
int ghiProcessIncomingFileData(GHIConnection *connection, char *data, int len)
{
    char *newline;
    int appendLen;
    if (connection->chunkedTransfer) {
        while (len > 0) {
            if (connection->chunkReadingState == 0) {
                newline = strchr(data, '\n');
                if (newline) {
                    ghiAppendToChunkHeader(connection, data, newline - data - 1);
                    newline++;
                    len -= newline - data;
                    data = newline;
                    connection->chunkBytesLeft = ghiReadChunkSize(connection);
                    if (connection->chunkBytesLeft == -1) {
                        connection->completed = 1;
                        connection->result = 7;
                        return 0;
                    }
                    if (connection->chunkBytesLeft == 0)
                        connection->chunkReadingState = 3;
                    else
                        connection->chunkReadingState = 1;
                } else {
                    ghiAppendToChunkHeader(connection, data, len);
                    return 1;
                }
            } else if (connection->chunkReadingState == 1) {
                appendLen = connection->chunkBytesLeft < len ? connection->chunkBytesLeft : len;
                if (!ghiAppendFileData(connection, data, appendLen))
                    return 0;
                data += appendLen;
                len -= appendLen;
                connection->chunkBytesLeft -= appendLen;
                if (connection->chunkBytesLeft == 0)
                    connection->chunkReadingState = 2;
            } else if (connection->chunkReadingState == 2) {
                newline = strchr(data, '\n');
                if (newline == NULL)
                    return 1;
                newline++;
                len -= newline - data;
                data = newline;
                connection->chunkHeader[0] = 0;
                connection->chunkHeaderLen = 0;
                connection->chunkBytesLeft = 0;
                connection->chunkReadingState = 0;
            } else if (connection->chunkReadingState == 3) {
                connection->completed = 1;
                return 1;
            } else {
                return 0;
            }
        }
        return 1;
    }
    return ghiAppendFileData(connection, data, len);
}

// FUNCTION: LOGS 0x1014ec80
int ghiAppendFileData(GHIConnection *connection, const char *data, int len)
{
    const char *buffer;         // not set for an unknown request type, as in the original
    int bufferLen;
    connection->fileBytesReceived += len;
    if (connection->fileBytesReceived == connection->totalSize || connection->connectionClosed)
        connection->completed = 1;
    if (connection->request == 0) {
        if (!ghiAppendDataToBuffer(&connection->getFileBuffer, data, len))
            return 0;
        buffer = connection->getFileBuffer.data;
        bufferLen = connection->getFileBuffer.len;
    } else if (connection->request == 1) {
        if ((int)fwrite(data, 1, len, connection->saveFile) != len) {
            connection->completed = 1;
            connection->result = 13;
            return 0;
        }
        buffer = data;
        bufferLen = len;
    } else if (connection->request == 2) {
        buffer = data;
        bufferLen = len;
    }
    ghiCallProgressCallback(connection, buffer, bufferLen);
    return 1;
}

// FUNCTION: LOGS 0x1014ed80
int ghiReadChunkSize(GHIConnection *connection)
{
    int size;
    if (sscanf(connection->chunkHeader, "%x", &size) != 1)
        return -1;
    return size;
}

// FUNCTION: LOGS 0x1014edb0
void ghiAppendToChunkHeader(GHIConnection *connection, const char *data, int len)
{
    int n;
    if (!len)
        return;
    if (connection->chunkHeaderLen >= 10)
        return;
    n = 10 - connection->chunkHeaderLen;
    if (n < len)
        len = n;
    memcpy(connection->chunkHeader + connection->chunkHeaderLen, data, len);
    connection->chunkHeaderLen += len;
    connection->chunkHeader[connection->chunkHeaderLen] = 0;
}

// FUNCTION: LOGS 0x1014ee20
void ghiDoReceivingFile(GHIConnection *connection)
{
    char buffer[8192];
    int bufferLen, result;
    while (!connection->completed) {
        bufferLen = sizeof(buffer);
        result = ghiDoReceive(connection, buffer, &bufferLen);
        if (result == 3 || result == 1)
            return;
        if (result == 2) {
            connection->completed = 1;
            return;
        }
        if (!ghiProcessIncomingFileData(connection, buffer, bufferLen))
            return;
    }
}
