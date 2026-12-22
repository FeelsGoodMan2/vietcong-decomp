// logs.dll: Speex codec (1.0 beta), quant_lsp.c.
#include <math.h>

#define LSP_LINEAR(i) (.25 * (i) + .25)
#define LSP_LINEAR_HIGH(i) (.3125 * (i) + .75)
#define NB_CDBK_SIZE 64

struct SpeexBits;

void speex_bits_pack(SpeexBits *bits, int data, int nbBits); // 0x1013e740
unsigned int speex_bits_unpack_unsigned(SpeexBits *bits, int nbBits); // 0x1013e840

extern signed char g_101882e8[640];   // cdbk_nb
extern signed char g_10188568[320];   // cdbk_nb_low1
extern signed char g_101886a8[320];   // cdbk_nb_low2
extern signed char g_101887e8[320];   // cdbk_nb_high1
extern signed char g_10188928[320];   // cdbk_nb_high2
extern signed char g_10188a68[512];   // high_lsp_cdbk
extern signed char g_10188c68[512];   // high_lsp_cdbk2

// FUNCTION: LOGS 0x10142300
void compute_quant_weights(float *qlsp, float *quant_weight, int order)
{
    int i;
    float tmp1, tmp2;
    quant_weight[0] = 10.0 / (qlsp[1] - qlsp[0]);
    quant_weight[order - 1] = 10.0 / (qlsp[order - 1] - qlsp[order - 2]);
    for (i = 1; i < order - 1; i++) {
        tmp1 = 10 / ((qlsp[i] - qlsp[i - 1] + .15) * (qlsp[i] - qlsp[i - 1] + .15));
        tmp2 = 10 / ((qlsp[i + 1] - qlsp[i] + .15) * (qlsp[i + 1] - qlsp[i] + .15));
        quant_weight[i] = tmp1 > tmp2 ? tmp1 : tmp2;
    }
}

// FUNCTION: LOGS 0x10142390
int lsp_quant(float *x, signed char *cdbk, int nbVec, int nbDim)
{
    int i, j;
    float dist, tmp;
    float best_dist = 0;
    int best_id = 0;
    signed char *ptr = cdbk;
    for (i = 0; i < nbVec; i++) {
        dist = 0;
        for (j = 0; j < nbDim; j++) {
            tmp = (x[j] - *ptr++);
            dist += tmp * tmp;
        }
        if (dist < best_dist || i == 0) {
            best_dist = dist;
            best_id = i;
        }
    }
    for (j = 0; j < nbDim; j++)
        x[j] -= cdbk[best_id * nbDim + j];
    return best_id;
}

// FUNCTION: LOGS 0x10142440
int lsp_weight_quant(float *x, float *weight, signed char *cdbk, int nbVec, int nbDim)
{
    int i, j;
    float dist, tmp;
    float best_dist = 0;
    int best_id = 0;
    signed char *ptr = cdbk;
    for (i = 0; i < nbVec; i++) {
        dist = 0;
        for (j = 0; j < nbDim; j++) {
            tmp = (x[j] - *ptr++);
            dist += weight[j] * (tmp * tmp);
        }
        if (dist < best_dist || i == 0) {
            best_dist = dist;
            best_id = i;
        }
    }
    for (j = 0; j < nbDim; j++)
        x[j] -= cdbk[best_id * nbDim + j];
    return best_id;
}

// FUNCTION: LOGS 0x10142160
void lsp_quant_nb(float *lsp, float *qlsp, int order, SpeexBits *bits)
{
    int i;
    int id;
    float quant_weight[10];
    for (i = 0; i < order; i++)
        qlsp[i] = lsp[i];
    compute_quant_weights(qlsp, quant_weight, order);
    for (i = 0; i < order; i++)
        qlsp[i] -= LSP_LINEAR(i);
    for (i = 0; i < order; i++)
        qlsp[i] *= 256.0f;
    id = lsp_quant(qlsp, g_101882e8, NB_CDBK_SIZE, order);
    speex_bits_pack(bits, id, 6);
    for (i = 0; i < order; i++)
        qlsp[i] *= 2;
    id = lsp_weight_quant(qlsp, quant_weight, g_10188568, NB_CDBK_SIZE, 5);
    speex_bits_pack(bits, id, 6);
    for (i = 0; i < 5; i++)
        qlsp[i] *= 2;
    id = lsp_weight_quant(qlsp, quant_weight, g_101886a8, NB_CDBK_SIZE, 5);
    speex_bits_pack(bits, id, 6);
    id = lsp_weight_quant(qlsp + 5, quant_weight + 5, g_101887e8, NB_CDBK_SIZE, 5);
    speex_bits_pack(bits, id, 6);
    for (i = 5; i < 10; i++)
        qlsp[i] *= 2;
    id = lsp_weight_quant(qlsp + 5, quant_weight + 5, g_10188928, NB_CDBK_SIZE, 5);
    speex_bits_pack(bits, id, 6);
    for (i = 0; i < order; i++)
        qlsp[i] *= .00097656;
    for (i = 0; i < order; i++)
        qlsp[i] = lsp[i] - qlsp[i];
}

