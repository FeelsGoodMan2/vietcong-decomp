// logs.dll: Speex codec (1.0 beta), filters.c, lsp.c, lpc.c, vq.c, speex_callbacks.c.
#include <math.h>

#define ALIGN(stack, size) (stack += ((size) - (long)(stack)) & ((size) - 1))
#define PUSH(stack, size, type) (ALIGN((stack), sizeof(type)), (stack) += ((size) * sizeof(type)), (type *)((stack) - (size) * sizeof(type)))

struct SpeexBits;

struct CombFilterMem {
    int last_pitch;             // +0x00
    float last_pitch_gain[3];   // +0x04
    float smooth_gain;          // +0x10
};

struct SpeexCallback {
    int callback_id;            // +0x00
    int (*func)(SpeexBits *bits, void *state, void *data); // +0x04
    void *data;                 // +0x08
    void *reserved1;            // +0x0c
    int reserved2;              // +0x10
};

unsigned int speex_bits_unpack_unsigned(SpeexBits *bits, int nbBits); // 0x1013e840
void speex_bits_advance(SpeexBits *bits, int n); // 0x1013e900

// FUNCTION: LOGS 0x10147cf0
void bw_lpc(float gamma, float *lpc_in, float *lpc_out, int order)
{
    int i;
    float tmp = 1;
    for (i = 0; i < order + 1; i++) {
        lpc_out[i] = tmp * lpc_in[i];
        tmp *= gamma;
    }
}

// FUNCTION: LOGS 0x10147d20
float compute_rms(float *x, int len)
{
    int i;
    float sum = 0;
    for (i = 0; i < len; i++)
        sum += x[i] * x[i];
    return sqrt(.1 + sum / len);
}

// FUNCTION: LOGS 0x10147d50
void filter_mem2(float *x, float *num, float *den, float *y, int N, int ord, float *mem)
{
    int i, j;
    float xi, yi;
    for (i = 0; i < N; i++) {
        xi = x[i];
        y[i] = num[0] * xi + mem[0];
        yi = y[i];
        for (j = 0; j < ord - 1; j++)
            mem[j] = mem[j + 1] + num[j + 1] * xi - den[j + 1] * yi;
        mem[ord - 1] = num[ord] * xi - den[ord] * yi;
    }
}

static inline void iir_mem2_i(float *x, float *den, float *y, int N, int ord, float *mem)
{
    int i, j;
    for (i = 0; i < N; i++) {
        y[i] = x[i] + mem[0];
        for (j = 0; j < ord - 1; j++)
            mem[j] = mem[j + 1] - den[j + 1] * y[i];
        mem[ord - 1] = -den[ord] * y[i];
    }
}

static inline void fir_mem2_i(float *x, float *num, float *y, int N, int ord, float *mem)
{
    int i, j;
    float xi;
    for (i = 0; i < N; i++) {
        xi = x[i];
        y[i] = num[0] * xi + mem[0];
        for (j = 0; j < ord - 1; j++)
            mem[j] = mem[j + 1] + num[j + 1] * xi;
        mem[ord - 1] = num[ord] * xi;
    }
}

// FUNCTION: LOGS 0x10147df0
void iir_mem2(float *x, float *den, float *y, int N, int ord, float *mem)
{
    int i, j;
    for (i = 0; i < N; i++) {
        y[i] = x[i] + mem[0];
        for (j = 0; j < ord - 1; j++)
            mem[j] = mem[j + 1] - den[j + 1] * y[i];
        mem[ord - 1] = -den[ord] * y[i];
    }
}

// FUNCTION: LOGS 0x10147e70
void fir_mem2(float *x, float *num, float *y, int N, int ord, float *mem)
{
    int i, j;
    float xi;
    for (i = 0; i < N; i++) {
        xi = x[i];
        y[i] = num[0] * xi + mem[0];
        for (j = 0; j < ord - 1; j++)
            mem[j] = mem[j + 1] + num[j + 1] * xi;
        mem[ord - 1] = num[ord] * xi;
    }
}

