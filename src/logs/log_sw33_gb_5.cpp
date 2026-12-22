// logs.dll: GameSpy SDK, HTTP client: posting (form data and files) and data buffers.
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

struct GHIPostData {
    int type;                   // +0x00  0 string, 1 file on disk, 2 file in memory
    char *name;                 // +0x04
    union {
        struct {
            char *string;       // +0x08
            int len;            // +0x0c
            int invalidChars;   // +0x10
            int extendedChars;  // +0x14
        } string;
        struct {
            char *filename;     // +0x08
            char *reportFilename; // +0x0c
            char *contentType;  // +0x10
        } fileDisk;
        struct {
            char *buffer;       // +0x08
            int len;            // +0x0c
            char *reportFilename; // +0x10
            char *contentType;  // +0x14
        } fileMemory;
    } data;
};

struct GHIPostState {
    GHIPostData *data;          // +0x00
    int pos;                    // +0x04
    FILE *file;                 // +0x08
    int len;                    // +0x0c
};

int ghiPostGetSize(GHIConnection *connection); // 0x1014d3e0
int ghiPostGetNoFilesSize(GHIConnection *connection); // 0x1014d410
int ghiPostGetHasFilesSize(GHIConnection *connection); // 0x1014d480
int ghiPostStateInit(GHIPostState *state); // 0x1014d5e0
void ghiPostStateCleanup(GHIPostState *state); // 0x1014d660
int ghiPostStateDoPosting(GHIPostState *state, GHIConnection *connection, int first); // 0x1014d800
int ghiPostStringStateDoPosting(GHIPostState *state, GHIConnection *connection); // 0x1014d970
int ghiPostFileDiskStateDoPosting(GHIPostState *state, GHIConnection *connection); // 0x1014da80
int ghiPostFileMemoryStateDoPosting(GHIPostState *state, GHIConnection *connection); // 0x1014db40

extern int g_110d0fa0;          // lengths of the fixed multipart texts
extern int g_110d0f9c;
extern int g_110d0f94;
extern int g_110d0f98;

// FUNCTION: LOGS 0x1014d260
int ghiIsPostAutoFree(GHIPost *post)
{
    return post->autoFree;
}

// FUNCTION: LOGS 0x1014d270
void ghiFreePost(GHIPost *post)
{
    ArrayFree(post->data);
    free(post);
}

// FUNCTION: LOGS 0x1014d290
const char *ghiPostGetContentType(GHIConnection *connection)
{
    if (!connection->post)
        return g_102411a0;
    if (connection->post->hasFiles)
        return "multipart/form-data; boundary=Qr4G823s23d---<<><><<<>--7d118e0536";
    return "application/x-www-form-urlencoded";
}

// FUNCTION: LOGS 0x1014d2c0
int ghiPostInitState(GHIConnection *connection)
{
    int i, len;
    GHIPostData *data;
    GHIPostState state;
    if (!connection->post)
        return 0;
    connection->postIndex = 0;
    connection->postBytesPosted = 0;
    connection->postTotalBytes = 0;
    connection->postCallback = connection->post->callback;
    connection->postParam = connection->post->param;
    len = ArrayLength(connection->post->data);
    connection->postStates = ArrayNew(sizeof(GHIPostState), len, NULL);
    if (!connection->postStates)
        return 0;
    for (i = 0; i < len; i++) {
        data = (GHIPostData *)ArrayNth(connection->post->data, i);
        memset(&state, 0, sizeof(state));
        state.data = data;
        if (!ghiPostStateInit(&state)) {
            for (i--; i >= 0; i--)
                ghiPostStateCleanup((GHIPostState *)ArrayNth(connection->postStates, i));
            ArrayFree(connection->postStates);
            connection->postStates = NULL;
            return 0;
        }
        ArrayAppend(connection->postStates, &state);
    }
    connection->postTotalBytes = ghiPostGetSize(connection);
    return 1;
}

// FUNCTION: LOGS 0x1014d3e0
int ghiPostGetSize(GHIConnection *connection)
{
    if (!connection->post)
        return 0;
    if (connection->post->hasFiles)
        return ghiPostGetHasFilesSize(connection);
    return ghiPostGetNoFilesSize(connection);
}

// FUNCTION: LOGS 0x1014d410
int ghiPostGetNoFilesSize(GHIConnection *connection)
{
    GHIPost *post = connection->post;
    GHIPostData *data;
    int i, num, total = 0;
    num = ArrayLength(post->data);
    if (!num)
        return 0;
    for (i = 0; i < num; i++) {
        data = (GHIPostData *)ArrayNth(post->data, i);
        total += strlen(data->name) + data->data.string.len + data->data.string.extendedChars * 2 + 1;
    }
    total += num - 1;
    return total;
}

