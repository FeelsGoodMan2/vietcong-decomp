// logs.dll: Speex codec (1.0 beta), decoder set-up, lost frames, 3-tap pitch and split codebook search.
#include <math.h>

#define NULL 0
#define ALIGN(stack, size) (stack += ((size) - (long)(stack)) & ((size) - 1))
#define PUSH(stack, size, type) (ALIGN((stack), sizeof(type)), (stack) += ((size) * sizeof(type)), (type *)((stack) - (size) * sizeof(type)))
#define QMF_ORDER 64

struct SpeexBits;

struct SpeexCallback {
    int callback_id;            // +0x00
    int (*func)(SpeexBits *bits, void *state, void *data); // +0x04
    void *data;                 // +0x08
    void *reserved1;            // +0x0c
    int reserved2;              // +0x10
};

struct CombFilterMem {
    int last_pitch;             // +0x00
    float last_pitch_gain[3];   // +0x04
    float smooth_gain;          // +0x10
};

struct SpeexSubmode {
    int _00[12];
    float lpc_enh_k1;           // +0x30
    float lpc_enh_k2;           // +0x34
};

struct SpeexNBMode {
    int frameSize;              // +0x00
    int subframeSize;           // +0x04
    int lpcSize;                // +0x08
    int bufSize;                // +0x0c
    int pitchStart;             // +0x10
    int pitchEnd;               // +0x14
    float gamma1;               // +0x18
    float gamma2;               // +0x1c
    float lag_factor;           // +0x20
    float lpc_floor;            // +0x24
    SpeexSubmode *submodes[16]; // +0x28
    int defaultSubmode;         // +0x68
};

struct SpeexMode {
    void *mode;                 // +0x00
};

struct SpeexSBMode {
    SpeexMode *nb_mode;         // +0x00
    int frameSize;              // +0x04
    int subframeSize;           // +0x08
    int lpcSize;                // +0x0c
    int _10[6];
    SpeexSubmode *submodes[8];  // +0x28
    int defaultSubmode;         // +0x48
};

struct DecState {
    SpeexMode *mode;            // +0x00
    int first;                  // +0x04
    int count_lost;             // +0x08
    int frameSize;              // +0x0c
    int subframeSize;           // +0x10
    int nbSubframes;            // +0x14
    int windowSize;             // +0x18
    int lpcSize;                // +0x1c
    int bufSize;                // +0x20
    int min_pitch;              // +0x24
    int max_pitch;              // +0x28
    int sampling_rate;          // +0x2c
    float last_ol_gain;         // +0x30
    float gamma1;               // +0x34
    float gamma2;               // +0x38
    char *stack;                // +0x3c
    float *inBuf;               // +0x40
    float *frame;               // +0x44
    float *excBuf;              // +0x48
    float *exc;                 // +0x4c
    float *innov;               // +0x50
    float *qlsp;                // +0x54
    float *old_qlsp;            // +0x58
    float *interp_qlsp;         // +0x5c
    float *interp_qlpc;         // +0x60
    float *mem_sp;              // +0x64
    float *pi_gain;             // +0x68
    int last_pitch;             // +0x6c
    float last_pitch_gain;      // +0x70
    float pitch_gain_buf[3];    // +0x74
    int pitch_gain_buf_idx;     // +0x80
    int encode_submode;         // +0x84
    SpeexSubmode **submodes;    // +0x88
    int submodeID;              // +0x8c
    int lpc_enh_enabled;        // +0x90
    CombFilterMem *comb_mem;    // +0x94
    SpeexCallback speex_callbacks[16]; // +0x98
    SpeexCallback user_callback; // +0x1d8
    float voc_m1;               // +0x1ec
    float voc_m2;               // +0x1f0
    float voc_mean;             // +0x1f4
    int voc_offset;             // +0x1f8
    int dtx_enabled;            // +0x1fc
};