// FUNCTION: LOGS 0x10147ef0
void syn_percep_zero(float *xx, float *ak, float *awk1, float *awk2, float *y, int N, int ord, char *stack)
{
    int i;
    float *mem = PUSH(stack, ord, float);
    for (i = 0; i < ord; i++)
        mem[i] = 0;
    iir_mem2_i(xx, ak, y, N, ord, mem);
    for (i = 0; i < ord; i++)
        mem[i] = 0;
    filter_mem2(y, awk1, awk2, y, N, ord, mem);
}

// FUNCTION: LOGS 0x10147fb0
void residue_percep_zero(float *xx, float *ak, float *awk1, float *awk2, float *y, int N, int ord, char *stack)
{
    int i;
    float *mem = PUSH(stack, ord, float);
    for (i = 0; i < ord; i++)
        mem[i] = 0;
    filter_mem2(xx, ak, awk1, y, N, ord, mem);
    for (i = 0; i < ord; i++)
        mem[i] = 0;
    fir_mem2_i(y, awk2, y, N, ord, mem);
}

// FUNCTION: LOGS 0x10148060
void qmf_decomp(short *xx, float *aa, float *y1, float *y2, int N, int M, float *mem, char *stack)
{
    int i, j, k, M2;
    float *a;
    float *x2;
    float *x;
    a = PUSH(stack, M, float);
    x = PUSH(stack, N + M - 1, float);
    x2 = x + M - 1;
    M2 = M >> 1;
    for (i = 0; i < M; i++)
        a[M - i - 1] = aa[i];
    for (i = 0; i < M - 1; i++)
        x[i] = mem[M - i - 2];
    for (i = 0; i < N; i++)
        x[i + M - 1] = xx[i];
    for (i = 0, k = 0; i < N; i += 2, k++) {
        y1[k] = 0;
        y2[k] = 0;
        for (j = 0; j < M2; j++) {
            float b = x2[i - j];
            y1[k] += a[j] * (b + x[i + j]);
            y2[k] -= a[j] * (x[i + j] - x2[i - j]);
            j++;
            b = x2[i - j];
            y1[k] += a[j] * (b + x[i + j]);
            y2[k] += a[j] * (x[i + j] - x2[i - j]);
        }
    }
    for (i = 0; i < M - 1; i++)
        mem[i] = xx[N - i - 1];
}

// STUB: LOGS 0x10148210 eax/edi swapped around the outer loop
void fir_mem_up(float *x, float *a, float *y, int N, int M, float *mem, char *stack)
{
    int i, j;
    float *xx;
    xx = PUSH(stack, M + N - 1, float);
    for (i = 0; i < N / 2; i++)
    {
        float t = x[N / 2 - 1 - i];
        xx[2 * i] = t;
    }
    for (i = 0; i < M - 1; i += 2)
        xx[N + i] = mem[i + 1];
    for (i = 0; i < N; i += 4) {
        float y0, y1, y2, y3;
        float x0;
        y0 = y1 = y2 = y3 = 0.f;
        x0 = xx[N - 4 - i];
        for (j = 0; j < M; j += 4) {
            float x1;
            float a0, a1;
            a0 = a[j];
            a1 = a[j + 1];
            x1 = xx[N - 2 + j - i];
            y0 += a0 * x1;
            y1 += a1 * x1;
            y2 += a0 * x0;
            y3 += a1 * x0;
            a0 = a[j + 2];
            a1 = a[j + 3];
            x0 = xx[N + j - i];
            y0 += a0 * x0;
            y1 += a1 * x0;
            y2 += a0 * x1;
            y3 += a1 * x1;
        }
        y[i] = y0;
        y[i + 1] = y1;
        y[i + 2] = y2;
        y[i + 3] = y3;
    }
    for (i = 0; i < M - 1; i += 2)
        mem[i + 1] = xx[i];
}

// FUNCTION: LOGS 0x10148430
void comp_filter_mem_init(CombFilterMem *mem)
{
    mem->last_pitch = 0;
    mem->last_pitch_gain[0] = mem->last_pitch_gain[1] = mem->last_pitch_gain[2] = 0;
    mem->smooth_gain = 1;
}