// FUNCTION: LOGS 0x1014d480
int ghiPostGetHasFilesSize(GHIConnection *connection)
{
    GHIPost *post = connection->post;
    GHIPostData *data;
    int i, num, total = 0;
    if (!g_110d0fa0) {
        g_110d0fa0 = 0x25;
        g_110d0f9c = 0x54;
        g_110d0f94 = 0x71;
        g_110d0f98 = 0x29;
    }
    num = ArrayLength(post->data);
    for (i = 0; i < num; i++) {
        data = (GHIPostData *)ArrayNth(post->data, i);
        if (data->type == 0) {
            total += g_110d0f9c + strlen(data->name) + data->data.string.len;
        } else if (data->type == 1) {
            total += g_110d0f94 + strlen(data->name) + strlen(data->data.fileDisk.reportFilename) + strlen(data->data.fileDisk.contentType);
            total += ((GHIPostState *)ArrayNth(connection->postStates, i))->len;
        } else if (data->type == 2) {
            total += g_110d0f94 + strlen(data->name) + data->data.fileMemory.len +
                     strlen(data->data.fileMemory.reportFilename) + strlen(data->data.fileMemory.contentType);
        } else {
            return 0;
        }
    }
    total += g_110d0f98;
    return total;
}

// FUNCTION: LOGS 0x1014d5e0
int ghiPostStateInit(GHIPostState *state)
{
    int type = state->data->type;
    state->pos = -1;
    if (type == 0)
        goto ok;
    if (type == 1) {
        state->file = fopen(state->data->data.fileDisk.filename, "rb");
        if (!state->file || fseek(state->file, 0, SEEK_END) != 0 || (state->len = ftell(state->file)) == -1)
            goto fail;
        rewind(state->file);
        return 1;
    }
    if (type == 2) {
    ok:
        return 1;
    }
fail:
    return 0;
}

// FUNCTION: LOGS 0x1014d660
void ghiPostStateCleanup(GHIPostState *state)
{
    if (state->data->type == 0) {
    } else if (state->data->type == 1) {
        if (state->file)
            fclose(state->file);
        state->file = NULL;
    }
}

// FUNCTION: LOGS 0x1014d690
void ghiPostCleanupState(GHIConnection *connection)
{
    int i, len;
    if (connection->postStates) {
        len = ArrayLength(connection->postStates);
        for (i = 0; i < len; i++)
            ghiPostStateCleanup((GHIPostState *)ArrayNth(connection->postStates, i));
        ArrayFree(connection->postStates);
        connection->postStates = NULL;
    }
    if (connection->post && connection->post->autoFree) {
        ghiFreePost(connection->post);
        connection->post = NULL;
    }
}

// STUB: LOGS 0x1014d710 first return 0 reuses eax, original clears it
int ghiPostDoPosting(GHIConnection *connection)
{
    int len, result;
    GHIPostState *state;
    len = ArrayLength(connection->postStates);
    if (connection->sendBuffer.len) {
        if (!ghiSendBufferedData(&connection->sendBuffer, connection))
            return 0;
        if (connection->sendBuffer.pos < connection->sendBuffer.len)
            return 2;
        ghiResetBuffer(&connection->sendBuffer);
        if (connection->postIndex == len)
            return 1;
    }
    while (connection->postIndex < len) {
        state = (GHIPostState *)ArrayNth(connection->postStates, connection->postIndex);
        result = ghiPostStateDoPosting(state, connection, connection->postIndex == 0);
        if (result == 0)
            return 0;
        if (result == 2)
            return 2;
        connection->postIndex++;
    }
    if (connection->post->hasFiles) {
        if (!ghiTrySendThenBuffer(connection, "\r\n--Qr4G823s23d---<<><><<<>--7d118e0536--\r\n", 0x2b))
            return 0;
    }
    return connection->sendBuffer.len ? 2 : 1;
}