struct SBDecState {
    SpeexMode *mode;            // +0x00
    void *st_low;               // +0x04
    int full_frame_size;        // +0x08
    int frame_size;             // +0x0c
    int subframeSize;           // +0x10
    int nbSubframes;            // +0x14
    int lpcSize;                // +0x18
    int first;                  // +0x1c
    int sampling_rate;          // +0x20
    int lpc_enh_enabled;        // +0x24
    char *stack;                // +0x28
    float *x0d;                 // +0x2c
    float *x1d;                 // +0x30
    float *high;                // +0x34
    float *y0;                  // +0x38
    float *y1;                  // +0x3c
    float *g0_mem;              // +0x40
    float *g1_mem;              // +0x44
    float *exc;                 // +0x48
    float *qlsp;                // +0x4c
    float *old_qlsp;            // +0x50
    float *interp_qlsp;         // +0x54
    float *interp_qlpc;         // +0x58
    float *mem_sp;              // +0x5c
    float *pi_gain;             // +0x60
    int encode_submode;         // +0x64
    SpeexSubmode **submodes;    // +0x68
    int submodeID;              // +0x6c
};

struct split_cb_params {
    int subvect_size;           // +0x00
    int nb_subvect;             // +0x04
    signed char *shape_cb;      // +0x08
    int shape_bits;             // +0x0c
    int have_sign;              // +0x10
};

struct ltp_params {
    signed char *gain_cdbk;     // +0x00
    int gain_bits;              // +0x04
    int pitch_bits;             // +0x08
};

extern float g_101869d8[64];    // h0
extern float g_10186ad8[64];    // h1

void *speex_alloc(int size); // 0x1013eb50
void speex_free(void *ptr); // 0x1013eb80
void speex_rand_vec(float std, float *data, int len); // 0x1013ec10
void *speex_decoder_init(SpeexMode *mode); // 0x1013e9c0
int speex_decoder_ctl(void *state, int request, void *ptr); // 0x1013ea50
void speex_bits_pack(SpeexBits *bits, int data, int nbBits); // 0x1013e740
unsigned int speex_bits_unpack_unsigned(SpeexBits *bits, int nbBits); // 0x1013e840
void comp_filter_mem_init(CombFilterMem *mem); // 0x10148430
int speex_default_user_handler(SpeexBits *bits, void *state, void *data); // 0x10148f90
void bw_lpc(float gamma, float *lpc_in, float *lpc_out, int order); // 0x10147cf0
void filter_mem2(float *x, float *num, float *den, float *y, int N, int ord, float *mem); // 0x10147d50
void iir_mem2(float *x, float *den, float *y, int N, int ord, float *mem); // 0x10147df0
void fir_mem_up(float *x, float *a, float *y, int N, int M, float *mem, char *stack); // 0x10148210
void residue_percep_zero(float *xx, float *ak, float *awk1, float *awk2, float *y, int N, int ord, char *stack); // 0x10147fb0
void vbr_destroy(void *vbr); // 0x100e8a60
void open_loop_nbest_pitch(float *sw, int start, int end, int len, int *pitch, float *gain, int N, char *stack); // 0x10146dc0
float pitch_gain_search_3tap(float *target, float *ak, float *awk1, float *awk2, float *exc, void *par, int pitch, int p, int nsf,
                             SpeexBits *bits, char *stack, float *exc2, float *r, int *cdbk_index, int cdbk_offset); // 0x10147420