// FUNCTION: LOGS 0x10142510
void lsp_unquant_nb(float *lsp, int order, SpeexBits *bits)
{
    int i, id;
    for (i = 0; i < order; i++)
        lsp[i] = LSP_LINEAR(i);
    id = speex_bits_unpack_unsigned(bits, 6);
    for (i = 0; i < 10; i++)
        lsp[i] += 0.0039062 * g_101882e8[id * 10 + i];
    id = speex_bits_unpack_unsigned(bits, 6);
    for (i = 0; i < 5; i++)
        lsp[i] += 0.0019531 * g_10188568[id * 5 + i];
    id = speex_bits_unpack_unsigned(bits, 6);
    for (i = 0; i < 5; i++)
        lsp[i] += 0.00097656 * g_101886a8[id * 5 + i];
    id = speex_bits_unpack_unsigned(bits, 6);
    for (i = 0; i < 5; i++)
        lsp[i + 5] += 0.0019531 * g_101887e8[id * 5 + i];
    id = speex_bits_unpack_unsigned(bits, 6);
    for (i = 0; i < 5; i++)
        lsp[i + 5] += 0.00097656 * g_10188928[id * 5 + i];
}

// FUNCTION: LOGS 0x10142670
void lsp_quant_lbr(float *lsp, float *qlsp, int order, SpeexBits *bits)
{
    int i;
    int id;
    float quant_weight[10];
    for (i = 0; i < order; i++)
        qlsp[i] = lsp[i];
    compute_quant_weights(qlsp, quant_weight, order);
    for (i = 0; i < order; i++)
        qlsp[i] -= LSP_LINEAR(i);
    for (i = 0; i < order; i++)
        qlsp[i] *= 256.0f;
    id = lsp_quant(qlsp, g_101882e8, NB_CDBK_SIZE, order);
    speex_bits_pack(bits, id, 6);
    for (i = 0; i < order; i++)
        qlsp[i] *= 2;
    id = lsp_weight_quant(qlsp, quant_weight, g_10188568, NB_CDBK_SIZE, 5);
    speex_bits_pack(bits, id, 6);
    id = lsp_weight_quant(qlsp + 5, quant_weight + 5, g_101887e8, NB_CDBK_SIZE, 5);
    speex_bits_pack(bits, id, 6);
    for (i = 0; i < order; i++)
        qlsp[i] *= 0.0019531;
    for (i = 0; i < order; i++)
        qlsp[i] = lsp[i] - qlsp[i];
}

// FUNCTION: LOGS 0x101427a0
void lsp_unquant_lbr(float *lsp, int order, SpeexBits *bits)
{
    int i, id;
    for (i = 0; i < order; i++)
        lsp[i] = LSP_LINEAR(i);
    id = speex_bits_unpack_unsigned(bits, 6);
    for (i = 0; i < 10; i++)
        lsp[i] += 0.0039062 * g_101882e8[id * 10 + i];
    id = speex_bits_unpack_unsigned(bits, 6);
    for (i = 0; i < 5; i++)
        lsp[i] += 0.0019531 * g_10188568[id * 5 + i];
    id = speex_bits_unpack_unsigned(bits, 6);
    for (i = 0; i < 5; i++)
        lsp[i + 5] += 0.0019531 * g_101887e8[id * 5 + i];
}

// FUNCTION: LOGS 0x10142890
void lsp_quant_high(float *lsp, float *qlsp, int order, SpeexBits *bits)
{
    int i;
    int id;
    float quant_weight[10];
    for (i = 0; i < order; i++)
        qlsp[i] = lsp[i];
    compute_quant_weights(qlsp, quant_weight, order);
    for (i = 0; i < order; i++)
        qlsp[i] -= LSP_LINEAR_HIGH(i);
    for (i = 0; i < order; i++)
        qlsp[i] *= 256.0f;
    id = lsp_quant(qlsp, g_10188a68, 64, order);
    speex_bits_pack(bits, id, 6);
    for (i = 0; i < order; i++)
        qlsp[i] *= 2;
    id = lsp_weight_quant(qlsp, quant_weight, g_10188c68, 64, order);
    speex_bits_pack(bits, id, 6);
    for (i = 0; i < order; i++)
        qlsp[i] *= 0.0019531;
    for (i = 0; i < order; i++)
        qlsp[i] = lsp[i] - qlsp[i];
}

// FUNCTION: LOGS 0x101429a0
void lsp_unquant_high(float *lsp, int order, SpeexBits *bits)
{
    int i, id;
    for (i = 0; i < order; i++)
        lsp[i] = LSP_LINEAR_HIGH(i);
    id = speex_bits_unpack_unsigned(bits, 6);
    for (i = 0; i < order; i++)
        lsp[i] += 0.0039062 * g_10188a68[id * order + i];
    id = speex_bits_unpack_unsigned(bits, 6);
    for (i = 0; i < order; i++)
        lsp[i] += 0.0019531 * g_10188c68[id * order + i];
}