// FUNCTION: LOGS 0x1014d800
int ghiPostStateDoPosting(GHIPostState *state, GHIConnection *connection, int first)
{
    char buffer[2048];
    int result;
    if (state->pos == -1) {
        state->pos = 0;
        if (!connection->post->hasFiles) {
            if (first)
                sprintf(buffer, "%s=", state->data->name);
            else
                sprintf(buffer, "&%s=", state->data->name);
        } else if (state->data->type == 0) {
            sprintf(buffer, "%sContent-Disposition: form-data; name=\"%s\"\r\n\r\n",
                    first ? "--Qr4G823s23d---<<><><<<>--7d118e0536\r\n" : "\r\n--Qr4G823s23d---<<><><<<>--7d118e0536\r\n",
                    state->data->name);
        } else if (state->data->type == 1 || state->data->type == 2) {
            char *reportFilename, *contentType;
            if (state->data->type == 1) {
                reportFilename = state->data->data.fileDisk.reportFilename;
                contentType = state->data->data.fileDisk.contentType;
            } else {
                reportFilename = state->data->data.fileMemory.reportFilename;
                contentType = state->data->data.fileMemory.contentType;
            }
            sprintf(buffer, "%sContent-Disposition: form-data; name=\"%s\"; filename=\"%s\"\r\nContent-Type: %s\r\n\r\n",
                    first ? "--Qr4G823s23d---<<><><<<>--7d118e0536\r\n" : "\r\n--Qr4G823s23d---<<><><<<>--7d118e0536\r\n",
                    state->data->name, reportFilename, contentType);
        }
        result = ghiTrySendThenBuffer(connection, buffer, strlen(buffer));
        if (result == 0)
            return 0;
        if (result == 2)
            return 2;
    }
    if (state->data->type == 0)
        return ghiPostStringStateDoPosting(state, connection);
    if (state->data->type == 1)
        return ghiPostFileDiskStateDoPosting(state, connection);
    return ghiPostFileMemoryStateDoPosting(state, connection);
}

// FUNCTION: LOGS 0x1014d970
int ghiPostStringStateDoPosting(GHIPostState *state, GHIConnection *connection)
{
    GHIPostData *data = state->data;
    int c, i, len, result;
    if (!data->data.string.len)
        return 1;
    if (!connection->post->hasFiles && data->data.string.invalidChars) {
        const char *string = data->data.string.string;
        char hex[4] = "%00";
        for (i = 0; (c = string[i]) != 0; i++) {
            if (strchr("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_@-.*", c)) {
                ghiAppendCharToBuffer(&connection->sendBuffer, c);
            } else if (c == ' ') {
                ghiAppendCharToBuffer(&connection->sendBuffer, '+');
            } else {
                hex[1] = "0123456789ABCDEF"[c / 16];
                hex[2] = "0123456789ABCDEF"[c % 16];
                ghiAppendDataToBuffer(&connection->sendBuffer, hex, 3);
            }
        }
        return 1;
    }
    len = data->data.string.len - state->pos;
    result = ghiDoSend(connection, data->data.string.string, len);
    if (result == -1)
        return 0;
    state->pos += result;
    return result == len ? 1 : 2;
}

// FUNCTION: LOGS 0x1014da80
int ghiPostFileDiskStateDoPosting(GHIPostState *state, GHIConnection *connection)
{
    char buffer[4096];
    int len, result;
    while ((len = fread(buffer, 1, sizeof(buffer), state->file)) > 0) {
        state->pos += len;
        if (state->pos > state->len)
            break;
        result = ghiTrySendThenBuffer(connection, buffer, len);
        if (result == 0)
            return 0;
        if (state->pos == state->len)
            return 1;
        if (result != 1)
            return 2;
    }
    connection->completed = 1;
    connection->result = 14;
    return 0;
}

// FUNCTION: LOGS 0x1014db40
int ghiPostFileMemoryStateDoPosting(GHIPostState *state, GHIConnection *connection)
{
    int len, result;
    if (!state->data->data.fileMemory.len)
        return 1;
    len = state->data->data.fileMemory.len - state->pos;
    result = ghiDoSend(connection, state->data->data.fileMemory.buffer + state->pos, len);
    if (result == -1)
        return 0;
    state->pos += result;
    return result == len ? 1 : 2;
}

// FUNCTION: LOGS 0x1014dba0
int ghiInitBuffer(GHIConnection *connection, GHIBuffer *buffer, int initialSize, int sizeIncrement)
{
    if (!connection)
        return 0;
    if (!buffer)
        return 0;
    if (initialSize <= 0)
        return 0;
    if (sizeIncrement <= 0)
        return 0;
    buffer->connection = connection;
    buffer->data = NULL;
    buffer->size = 0;
    buffer->len = 0;
    buffer->pos = 0;
    buffer->sizeIncrement = sizeIncrement;
    buffer->fixed = 0;
    buffer->dontFree = 0;
    if (!ghiResizeBuffer(buffer, initialSize))
        return 0;
    buffer->data[0] = 0;
    return 1;
}

// FUNCTION: LOGS 0x1014dc10
int ghiResizeBuffer(GHIBuffer *buffer, int sizeIncrement)
{
    char *tmp;
    int newSize;
    if (!buffer)
        return 0;
    if (sizeIncrement <= 0)
        return 0;
    newSize = buffer->size + sizeIncrement;
    tmp = (char *)realloc(buffer->data, newSize);
    if (!tmp)
        return 0;
    buffer->data = tmp;
    buffer->size = newSize;
    return 1;
}

