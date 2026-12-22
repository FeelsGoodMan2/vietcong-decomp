// logs.dll: Speex codec (1.0 beta), bits.c / misc.c / modes.c.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_BYTES_PER_FRAME 2000

struct SpeexBits {
    char *bytes;                // +0x00
    int nbBits;                 // +0x04
    int bytePtr;                // +0x08
    int bitPtr;                 // +0x0c
    int owner;                  // +0x10
    int overflow;               // +0x14
    int buf_size;               // +0x18
};

struct SpeexSubmode {
    int _00[15];
    int bits_per_frame;         // +0x3c
};

struct SpeexNBMode {
    int frameSize;              // +0x00
    int subframeSize;           // +0x04
    int _08[8];
    SpeexSubmode *submodes[16]; // +0x28
};

struct SpeexMode {
    void *mode;                 // +0x00
    int (*query)(void *mode, int request, void *ptr); // +0x04
    char *modeName;             // +0x08
    int modeID;                 // +0x0c
    int bitstream_version;      // +0x10
    void *(*enc_init)(SpeexMode *m); // +0x14
    void (*enc_destroy)(void *st); // +0x18
    int (*enc)(void *st, float *in, SpeexBits *bits); // +0x1c
    void *(*dec_init)(SpeexMode *m); // +0x20
    void (*dec_destroy)(void *st); // +0x24
    int (*dec)(void *st, SpeexBits *bits, float *out); // +0x28
    int (*enc_ctl)(void *st, int request, void *ptr); // +0x2c
    int (*dec_ctl)(void *st, int request, void *ptr); // +0x30
};

struct VBRState {
    float energy_alpha;         // +0x00
    float average_energy;       // +0x04
    float last_energy;          // +0x08
    float last_log_energy[5];   // +0x0c
    float accum_sum;            // +0x20
    float last_pitch_coef;      // +0x24
    float soft_pitch;           // +0x28
    float last_quality;         // +0x2c
    float noise_level;          // +0x30
    float noise_accum;          // +0x34
    float noise_accum_count;    // +0x38
    int consec_noise;           // +0x3c
};

void *speex_alloc(int size); // 0x1013eb50
void *speex_realloc(void *ptr, int size); // 0x1013eb60
void speex_free(void *ptr); // 0x1013eb80
void speex_warning(char *str); // 0x1013ebd0
void speex_warning_int(char *str, int val); // 0x1013ebf0
void speex_bits_pack(SpeexBits *bits, int data, int nbBits); // 0x1013e740

// FUNCTION: LOGS 0x1013e580
void speex_bits_init(SpeexBits *bits)
{
    int i;
    bits->bytes = (char *)speex_alloc(MAX_BYTES_PER_FRAME);
    bits->buf_size = MAX_BYTES_PER_FRAME;
    for (i = 0; i < bits->buf_size; i++)
        bits->bytes[i] = 0;
    bits->nbBits = 0;
    bits->bytePtr = 0;
    bits->bitPtr = 0;
    bits->owner = 1;
    bits->overflow = 0;
}

// FUNCTION: LOGS 0x1013e5d0
void speex_bits_destroy(SpeexBits *bits)
{
    if (bits->owner)
        speex_free(bits->bytes);
}

// FUNCTION: LOGS 0x1013e5f0
void speex_bits_reset(SpeexBits *bits)
{
    int i;
    for (i = 0; i < bits->buf_size; i++)
        bits->bytes[i] = 0;
    bits->nbBits = 0;
    bits->bytePtr = 0;
    bits->bitPtr = 0;
    bits->overflow = 0;
}

// FUNCTION: LOGS 0x1013e620
void speex_bits_read_from(SpeexBits *bits, char *bytes, int len)
{
    int i;
    if (len > bits->buf_size) {
        speex_warning_int("Packet if larger than allocated buffer: ", len);
        if (bits->owner) {
            char *tmp = (char *)speex_realloc(bits->bytes, len);
            if (tmp) {
                bits->buf_size = len;
                bits->bytes = tmp;
            } else {
                len = bits->buf_size;
                speex_warning("Could not resize input buffer: truncating input");
            }
        } else {
            speex_warning("Do not own input buffer: truncating input");
            len = bits->buf_size;
        }
    }
    for (i = 0; i < len; i++)
        bits->bytes[i] = bytes[i];
    bits->nbBits = len << 3;
    bits->bytePtr = 0;
    bits->bitPtr = 0;
    bits->overflow = 0;
}

static inline void bits_insert_terminator(SpeexBits *bits)
{
    if (bits->bitPtr < 7)
        speex_bits_pack(bits, 0, 1);
    while (bits->bitPtr < 7)
        speex_bits_pack(bits, 1, 1);
}