// FUNCTION: LOGS 0x101409a0
void *sb_decoder_init(SpeexMode *m)
{
    SBDecState *st;
    SpeexSBMode *mode;
    st = (SBDecState *)speex_alloc(sizeof(SBDecState) + 6000 * sizeof(float));
    st->mode = m;
    mode = (SpeexSBMode *)m->mode;
    st->encode_submode = 1;
    st->stack = ((char *)st) + sizeof(SBDecState);
    st->st_low = speex_decoder_init(mode->nb_mode);
    st->full_frame_size = 2 * mode->frameSize;
    st->frame_size = mode->frameSize;
    st->subframeSize = mode->subframeSize;
    st->nbSubframes = mode->frameSize / mode->subframeSize;
    st->lpcSize = mode->lpcSize;
    speex_decoder_ctl(st->st_low, 25, &st->sampling_rate);
    st->sampling_rate *= 2;
    st->submodes = mode->submodes;
    st->submodeID = mode->defaultSubmode;
    st->first = 1;
    st->x0d = PUSH(st->stack, st->frame_size, float);
    st->x1d = PUSH(st->stack, st->frame_size, float);
    st->high = PUSH(st->stack, st->full_frame_size, float);
    st->y0 = PUSH(st->stack, st->full_frame_size, float);
    st->y1 = PUSH(st->stack, st->full_frame_size, float);
    st->g0_mem = PUSH(st->stack, QMF_ORDER, float);
    st->g1_mem = PUSH(st->stack, QMF_ORDER, float);
    st->exc = PUSH(st->stack, st->frame_size, float);
    st->qlsp = PUSH(st->stack, st->lpcSize, float);
    st->old_qlsp = PUSH(st->stack, st->lpcSize, float);
    st->interp_qlsp = PUSH(st->stack, st->lpcSize, float);
    st->interp_qlpc = PUSH(st->stack, st->lpcSize + 1, float);
    st->pi_gain = PUSH(st->stack, st->nbSubframes, float);
    st->mem_sp = PUSH(st->stack, 2 * st->lpcSize, float);
    st->lpc_enh_enabled = 0;
    return st;
}

// STUB: LOGS 0x10141400 k3 is spilled to the stack before the first bw_lpc call
void sb_decode_lost(SBDecState *st, short *out, int dtx, char *stack)
{
    int i;
    float *awk1, *awk2, *awk3;
    int saved_modeid = 0;
    if (dtx) {
        saved_modeid = st->submodeID;
        st->submodeID = 1;
    } else {
        bw_lpc(0.99f, st->interp_qlpc, st->interp_qlpc, st->lpcSize);
    }
    st->first = 1;
    awk1 = PUSH(stack, st->lpcSize + 1, float);
    awk2 = PUSH(stack, st->lpcSize + 1, float);
    awk3 = PUSH(stack, st->lpcSize + 1, float);
    if (st->lpc_enh_enabled) {
        float k1, k2, k3;
        if (st->submodes[st->submodeID] != NULL) {
            k1 = st->submodes[st->submodeID]->lpc_enh_k1;
            k2 = st->submodes[st->submodeID]->lpc_enh_k2;
        } else {
            k1 = k2 = .7;
        }
        k3 = k1 - k2;
        bw_lpc(k1, st->interp_qlpc, awk1, st->lpcSize);
        bw_lpc(k2, st->interp_qlpc, awk2, st->lpcSize);
        bw_lpc(k3, st->interp_qlpc, awk3, st->lpcSize);
    }
    if (!dtx) {
        for (i = 0; i < st->frame_size; i++)
            st->exc[i] *= .9;
    }
    for (i = 0; i < st->frame_size; i++)
        st->high[i] = st->exc[i];
    if (st->lpc_enh_enabled) {
        filter_mem2(st->high, awk2, awk1, st->high, st->frame_size, st->lpcSize, st->mem_sp + st->lpcSize);
        filter_mem2(st->high, awk3, st->interp_qlpc, st->high, st->frame_size, st->lpcSize, st->mem_sp);
    } else {
        for (i = 0; i < st->lpcSize; i++)
            st->mem_sp[st->lpcSize + i] = 0;
        iir_mem2(st->high, st->interp_qlpc, st->high, st->frame_size, st->lpcSize, st->mem_sp);
    }
    fir_mem_up(st->x0d, g_101869d8, st->y0, st->full_frame_size, QMF_ORDER, st->g0_mem, stack);
    fir_mem_up(st->high, g_10186ad8, st->y1, st->full_frame_size, QMF_ORDER, st->g1_mem, stack);
    for (i = 0; i < st->full_frame_size; i++) {
        float sig = 2 * (st->y0[i] - st->y1[i]);
        if (sig > 32767)
            out[i] = 32767;
        else if (sig < -32767)
            out[i] = -32767;
        else
            out[i] = sig;
    }
    if (dtx)
        st->submodeID = saved_modeid;
}

// FUNCTION: LOGS 0x101430b0
void nb_encoder_destroy(void *state)
{
    vbr_destroy(((void **)state)[0xc4 / 4]);
    speex_free(state);
}