// FUNCTION: LOGS 0x10148450
void comb_filter(float *exc, float *new_exc, float *ak, int p, int nsf, int pitch, float *pitch_gain, float comb_gain, CombFilterMem *mem)
{
    int i;
    float exc_energy = 0, new_exc_energy = 0;
    float gain;
    float step;
    float fact;
    for (i = 0; i < nsf; i++)
    {
        float e = exc[i];
        exc_energy += e * exc[i];
    }
    gain = .5 * fabs(pitch_gain[0] + pitch_gain[1] + pitch_gain[2] + mem->last_pitch_gain[0] + mem->last_pitch_gain[1] + mem->last_pitch_gain[2]);
    if (gain > 1.3)
        comb_gain *= 1.3 / gain;
    if (gain < .5)
        comb_gain *= 2 * gain;
    step = 1.0 / nsf;
    fact = 0;
    for (i = 0; i < nsf; i++) {
        fact += step;
        new_exc[i] = exc[i] + comb_gain * fact * (pitch_gain[0] * exc[i - pitch + 1] + pitch_gain[1] * exc[i - pitch] + pitch_gain[2] * exc[i - pitch - 1])
            + comb_gain * (1 - fact) * (mem->last_pitch_gain[0] * exc[i - mem->last_pitch + 1] + mem->last_pitch_gain[1] * exc[i - mem->last_pitch] + mem->last_pitch_gain[2] * exc[i - mem->last_pitch - 1]);
    }
    mem->last_pitch_gain[0] = pitch_gain[0];
    mem->last_pitch_gain[1] = pitch_gain[1];
    mem->last_pitch_gain[2] = pitch_gain[2];
    mem->last_pitch = pitch;
    for (i = 0; i < nsf; i++)
    {
        float e = new_exc[i];
        new_exc_energy += e * new_exc[i];
    }
    gain = sqrt(exc_energy) / sqrt(.1 + new_exc_energy);
    if (gain < .5)
        gain = .5;
    if (gain > 1)
        gain = 1;
    for (i = 0; i < nsf; i++) {
        mem->smooth_gain = .96 * mem->smooth_gain + .04 * gain;
        new_exc[i] *= mem->smooth_gain;
    }
}

float cheb_poly_eva(float *coef, float x, int m, char *stack); // 0x101488d0

// FUNCTION: LOGS 0x10148640
int lpc_to_lsp(float *a, int lpcrdr, float *freq, int nb, float delta, char *stack)
{
    float psuml, psumr, psumm, temp_xr, xl, xr, xm = 0;
    float temp_psumr;
    int i, j, m, flag, k;
    float *Q;
    float *P;
    float *px;
    float *qx;
    float *p;
    float *q;
    float *pt;
    int roots = 0;
    flag = 1;
    m = lpcrdr / 2;
    Q = PUSH(stack, (m + 1), float);
    P = PUSH(stack, (m + 1), float);
    px = P;
    qx = Q;
    p = px;
    q = qx;
    *px++ = 1.0;
    *qx++ = 1.0;
    for (i = 1; i <= m; i++) {
        *px++ = a[i] + a[lpcrdr + 1 - i] - *p++;
        *qx++ = a[i] - a[lpcrdr + 1 - i] + *q++;
    }
    px = P;
    qx = Q;
    for (i = 0; i < m; i++) {
        *px = 2 * *px;
        *qx = 2 * *qx;
        px++;
        qx++;
    }
    px = P;
    qx = Q;
    xr = 0;
    xl = 1.0;
    for (j = 0; j < lpcrdr; j++) {
        if (j % 2)
            pt = qx;
        else
            pt = px;
        psuml = cheb_poly_eva(pt, xl, lpcrdr, stack);
        flag = 1;
        while (flag && (xr >= -1.0)) {
            float dd;
            dd = (delta * (1 - .9 * xl * xl));
            if (fabs(psuml) < .2)
                dd *= .5;
            xr = xl - dd;
            psumr = cheb_poly_eva(pt, xr, lpcrdr, stack);
            temp_psumr = psumr;
            temp_xr = xr;
            if ((psumr * psuml) < 0.0) {
                roots++;
                psumm = psuml;
                for (k = 0; k <= nb; k++) {
                    xm = (xl + xr) / 2;
                    psumm = cheb_poly_eva(pt, xm, lpcrdr, stack);
                    if (psumm * psuml > 0.) {
                        psuml = psumm;
                        xl = xm;
                    } else {
                        psumr = psumm;
                        xr = xm;
                    }
                }
                freq[j] = acos(xm);
                xl = xm;
                flag = 0;
            } else {
                psuml = temp_psumr;
                xl = temp_xr;
            }
        }
    }
    return roots;
}