// FUNCTION: LOGS 0x1013e6c0
int speex_bits_write(SpeexBits *bits, char *bytes, int max_len)
{
    int i;
    int bytePtr, bitPtr, nbBits;
    bitPtr = bits->bitPtr;
    bytePtr = bits->bytePtr;
    nbBits = bits->nbBits;
    bits_insert_terminator(bits);
    bits->bitPtr = bitPtr;
    bits->bytePtr = bytePtr;
    bits->nbBits = nbBits;
    if (max_len > ((bits->nbBits + 7) >> 3))
        max_len = ((bits->nbBits + 7) >> 3);
    for (i = 0; i < max_len; i++)
        bytes[i] = bits->bytes[i];
    return max_len;
}

// FUNCTION: LOGS 0x1013e740
void speex_bits_pack(SpeexBits *bits, int data, int nbBits)
{
    int i;
    unsigned int d = data;
    if (bits->bytePtr + ((nbBits + bits->bitPtr) >> 3) >= bits->buf_size) {
        speex_warning("Buffer too small to pack bits");
        if (bits->owner) {
            char *tmp = (char *)speex_realloc(bits->bytes, ((bits->buf_size + 5) * 3) >> 1);
            if (tmp) {
                for (i = bits->buf_size; i < (((bits->buf_size + 5) * 3) >> 1); i++)
                    tmp[i] = 0;
                bits->buf_size = ((bits->buf_size + 5) * 3) >> 1;
                bits->bytes = tmp;
            } else {
                speex_warning("Could not resize input buffer: not packing");
                return;
            }
        } else {
            speex_warning("Do not own input buffer: not packing");
            return;
        }
    }
    while (nbBits) {
        int bit;
        bit = (d >> (nbBits - 1)) & 1;
        bits->bytes[bits->bytePtr] |= bit << (7 - bits->bitPtr);
        bits->bitPtr++;
        if (bits->bitPtr == 8) {
            bits->bitPtr = 0;
            bits->bytePtr++;
        }
        bits->nbBits++;
        nbBits--;
    }
}

// FUNCTION: LOGS 0x1013e840
unsigned int speex_bits_unpack_unsigned(SpeexBits *bits, int nbBits)
{
    unsigned int d = 0;
    if ((bits->bytePtr << 3) + bits->bitPtr + nbBits > bits->nbBits)
        bits->overflow = 1;
    if (bits->overflow)
        return 0;
    while (nbBits) {
        d <<= 1;
        d |= (bits->bytes[bits->bytePtr] >> (7 - bits->bitPtr)) & 1;
        bits->bitPtr++;
        if (bits->bitPtr == 8) {
            bits->bitPtr = 0;
            bits->bytePtr++;
        }
        nbBits--;
    }
    return d;
}

// FUNCTION: LOGS 0x1013e8c0
int speex_bits_peek(SpeexBits *bits)
{
    if ((bits->bytePtr << 3) + bits->bitPtr + 1 > bits->nbBits)
        bits->overflow = 1;
    if (bits->overflow)
        return 0;
    return (bits->bytes[bits->bytePtr] >> (7 - bits->bitPtr)) & 1;
}

// FUNCTION: LOGS 0x1013e900
void speex_bits_advance(SpeexBits *bits, int n)
{
    int nbytes, nbits;
    if ((bits->bytePtr << 3) + bits->bitPtr + n > bits->nbBits)
        bits->overflow = 1;
    if (bits->overflow)
        return;
    nbytes = n >> 3;
    nbits = n & 7;
    bits->bytePtr += nbytes;
    bits->bitPtr += nbits;
    if (bits->bitPtr > 7) {
        bits->bitPtr -= 8;
        bits->bytePtr++;
    }
}

// FUNCTION: LOGS 0x1013e950
int speex_bits_remaining(SpeexBits *bits)
{
    if (bits->overflow)
        return -1;
    return bits->nbBits - ((bits->bytePtr << 3) + bits->bitPtr);
}

// FUNCTION: LOGS 0x1013e970
void speex_bits_insert_terminator(SpeexBits *bits)
{
    if (bits->bitPtr < 7)
        speex_bits_pack(bits, 0, 1);
    while (bits->bitPtr < 7)
        speex_bits_pack(bits, 1, 1);
}

// FUNCTION: LOGS 0x1013e9b0
void *speex_encoder_init(SpeexMode *mode)
{
    return mode->enc_init(mode);
}

// FUNCTION: LOGS 0x1013e9c0
void *speex_decoder_init(SpeexMode *mode)
{
    return mode->dec_init(mode);
}

// FUNCTION: LOGS 0x1013e9d0
void speex_encoder_destroy(void *state)
{
    (*((SpeexMode **)state))->enc_destroy(state);
}

// FUNCTION: LOGS 0x1013e9e0
int speex_encode(void *state, float *in, SpeexBits *bits)
{
    return (*((SpeexMode **)state))->enc(state, in, bits);
}