// FUNCTION: LOGS 0x10144590
void *nb_decoder_init(SpeexMode *m)
{
    DecState *st;
    SpeexNBMode *mode;
    int i;
    mode = (SpeexNBMode *)m->mode;
    st = (DecState *)speex_alloc(sizeof(DecState) + 4000 * sizeof(float));
    st->mode = m;
    st->stack = ((char *)st) + sizeof(DecState);
    st->encode_submode = 1;
    st->first = 1;
    st->frameSize = mode->frameSize;
    st->windowSize = st->frameSize * 3 / 2;
    st->nbSubframes = mode->frameSize / mode->subframeSize;
    st->subframeSize = mode->subframeSize;
    st->lpcSize = mode->lpcSize;
    st->bufSize = mode->bufSize;
    st->gamma1 = mode->gamma1;
    st->gamma2 = mode->gamma2;
    st->min_pitch = mode->pitchStart;
    st->max_pitch = mode->pitchEnd;
    st->submodes = mode->submodes;
    st->submodeID = mode->defaultSubmode;
    st->lpc_enh_enabled = 0;
    st->inBuf = PUSH(st->stack, st->bufSize, float);
    st->frame = st->inBuf + st->bufSize - st->windowSize;
    st->excBuf = PUSH(st->stack, st->bufSize, float);
    st->exc = st->excBuf + st->bufSize - st->windowSize;
    for (i = 0; i < st->bufSize; i++)
        st->inBuf[i] = 0;
    for (i = 0; i < st->bufSize; i++)
        st->excBuf[i] = 0;
    st->innov = PUSH(st->stack, st->frameSize, float);
    st->interp_qlpc = PUSH(st->stack, st->lpcSize + 1, float);
    st->qlsp = PUSH(st->stack, st->lpcSize, float);
    st->old_qlsp = PUSH(st->stack, st->lpcSize, float);
    st->interp_qlsp = PUSH(st->stack, st->lpcSize, float);
    st->mem_sp = PUSH(st->stack, 5 * st->lpcSize, float);
    st->comb_mem = (CombFilterMem *)PUSH(st->stack, 5, float);
    comp_filter_mem_init(st->comb_mem);
    st->pi_gain = PUSH(st->stack, st->nbSubframes, float);
    st->last_pitch = 40;
    st->count_lost = 0;
    st->pitch_gain_buf[0] = st->pitch_gain_buf[1] = st->pitch_gain_buf[2] = 0;
    st->pitch_gain_buf_idx = 0;
    st->sampling_rate = 8000;
    st->last_ol_gain = 0;
    st->user_callback.func = &speex_default_user_handler;
    st->user_callback.data = NULL;
    for (i = 0; i < 16; i++)
        st->speex_callbacks[i].func = NULL;
    st->voc_m1 = st->voc_m2 = st->voc_mean = 0;
    st->voc_offset = 0;
    st->dtx_enabled = 0;
    return st;
}

// FUNCTION: LOGS 0x10144840
void nb_decoder_destroy(void *state)
{
    speex_free(state);
}

// FUNCTION: LOGS 0x10146bf0
void split_cb_shape_sign_unquant(float *exc, void *par, int nsf, SpeexBits *bits, char *stack)
{
    int i, j;
    int *ind, *signs;
    signed char *shape_cb;
    int subvect_size, nb_subvect;
    split_cb_params *params;
    int have_sign;
    params = (split_cb_params *)par;
    subvect_size = params->subvect_size;
    nb_subvect = params->nb_subvect;
    shape_cb = params->shape_cb;
    have_sign = params->have_sign;
    ind = PUSH(stack, nb_subvect, int);
    signs = PUSH(stack, nb_subvect, int);
    for (i = 0; i < nb_subvect; i++) {
        if (have_sign)
            signs[i] = speex_bits_unpack_unsigned(bits, 1);
        else
            signs[i] = 0;
        ind[i] = speex_bits_unpack_unsigned(bits, params->shape_bits);
    }
    for (i = 0; i < nb_subvect; i++) {
        float s = 1.0;
        if (signs[i])
            s = -1.0;
        for (j = 0; j < subvect_size; j++)
            exc[subvect_size * i + j] += s * 0.03125 * shape_cb[ind[i] * subvect_size + j];
    }
}