// FUNCTION: LOGS 0x1014dc60
int ghiInitFixedBuffer(GHIConnection *connection, GHIBuffer *buffer, char *userBuffer, int size)
{
    if (!connection)
        return 0;
    if (!buffer)
        return 0;
    if (!userBuffer)
        return 0;
    if (size <= 0)
        return 0;
    buffer->connection = connection;
    buffer->data = userBuffer;
    buffer->size = size;
    buffer->len = 0;
    buffer->sizeIncrement = 0;
    buffer->fixed = 1;
    buffer->dontFree = 1;
    buffer->data[0] = 0;
    return 1;
}

// FUNCTION: LOGS 0x1014dcc0
void ghiFreeBuffer(GHIBuffer *buffer)
{
    if (!buffer)
        return;
    if (!buffer->data)
        return;
    if (!buffer->dontFree)
        free(buffer->data);
    memset(buffer, 0, sizeof(GHIBuffer));
}

// FUNCTION: LOGS 0x1014dcf0
int ghiAppendDataToBuffer(GHIBuffer *buffer, const char *data, int dataLen)
{
    int newLen;
    if (!buffer)
        return 0;
    if (!data)
        return 0;
    if (dataLen < 0)
        return 0;
    if (dataLen == 0)
        dataLen = strlen(data);
    newLen = buffer->len + dataLen;
    while (newLen >= buffer->size) {
        if (buffer->fixed) {
            buffer->connection->completed = 1;
            buffer->connection->result = 2;
            return 0;
        }
        if (!ghiResizeBuffer(buffer, buffer->sizeIncrement)) {
            buffer->connection->completed = 1;
            buffer->connection->result = 1;
            return 0;
        }
    }
    memcpy(buffer->data + buffer->len, data, dataLen);
    buffer->len = newLen;
    buffer->data[buffer->len] = 0;
    return 1;
}

// FUNCTION: LOGS 0x1014ddc0
int ghiAppendHeaderToBuffer(GHIBuffer *buffer, const char *name, const char *value)
{
    if (!ghiAppendDataToBuffer(buffer, name, 0))
        return 0;
    if (!ghiAppendDataToBuffer(buffer, ": ", 2))
        return 0;
    if (!ghiAppendDataToBuffer(buffer, value, 0))
        return 0;
    if (!ghiAppendDataToBuffer(buffer, "\r\n", 2))
        return 0;
    return 1;
}

// FUNCTION: LOGS 0x1014de20
int ghiAppendCharToBuffer(GHIBuffer *buffer, int c)
{
    if (!buffer)
        return 0;
    if (buffer->len + 1 >= buffer->size) {
        if (buffer->fixed) {
            buffer->connection->completed = 1;
            buffer->connection->result = 2;
            return 0;
        }
        if (!ghiResizeBuffer(buffer, buffer->sizeIncrement)) {
            buffer->connection->completed = 1;
            buffer->connection->result = 1;
            return 0;
        }
    }
    buffer->data[buffer->len] = (char)c;
    buffer->len++;
    buffer->data[buffer->len] = 0;
    return 1;
}

// FUNCTION: LOGS 0x1014deb0
int ghiAppendIntToBuffer(GHIBuffer *buffer, int i)
{
    char str[16];
    sprintf(str, "%d", i);
    return ghiAppendDataToBuffer(buffer, str, 0);
}

// FUNCTION: LOGS 0x1014dee0
void ghiResetBuffer(GHIBuffer *buffer)
{
    buffer->len = 0;
    buffer->pos = 0;
    buffer->data[0] = 0;
}

// STUB: LOGS 0x1014df00 eax/edx swap (pos, data)
int ghiSendBufferedData(GHIBuffer *buffer, GHIConnection *connection)
{
    int writeFlag, exceptFlag, result;
    do {
        if (!SocketSelect(connection->socket, NULL, &writeFlag, &exceptFlag) || exceptFlag) {
            connection->completed = 1;
            connection->result = 5;
            connection->socketError = WSAGetLastError();
            return 0;
        }
        if (!writeFlag)
            return 1;
        result = ghiDoSend(connection, connection->sendBuffer.data + connection->sendBuffer.pos,
                           connection->sendBuffer.len - connection->sendBuffer.pos);
        if (result == -1)
            return 0;
        connection->sendBuffer.pos += result;
    } while (connection->sendBuffer.pos < connection->sendBuffer.len);
    return 1;
}