// FUNCTION: LOGS 0x1013ea00
void speex_decoder_destroy(void *state)
{
    (*((SpeexMode **)state))->dec_destroy(state);
}

// FUNCTION: LOGS 0x1013ea10
int speex_decode(void *state, SpeexBits *bits, float *out)
{
    return (*((SpeexMode **)state))->dec(state, bits, out);
}

// FUNCTION: LOGS 0x1013ea30
int speex_encoder_ctl(void *state, int request, void *ptr)
{
    return (*((SpeexMode **)state))->enc_ctl(state, request, ptr);
}

// FUNCTION: LOGS 0x1013ea50
int speex_decoder_ctl(void *state, int request, void *ptr)
{
    return (*((SpeexMode **)state))->dec_ctl(state, request, ptr);
}

// FUNCTION: LOGS 0x1013ea70
int nb_mode_query(void *mode, int request, void *ptr)
{
    SpeexNBMode *m = (SpeexNBMode *)mode;
    switch (request) {
    case 0:
        *((int *)ptr) = m->frameSize;
        break;
    case 1:
        if (*((int *)ptr) == 0)
            *((int *)ptr) = 5;
        else if (m->submodes[*((int *)ptr)] == NULL)
            *((int *)ptr) = -1;
        else
            *((int *)ptr) = m->submodes[*((int *)ptr)]->bits_per_frame;
        break;
    default:
        speex_warning_int("Unknown nb_mode_query request: ", request);
        return -1;
    }
    return 0;
}

// FUNCTION: LOGS 0x1013ead0
int wb_mode_query(void *mode, int request, void *ptr)
{
    SpeexNBMode *m = (SpeexNBMode *)mode;
    switch (request) {
    case 0:
        *((int *)ptr) = 2 * m->subframeSize;
        break;
    case 1:
        if (*((int *)ptr) == 0)
            *((int *)ptr) = 4;
        else if (m->submodes[*((int *)ptr)] == NULL)
            *((int *)ptr) = -1;
        else
            *((int *)ptr) = m->submodes[*((int *)ptr)]->bits_per_frame;
        break;
    default:
        speex_warning_int("Unknown wb_mode_query request: ", request);
        return -1;
    }
    return 0;
}

// FUNCTION: LOGS 0x1013eb30
int speex_mode_query(SpeexMode *mode, int request, void *ptr)
{
    return mode->query(mode->mode, request, ptr);
}

// FUNCTION: LOGS 0x1013eb50
void *speex_alloc(int size)
{
    return calloc(size, 1);
}

// FUNCTION: LOGS 0x1013eb60
void *speex_realloc(void *ptr, int size)
{
    return realloc(ptr, size);
}

// FUNCTION: LOGS 0x1013eb80
void speex_free(void *ptr)
{
    free(ptr);
}

// FUNCTION: LOGS 0x1013eb90
void *speex_move(void *dest, void *src, int n)
{
    return memmove(dest, src, n);
}

// FUNCTION: LOGS 0x1013ebb0
void speex_error(char *str)
{
    fprintf(stderr, "Fatal error: %s\n", str);
    exit(1);
}

// FUNCTION: LOGS 0x1013ebd0
void speex_warning(char *str)
{
    fprintf(stderr, "warning: %s\n", str);
}

// FUNCTION: LOGS 0x1013ebf0
void speex_warning_int(char *str, int val)
{
    fprintf(stderr, "warning: %s %d\n", str, val);
}

// FUNCTION: LOGS 0x1013ec10
void speex_rand_vec(float std, float *data, int len)
{
    int i;
    for (i = 0; i < len; i++)
        data[i] += ((((float)rand()) / RAND_MAX) - .5) * std * 3;
}

// FUNCTION: LOGS 0x1013ec50
float speex_rand(float std)
{
    return 3 * std * ((((float)rand()) / RAND_MAX) - .5);
}

// FUNCTION: LOGS 0x1013ec80
void vbr_init(VBRState *vbr)
{
    int i;
    vbr->average_energy = 0;
    vbr->last_energy = 1;
    vbr->accum_sum = 0;
    vbr->energy_alpha = .1;
    vbr->soft_pitch = 0;
    vbr->last_pitch_coef = 0;
    vbr->last_quality = 0;
    vbr->noise_accum = .05 * pow(6000, .3);
    vbr->noise_accum_count = .05;
    vbr->noise_level = vbr->noise_accum / vbr->noise_accum_count;
    vbr->consec_noise = 0;
    for (i = 0; i < 5; i++)
        vbr->last_log_energy[i] = log(6000);
}

// FUNCTION: LOGS 0x1013f990
void sb_encoder_destroy(void **st)
{
    speex_encoder_destroy(st[1]);
    speex_free(st);
}
// FUNCTION: LOGS 0x10140b70
void sb_decoder_destroy(void **st)
{
    speex_decoder_destroy(st[1]);
    speex_free(st);
}