// FUNCTION: LOGS 0x101488d0
float cheb_poly_eva(float *coef, float x, int m, char *stack)
{
    int i;
    float sum;
    float *T;
    int m2 = m >> 1;
    T = PUSH(stack, m2 + 1, float);
    T[0] = 1;
    T[1] = x;
    sum = coef[m2] + coef[m2 - 1] * x;
    x *= 2;
    for (i = 2; i <= m2; i++) {
        T[i] = x * T[i - 1] - T[i - 2];
        sum += coef[m2 - i] * T[i];
    }
    return sum;
}

// FUNCTION: LOGS 0x10148930
void lsp_to_lpc(float *freq, float *ak, int lpcrdr, char *stack)
{
    int i, j;
    float xout1, xout2, xin1, xin2;
    float *Wp;
    float *pw, *n1, *n2, *n3, *n4 = 0;
    int m = lpcrdr / 2;
    Wp = PUSH(stack, 4 * m + 2, float);
    pw = Wp;
    for (i = 0; i <= 4 * m + 1; i++)
        *pw++ = 0.0;
    pw = Wp;
    xin1 = 1.0;
    xin2 = 1.0;
    for (j = 0; j <= lpcrdr; j++) {
        int i2 = 0;
        for (i = 0; i < m; i++, i2 += 2) {
            n1 = pw + (i * 4);
            n2 = n1 + 1;
            n3 = n2 + 1;
            n4 = n3 + 1;
            xout1 = xin1 - 2 * cos(freq[i2]) * *n1 + *n2;
            xout2 = xin2 - 2 * cos(freq[i2 + 1]) * *n3 + *n4;
            *n2 = *n1;
            *n4 = *n3;
            *n1 = xin1;
            *n3 = xin2;
            xin1 = xout1;
            xin2 = xout2;
        }
        xout1 = xin1 + *(n4 + 1);
        xout2 = xin2 - *(n4 + 2);
        ak[j] = (xout1 + xout2) * 0.5;
        *(n4 + 1) = xin1;
        *(n4 + 2) = xin2;
        xin1 = 0.0;
        xin2 = 0.0;
    }
}

// FUNCTION: LOGS 0x10148a50
void lsp_enforce_margin(float *lsp, int len, float margin)
{
    int i;
    if (lsp[0] < (double)margin)
        lsp[0] = margin;
    if (lsp[len - 1] > 3.1415926535897931 - margin)
        lsp[len - 1] = 3.1415926535897931 - margin;
    for (i = 1; i < len - 1; i++) {
        float a = lsp[i - 1];
        float b = lsp[i];
        if (b < a + margin)
            lsp[i] = a + margin;
        a = lsp[i];
        if (a > lsp[i + 1] - margin)
            lsp[i] = .5 * (lsp[i] + lsp[i + 1] - margin);
    }
}

// FUNCTION: LOGS 0x10148ae0
float wld(float *lpc, float *ac, int p)
{
    int i, j;
    float r, error = ac[0];
    if (ac[0] == 0) {
        for (i = 0; i < p; i++)
            lpc[i] = 0;
        return 0;
    }
    for (i = 0; i < p; i++) {
        r = -ac[i + 1];
        for (j = 0; j < i; j++)
        {
            float a = ac[i - j];
            r -= a * lpc[j];
        }
        r /= error + .003 * ac[0];
        lpc[i] = r;
        for (j = 0; j < i >> 1; j++) {
            float tmp = lpc[j];
            float b = lpc[i - 1 - j];
            lpc[j] += b * r;
            lpc[i - 1 - j] += r * tmp;
        }
        if (i & 1)
        {
            float b = lpc[j];
            lpc[j] += b * r;
        }
        error -= (r * error) * r;
    }
    return error;
}