// FUNCTION: LOGS 0x10146d30
void noise_codebook_quant(float *target, float *ak, float *awk1, float *awk2, void *par, int p, int nsf, float *exc, float *r, SpeexBits *bits, char *stack, int complexity)
{
    int i;
    float *tmp = PUSH(stack, nsf, float);
    residue_percep_zero(target, ak, awk1, awk2, tmp, nsf, p, stack);
    for (i = 0; i < nsf; i++)
        exc[i] += tmp[i];
    for (i = 0; i < nsf; i++)
        target[i] = 0;
}

// FUNCTION: LOGS 0x10146da0
void noise_codebook_unquant(float *exc, void *par, int nsf, SpeexBits *bits, char *stack)
{
    speex_rand_vec(1, exc, nsf);
}

// FUNCTION: LOGS 0x10147200
int pitch_search_3tap(float *target, float *sw, float *ak, float *awk1, float *awk2, float *exc, void *par, int start, int end, float pitch_coef,
                      int p, int nsf, SpeexBits *bits, char *stack, float *exc2, float *r, int complexity, int cdbk_offset)
{
    int i, j;
    int cdbk_index, pitch = 0, best_gain_index = 0;
    float *best_exc;
    int best_pitch = 0;
    float err, best_err = -1;
    int N;
    ltp_params *params;
    int *nbest;
    float *gains;
    N = complexity;
    if (N > 10)
        N = 10;
    nbest = PUSH(stack, N, int);
    gains = PUSH(stack, N, float);
    params = (ltp_params *)par;
    if (N == 0 || end < start) {
        speex_bits_pack(bits, 0, params->pitch_bits);
        speex_bits_pack(bits, 0, params->gain_bits);
        for (i = 0; i < nsf; i++)
            exc[i] = 0;
        return start;
    }
    best_exc = PUSH(stack, nsf, float);
    if (N > end - start + 1)
        N = end - start + 1;
    open_loop_nbest_pitch(sw, start, end, nsf, nbest, gains, N, stack);
    for (i = 0; i < N; i++) {
        pitch = nbest[i];
        for (j = 0; j < nsf; j++)
            exc[j] = 0;
        err = pitch_gain_search_3tap(target, ak, awk1, awk2, exc, par, pitch, p, nsf, bits, stack, exc2, r, &cdbk_index, cdbk_offset);
        if (err < best_err || best_err < 0) {
            for (j = 0; j < nsf; j++)
                best_exc[j] = exc[j];
            best_err = err;
            best_pitch = pitch;
            best_gain_index = cdbk_index;
        }
    }
    speex_bits_pack(bits, best_pitch - start, params->pitch_bits);
    speex_bits_pack(bits, best_gain_index, params->gain_bits);
    for (i = 0; i < nsf; i++)
        exc[i] = best_exc[i];
    return pitch;
}

// FUNCTION: LOGS 0x10147c20
int forced_pitch_quant(float *target, float *sw, float *ak, float *awk1, float *awk2, float *exc, void *par, int start, int end, float pitch_coef,
                       int p, int nsf, SpeexBits *bits, char *stack, float *exc2, float *r, int complexity, int cdbk_offset)
{
    int i;
    if (pitch_coef > .99)
        pitch_coef = .99;
    for (i = 0; i < nsf; i++)
        exc[i] = exc[i - start] * pitch_coef;
    return start;
}

// FUNCTION: LOGS 0x10147c80
void forced_pitch_unquant(float *exc, int start, int end, float pitch_coef, void *par, int nsf, int *pitch_val, float *gain_val, SpeexBits *bits,
                          char *stack, int count_lost, int subframe_offset, float last_pitch_gain, int cdbk_offset)
{
    int i;
    if (pitch_coef > .99)
        pitch_coef = .99;
    for (i = 0; i < nsf; i++)
        exc[i] = exc[i - start] * pitch_coef;
    *pitch_val = start;
    gain_val[0] = gain_val[2] = 0;
    gain_val[1] = pitch_coef;
}