// FUNCTION: LOGS 0x10148bd0
void _spx_autocorr(float *x, float *ac, int lag, int n)
{
    float d;
    int i;
    while (lag--) {
        for (i = lag, d = 0; i < n; i++)
            d += x[i] * x[i - lag];
        ac[lag] = d;
    }
    ac[0] += 10;
}

// FUNCTION: LOGS 0x10148c40
int vq_index(float *in, float *codebook, int len, int entries)
{
    int i, j;
    float min_dist = 0;
    int best_index = 0;
    for (i = 0; i < entries; i++) {
        float dist = 0;
        for (j = 0; j < len; j++) {
            float tmp = in[j] - *codebook++;
            dist += tmp * tmp;
        }
        if (i == 0 || dist < min_dist) {
            min_dist = dist;
            best_index = i;
        }
    }
    return best_index;
}

// FUNCTION: LOGS 0x10148cc0
void vq_nbest(float *in, float *codebook, int len, int entries, float *E, int N, int *nbest, float *best_dist)
{
    int i, j, k, used;
    used = 0;
    for (i = 0; i < entries; i++) {
        float dist = .5 * E[i];
        for (j = 0; j < len; j++)
        {
            float c = in[j];
            dist -= c * *codebook++;
        }
        if (i < N || dist < best_dist[N - 1]) {
            for (k = N - 1; (k >= 1) && (k > used || dist < best_dist[k - 1]); k--) {
                best_dist[k] = best_dist[k - 1];
                nbest[k] = nbest[k - 1];
            }
            best_dist[k] = dist;
            nbest[k] = i;
            used++;
        }
    }
}

// FUNCTION: LOGS 0x10148db0
void vq_nbest_sign(float *in, float *codebook, int len, int entries, float *E, int N, int *nbest, float *best_dist)
{
    int i, j, k, sign, used;
    used = 0;
    for (i = 0; i < entries; i++) {
        float dist = 0;
        for (j = 0; j < len; j++)
        {
            float c = in[j];
            dist -= c * *codebook++;
        }
        if (dist > 0) {
            sign = 1;
            dist = -dist;
        } else {
            sign = 0;
        }
        dist += .5 * E[i];
        if (i < N || dist < best_dist[N - 1]) {
            for (k = N - 1; (k >= 1) && (k > used || dist < best_dist[k - 1]); k--) {
                best_dist[k] = best_dist[k - 1];
                nbest[k] = nbest[k - 1];
            }
            best_dist[k] = dist;
            nbest[k] = i;
            used++;
            if (sign)
                nbest[k] += entries;
        }
    }
}

// FUNCTION: LOGS 0x10148ed0
int speex_inband_handler(SpeexBits *bits, SpeexCallback *callback_list, void *state)
{
    int id;
    SpeexCallback *callback;
    id = speex_bits_unpack_unsigned(bits, 4);
    callback = callback_list + id;
    if (callback->func) {
        return callback->func(bits, state, callback->data);
    } else {
        int adv;
        if (id < 2)
            adv = 1;
        else if (id < 8)
            adv = 4;
        else if (id < 10)
            adv = 8;
        else if (id < 12)
            adv = 16;
        else if (id < 14)
            adv = 32;
        else
            adv = 64;
        speex_bits_advance(bits, adv);
    }
    return 0;
}

// FUNCTION: LOGS 0x10148f90
int speex_default_user_handler(SpeexBits *bits, void *state, void *data)
{
    int req_size = speex_bits_unpack_unsigned(bits, 4);
    speex_bits_advance(bits, 5 + 8 * req_size);
    return 0;
}
