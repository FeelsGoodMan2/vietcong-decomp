// logs.dll: IJG libjpeg 6a decompressor, part 2: jdphuff.c, jdpostct.c, jdsample.c, jerror.c, jidctint.c, jidctred.c.
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

// ---- jpeglib.h / jpegint.h (IJG release 6a configuration: UINT16 is an unsigned int, histcell and quantval are 32 bit)
typedef unsigned char JSAMPLE;
typedef JSAMPLE *JSAMPROW;
typedef JSAMPROW *JSAMPARRAY;
typedef JSAMPARRAY *JSAMPIMAGE;
typedef short JCOEF;
typedef JCOEF JBLOCK[64];
typedef JBLOCK *JBLOCKROW;
typedef JBLOCKROW *JBLOCKARRAY;
typedef JCOEF *JCOEFPTR;
typedef unsigned char JOCTET;
typedef unsigned char UINT8;
typedef unsigned int UINT16;
typedef short INT16;
typedef long INT32;
typedef unsigned int JDIMENSION;
typedef int boolean;
#define TRUE 1
#define FALSE 0
#define DCTSIZE 8
#define DCTSIZE2 64
#define MAXJSAMPLE 255
#define CENTERJSAMPLE 128
#define RANGE_MASK (MAXJSAMPLE * 4 + 3)
#define JPOOL_PERMANENT 0
#define JPOOL_IMAGE 1

typedef struct jpeg_decompress_struct *j_decompress_ptr;
typedef j_decompress_ptr j_common_ptr;

typedef struct {
    UINT16 quantval[DCTSIZE2];
    boolean sent_table;
} JQUANT_TBL;

typedef struct {
    UINT8 bits[17];             // +0x00
    UINT8 huffval[256];         // +0x11
    boolean sent_table;
} JHUFF_TBL;

typedef struct {
    int component_id;           // +0x00
    int component_index;        // +0x04
    int h_samp_factor;          // +0x08
    int v_samp_factor;          // +0x0c
    int quant_tbl_no;           // +0x10
    int dc_tbl_no;              // +0x14
    int ac_tbl_no;              // +0x18
    JDIMENSION width_in_blocks; // +0x1c
    JDIMENSION height_in_blocks; // +0x20
    int DCT_scaled_size;        // +0x24
    JDIMENSION downsampled_width; // +0x28
    JDIMENSION downsampled_height; // +0x2c
    boolean component_needed;   // +0x30
    int MCU_width;              // +0x34
    int MCU_height;             // +0x38
    int MCU_blocks;             // +0x3c
    int MCU_sample_width;       // +0x40
    int last_col_width;         // +0x44
    int last_row_height;        // +0x48
    JQUANT_TBL *quant_table;    // +0x4c
    void *dct_table;            // +0x50
} jpeg_component_info;

struct jpeg_error_mgr {
    void (*error_exit)(j_common_ptr cinfo);                     // +0x00
    void (*emit_message)(j_common_ptr cinfo, int msg_level);    // +0x04
    void (*output_message)(j_common_ptr cinfo);                 // +0x08
    void (*format_message)(j_common_ptr cinfo, char *buffer);   // +0x0c
    void (*reset_error_mgr)(j_common_ptr cinfo);                // +0x10
    int msg_code;                                               // +0x14
    union {
        int i[8];
        char s[80];
    } msg_parm;                                                 // +0x18
    int trace_level;                                            // +0x68
    long num_warnings;                                          // +0x6c
};

typedef struct jvirt_sarray_control *jvirt_sarray_ptr;
typedef struct jvirt_barray_control *jvirt_barray_ptr;

struct jpeg_memory_mgr {
    void *(*alloc_small)(j_common_ptr cinfo, int pool_id, size_t sizeofobject);     // +0x00
    void *(*alloc_large)(j_common_ptr cinfo, int pool_id, size_t sizeofobject);     // +0x04
    JSAMPARRAY (*alloc_sarray)(j_common_ptr cinfo, int pool_id, JDIMENSION samplesperrow, JDIMENSION numrows); // +0x08
    JBLOCKARRAY (*alloc_barray)(j_common_ptr cinfo, int pool_id, JDIMENSION blocksperrow, JDIMENSION numrows); // +0x0c
    jvirt_sarray_ptr (*request_virt_sarray)(j_common_ptr cinfo, int pool_id, boolean pre_zero,
        JDIMENSION samplesperrow, JDIMENSION numrows, JDIMENSION maxaccess);        // +0x10
    jvirt_barray_ptr (*request_virt_barray)(j_common_ptr cinfo, int pool_id, boolean pre_zero,
        JDIMENSION blocksperrow, JDIMENSION numrows, JDIMENSION maxaccess);         // +0x14
    void (*realize_virt_arrays)(j_common_ptr cinfo);                                // +0x18
    JSAMPARRAY (*access_virt_sarray)(j_common_ptr cinfo, jvirt_sarray_ptr ptr, JDIMENSION start_row,
        JDIMENSION num_rows, boolean writable);                                     // +0x1c
    JBLOCKARRAY (*access_virt_barray)(j_common_ptr cinfo, jvirt_barray_ptr ptr, JDIMENSION start_row,
        JDIMENSION num_rows, boolean writable);                                     // +0x20
    void (*free_pool)(j_common_ptr cinfo, int pool_id);                             // +0x24
    void (*self_destruct)(j_common_ptr cinfo);                                      // +0x28
    long max_memory_to_use;                                                         // +0x2c
};

struct jpeg_progress_mgr {
    void (*progress_monitor)(j_common_ptr cinfo);
    long pass_counter;          // +0x04
    long pass_limit;            // +0x08
    int completed_passes;       // +0x0c
    int total_passes;           // +0x10
};

struct jpeg_source_mgr {
    const JOCTET *next_input_byte;                              // +0x00
    size_t bytes_in_buffer;                                     // +0x04
    void (*init_source)(j_decompress_ptr cinfo);                // +0x08
    boolean (*fill_input_buffer)(j_decompress_ptr cinfo);       // +0x0c
};

typedef enum { JBUF_PASS_THRU, JBUF_SAVE_SOURCE, JBUF_CRANK_DEST, JBUF_SAVE_AND_PASS } J_BUF_MODE;
typedef enum { JCS_UNKNOWN, JCS_GRAYSCALE, JCS_RGB, JCS_YCbCr, JCS_CMYK, JCS_YCCK } J_COLOR_SPACE;
typedef enum { JDCT_ISLOW, JDCT_IFAST, JDCT_FLOAT } J_DCT_METHOD;
typedef enum { JDITHER_NONE, JDITHER_ORDERED, JDITHER_FS } J_DITHER_MODE;

struct jpeg_decomp_master {
    void (*prepare_for_output_pass)(j_decompress_ptr cinfo);    // +0x00
    void (*finish_output_pass)(j_decompress_ptr cinfo);         // +0x04
    boolean is_dummy_pass;                                      // +0x08
};

struct jpeg_input_controller {
    int (*consume_input)(j_decompress_ptr cinfo);               // +0x00
    void (*reset_input_controller)(j_decompress_ptr cinfo);     // +0x04
    void (*start_input_pass)(j_decompress_ptr cinfo);           // +0x08
    void (*finish_input_pass)(j_decompress_ptr cinfo);          // +0x0c
    boolean has_multiple_scans;                                 // +0x10
    boolean eoi_reached;                                        // +0x14
};

struct jpeg_d_main_controller {
    void (*start_pass)(j_decompress_ptr cinfo, J_BUF_MODE pass_mode); // +0x00
    void (*process_data)(j_decompress_ptr cinfo, JSAMPARRAY output_buf, JDIMENSION *out_row_ctr,
        JDIMENSION out_rows_avail);                             // +0x04
};

struct jpeg_d_coef_controller {
    void (*start_input_pass)(j_decompress_ptr cinfo);           // +0x00
    int (*consume_data)(j_decompress_ptr cinfo);                // +0x04
    void (*start_output_pass)(j_decompress_ptr cinfo);          // +0x08
    int (*decompress_data)(j_decompress_ptr cinfo, JSAMPIMAGE output_buf); // +0x0c
    jvirt_barray_ptr *coef_arrays;                              // +0x10
};

struct jpeg_d_post_controller {
    void (*start_pass)(j_decompress_ptr cinfo, J_BUF_MODE pass_mode); // +0x00
    void (*post_process_data)(j_decompress_ptr cinfo, JSAMPIMAGE input_buf, JDIMENSION *in_row_group_ctr,
        JDIMENSION in_row_groups_avail, JSAMPARRAY output_buf, JDIMENSION *out_row_ctr,
        JDIMENSION out_rows_avail);                             // +0x04
};

struct jpeg_marker_reader {
    void (*reset_marker_reader)(j_decompress_ptr cinfo);        // +0x00
    int (*read_markers)(j_decompress_ptr cinfo);                // +0x04
    boolean (*read_restart_marker)(j_decompress_ptr cinfo);     // +0x08
    void *process_COM;                                          // +0x0c
    void *process_APPn[16];                                     // +0x10
    boolean saw_SOI;                                            // +0x50
    boolean saw_SOF;                                            // +0x54
    int next_restart_num;                                       // +0x58
    unsigned int discarded_bytes;                               // +0x5c
};

struct jpeg_entropy_decoder {
    void (*start_pass)(j_decompress_ptr cinfo);                 // +0x00
    boolean (*decode_mcu)(j_decompress_ptr cinfo, JBLOCKROW *MCU_data); // +0x04
};

typedef void (*inverse_DCT_method_ptr)(j_decompress_ptr cinfo, jpeg_component_info *compptr, JCOEFPTR coef_block,
    JSAMPARRAY output_buf, JDIMENSION output_col);

struct jpeg_inverse_dct {
    void (*start_pass)(j_decompress_ptr cinfo);                 // +0x00
    inverse_DCT_method_ptr inverse_DCT[10];                     // +0x04
};

struct jpeg_upsampler {
    void (*start_pass)(j_decompress_ptr cinfo);                 // +0x00
    void (*upsample)(j_decompress_ptr cinfo, JSAMPIMAGE input_buf, JDIMENSION *in_row_group_ctr,
        JDIMENSION in_row_groups_avail, JSAMPARRAY output_buf, JDIMENSION *out_row_ctr,
        JDIMENSION out_rows_avail);                             // +0x04
    boolean need_context_rows;                                  // +0x08
};

struct jpeg_color_deconverter {
    void (*start_pass)(j_decompress_ptr cinfo);                 // +0x00
    void (*color_convert)(j_decompress_ptr cinfo, JSAMPIMAGE input_buf, JDIMENSION input_row,
        JSAMPARRAY output_buf, int num_rows);                   // +0x04
};

struct jpeg_color_quantizer {
    void (*start_pass)(j_decompress_ptr cinfo, boolean is_pre_scan); // +0x00
    void (*color_quantize)(j_decompress_ptr cinfo, JSAMPARRAY input_buf, JSAMPARRAY output_buf, int num_rows); // +0x04
    void (*finish_pass)(j_decompress_ptr cinfo);                // +0x08
    void (*new_color_map)(j_decompress_ptr cinfo);              // +0x0c
};

struct jpeg_decompress_struct {
    struct jpeg_error_mgr *err;         // +0x00
    struct jpeg_memory_mgr *mem;        // +0x04
    struct jpeg_progress_mgr *progress; // +0x08
    boolean is_decompressor;            // +0x0c
    int global_state;                   // +0x10
    struct jpeg_source_mgr *src;        // +0x14
    JDIMENSION image_width;             // +0x18
    JDIMENSION image_height;            // +0x1c
    int num_components;                 // +0x20
    J_COLOR_SPACE jpeg_color_space;     // +0x24
    J_COLOR_SPACE out_color_space;      // +0x28
    unsigned int scale_num, scale_denom; // +0x2c
    double output_gamma;                // +0x38
    boolean buffered_image;             // +0x40
    boolean raw_data_out;               // +0x44
    J_DCT_METHOD dct_method;            // +0x48
    boolean do_fancy_upsampling;        // +0x4c
    boolean do_block_smoothing;         // +0x50
    boolean quantize_colors;            // +0x54
    J_DITHER_MODE dither_mode;          // +0x58
    boolean two_pass_quantize;          // +0x5c
    int desired_number_of_colors;       // +0x60
    boolean enable_1pass_quant;         // +0x64
    boolean enable_external_quant;      // +0x68
    boolean enable_2pass_quant;         // +0x6c
    JDIMENSION output_width;            // +0x70
    JDIMENSION output_height;           // +0x74
    int out_color_components;           // +0x78
    int output_components;              // +0x7c
    int rec_outbuf_height;              // +0x80
    int actual_number_of_colors;        // +0x84
    JSAMPARRAY colormap;                // +0x88
    JDIMENSION output_scanline;         // +0x8c
    int input_scan_number;              // +0x90
    JDIMENSION input_iMCU_row;          // +0x94
    int output_scan_number;             // +0x98
    JDIMENSION output_iMCU_row;         // +0x9c
    int (*coef_bits)[DCTSIZE2];         // +0xa0
    JQUANT_TBL *quant_tbl_ptrs[4];      // +0xa4
    JHUFF_TBL *dc_huff_tbl_ptrs[4];     // +0xb4
    JHUFF_TBL *ac_huff_tbl_ptrs[4];     // +0xc4
    int data_precision;                 // +0xd4
    jpeg_component_info *comp_info;     // +0xd8
    boolean progressive_mode;           // +0xdc
    boolean arith_code;                 // +0xe0
    UINT8 arith_dc_L[16];               // +0xe4
    UINT8 arith_dc_U[16];               // +0xf4
    UINT8 arith_ac_K[16];               // +0x104
    unsigned int restart_interval;      // +0x114
    boolean saw_JFIF_marker;            // +0x118
    UINT8 density_unit;                 // +0x11c
    UINT16 X_density;                   // +0x120
    UINT16 Y_density;                   // +0x124
    boolean saw_Adobe_marker;           // +0x128
    UINT8 Adobe_transform;              // +0x12c
    boolean CCIR601_sampling;           // +0x130
    int max_h_samp_factor;              // +0x134
    int max_v_samp_factor;              // +0x138
    int min_DCT_scaled_size;            // +0x13c
    JDIMENSION total_iMCU_rows;         // +0x140
    JSAMPLE *sample_range_limit;        // +0x144
    int comps_in_scan;                  // +0x148
    jpeg_component_info *cur_comp_info[4]; // +0x14c
    JDIMENSION MCUs_per_row;            // +0x15c
    JDIMENSION MCU_rows_in_scan;        // +0x160
    int blocks_in_MCU;                  // +0x164
    int MCU_membership[10];             // +0x168
    int Ss, Se, Ah, Al;                 // +0x190
    int unread_marker;                  // +0x1a0
    struct jpeg_decomp_master *master;          // +0x1a4
    struct jpeg_d_main_controller *main;        // +0x1a8
    struct jpeg_d_coef_controller *coef;        // +0x1ac
    struct jpeg_d_post_controller *post;        // +0x1b0
    struct jpeg_input_controller *inputctl;     // +0x1b4
    struct jpeg_marker_reader *marker;          // +0x1b8
    struct jpeg_entropy_decoder *entropy;       // +0x1bc
    struct jpeg_inverse_dct *idct;              // +0x1c0
    struct jpeg_upsampler *upsample;            // +0x1c4
    struct jpeg_color_deconverter *cconvert;    // +0x1c8
    struct jpeg_color_quantizer *cquantize;     // +0x1cc
};

#define JERR_BAD_BUFFER_MODE 3
#define JERR_BAD_DCTSIZE 5
#define JERR_BAD_J_COLORSPACE 7
#define JERR_BAD_POOL_ID 11
#define JERR_BAD_PROGRESSION 13
#define JERR_BAD_STATE 17
#define JERR_BAD_VIRTUAL_ACCESS 19
#define JERR_CCIR601_NOTIMPL 22
#define JERR_CONVERSION_NOTIMPL 24
#define JERR_FRACT_SAMPLE_NOTIMPL 36
#define JERR_MODE_CHANGE 44
#define JERR_NOTIMPL 45
#define JERR_NOT_COMPILED 46
#define JERR_NO_HUFF_TABLE 48
#define JERR_OUT_OF_MEMORY 52
#define JERR_QUANT_COMPONENTS 53
#define JERR_QUANT_FEW_COLORS 54
#define JERR_QUANT_MANY_COLORS 55
#define JERR_VIRTUAL_BUG 67
#define JERR_WIDTH_OVERFLOW 68
#define JTRC_QUANT_3_NCOLORS 90
#define JTRC_QUANT_NCOLORS 91
#define JTRC_QUANT_SELECTED 92
#define JWRN_BOGUS_PROGRESSION 108
#define JWRN_HIT_MARKER 110
#define JWRN_HUFF_BAD_CODE 111
#define JWRN_NOT_SEQUENTIAL 115

#define ERREXIT(cinfo, code) \
    ((cinfo)->err->msg_code = (code), (*(cinfo)->err->error_exit)(cinfo))
#define ERREXIT1(cinfo, code, p1) \
    ((cinfo)->err->msg_code = (code), (cinfo)->err->msg_parm.i[0] = (p1), (*(cinfo)->err->error_exit)(cinfo))
#define ERREXIT4(cinfo, code, p1, p2, p3, p4) \
    ((cinfo)->err->msg_code = (code), (cinfo)->err->msg_parm.i[0] = (p1), (cinfo)->err->msg_parm.i[1] = (p2), \
     (cinfo)->err->msg_parm.i[2] = (p3), (cinfo)->err->msg_parm.i[3] = (p4), (*(cinfo)->err->error_exit)(cinfo))
#define WARNMS(cinfo, code) \
    ((cinfo)->err->msg_code = (code), (*(cinfo)->err->emit_message)(cinfo, -1))
#define WARNMS2(cinfo, code, p1, p2) \
    ((cinfo)->err->msg_code = (code), (cinfo)->err->msg_parm.i[0] = (p1), (cinfo)->err->msg_parm.i[1] = (p2), \
     (*(cinfo)->err->emit_message)(cinfo, -1))
#define TRACEMS1(cinfo, lvl, code, p1) \
    ((cinfo)->err->msg_code = (code), (cinfo)->err->msg_parm.i[0] = (p1), (*(cinfo)->err->emit_message)(cinfo, (lvl)))
#define TRACEMS4(cinfo, lvl, code, p1, p2, p3, p4) \
    { int *_mp = (cinfo)->err->msg_parm.i; _mp[0] = (p1); _mp[1] = (p2); _mp[2] = (p3); _mp[3] = (p4); \
      (cinfo)->err->msg_code = (code); (*(cinfo)->err->emit_message)(cinfo, (lvl)); }

// jutils.c helpers, inlined everywhere
static inline long jdiv_round_up(long a, long b)
{
    return (a + b - 1L) / b;
}

static inline long jround_up(long a, long b)
{
    a += b - 1L;
    return a - (a % b);
}

static inline void jcopy_sample_rows(JSAMPARRAY input_array, int source_row, JSAMPARRAY output_array, int dest_row,
    int num_rows, JDIMENSION num_cols)
{
    register JSAMPROW inptr, outptr;
    register size_t count = (size_t)(num_cols * sizeof(JSAMPLE));
    register int row;

    input_array += source_row;
    output_array += dest_row;
    for (row = num_rows; row > 0; row--) {
        inptr = *input_array++;
        outptr = *output_array++;
        memcpy(outptr, inptr, count);
    }
}

void start_pass_dcolor(j_decompress_ptr cinfo); // 0x1005cda0

// ---- jdphuff.c

#define HUFF_LOOKAHEAD 8

typedef struct {
    INT32 mincode[17];          // +0x00
    INT32 maxcode[18];          // +0x44
    int valptr[17];             // +0x8c
    JHUFF_TBL *pub;             // +0xd0
    int look_nbits[1 << HUFF_LOOKAHEAD];    // +0xd4
    UINT8 look_sym[1 << HUFF_LOOKAHEAD];    // +0x4d4
} d_derived_tbl;

typedef INT32 bit_buf_type;
#define BIT_BUF_SIZE 32
#define MIN_GET_BITS (BIT_BUF_SIZE - 7)

typedef struct {
    bit_buf_type get_buffer;
    int bits_left;
    boolean printed_eod;
} bitread_perm_state;

typedef struct {
    const JOCTET *next_input_byte;  // +0x00
    size_t bytes_in_buffer;         // +0x04
    int unread_marker;              // +0x08
    bit_buf_type get_buffer;        // +0x0c
    int bits_left;                  // +0x10
    j_decompress_ptr cinfo;         // +0x14
    boolean *printed_eod_ptr;       // +0x18
} bitread_working_state;

void jpeg_make_d_derived_tbl(j_decompress_ptr cinfo, JHUFF_TBL *htbl, d_derived_tbl **pdtbl); // 0x10060c20
boolean jpeg_fill_bit_buffer(bitread_working_state *state, register bit_buf_type get_buffer, register int bits_left, int nbits); // 0x100612b0
int jpeg_huff_decode(bitread_working_state *state, register bit_buf_type get_buffer, register int bits_left,
    d_derived_tbl *htbl, int min_bits); // 0x100613b0

extern const int g_101606a0[16];
extern const int g_101606e0[16];
extern const int g_10160840[64 + 16];
#define extend_test g_101606a0
#define extend_offset g_101606e0
#define jpeg_natural_order g_10160840

#define BITREAD_STATE_VARS \
    register bit_buf_type get_buffer; \
    register int bits_left; \
    bitread_working_state br_state

#define BITREAD_LOAD_STATE(cinfop, permstate) \
    br_state.cinfo = cinfop; \
    br_state.next_input_byte = cinfop->src->next_input_byte; \
    br_state.bytes_in_buffer = cinfop->src->bytes_in_buffer; \
    br_state.unread_marker = cinfop->unread_marker; \
    get_buffer = permstate.get_buffer; \
    bits_left = permstate.bits_left; \
    br_state.printed_eod_ptr = &permstate.printed_eod

#define BITREAD_SAVE_STATE(cinfop, permstate) \
    cinfop->src->next_input_byte = br_state.next_input_byte; \
    cinfop->src->bytes_in_buffer = br_state.bytes_in_buffer; \
    cinfop->unread_marker = br_state.unread_marker; \
    permstate.get_buffer = get_buffer; \
    permstate.bits_left = bits_left

#define CHECK_BIT_BUFFER(state, nbits, action) \
    { if (bits_left < (nbits)) { \
        if (!jpeg_fill_bit_buffer(&(state), get_buffer, bits_left, nbits)) { action; } \
        get_buffer = (state).get_buffer; bits_left = (state).bits_left; } }

#define GET_BITS(nbits) (((int)(get_buffer >> (bits_left -= (nbits)))) & ((1 << (nbits)) - 1))
#define PEEK_BITS(nbits) (((int)(get_buffer >> (bits_left - (nbits)))) & ((1 << (nbits)) - 1))
#define DROP_BITS(nbits) (bits_left -= (nbits))

#define HUFF_DECODE(result, state, htbl, failaction, slowlabel) \
    { register int nb, look; \
      if (bits_left < HUFF_LOOKAHEAD) { \
        if (!jpeg_fill_bit_buffer(&state, get_buffer, bits_left, 0)) { failaction; } \
        get_buffer = state.get_buffer; bits_left = state.bits_left; \
        if (bits_left < HUFF_LOOKAHEAD) { \
          nb = 1; goto slowlabel; \
        } \
      } \
      look = PEEK_BITS(HUFF_LOOKAHEAD); \
      if ((nb = htbl->look_nbits[look]) != 0) { \
        DROP_BITS(nb); \
        result = htbl->look_sym[look]; \
      } else { \
        nb = HUFF_LOOKAHEAD + 1; \
slowlabel: \
        if ((result = jpeg_huff_decode(&state, get_buffer, bits_left, htbl, nb)) < 0) { failaction; } \
        get_buffer = state.get_buffer; bits_left = state.bits_left; \
      } \
    }

#define HUFF_EXTEND(x, s) ((x) < extend_test[s] ? (x) + extend_offset[s] : (x))

typedef struct {
    unsigned int EOBRUN;
    int last_dc_val[4];
} savable_state;

typedef struct {
    struct jpeg_entropy_decoder pub;    // +0x00
    bitread_perm_state bitstate;        // +0x08
    savable_state saved;                // +0x14
    unsigned int restarts_to_go;        // +0x28
    d_derived_tbl *derived_tbls[4];     // +0x2c
    d_derived_tbl *ac_derived_tbl;      // +0x3c
} phuff_entropy_decoder;
typedef phuff_entropy_decoder *phuff_entropy_ptr;

void start_pass_phuff_decoder(j_decompress_ptr cinfo);
boolean decode_mcu_DC_first(j_decompress_ptr cinfo, JBLOCKROW *MCU_data);
boolean decode_mcu_AC_first(j_decompress_ptr cinfo, JBLOCKROW *MCU_data);
boolean decode_mcu_DC_refine(j_decompress_ptr cinfo, JBLOCKROW *MCU_data);
boolean decode_mcu_AC_refine(j_decompress_ptr cinfo, JBLOCKROW *MCU_data);

// FUNCTION: LOGS 0x100624f0
void jinit_phuff_decoder(j_decompress_ptr cinfo)
{
    phuff_entropy_ptr entropy;
    int *coef_bit_ptr;
    int ci, i;

    entropy = (phuff_entropy_ptr)(*cinfo->mem->alloc_small)(cinfo, JPOOL_IMAGE, sizeof(phuff_entropy_decoder));
    cinfo->entropy = (struct jpeg_entropy_decoder *)entropy;
    entropy->pub.start_pass = start_pass_phuff_decoder;

    for (i = 0; i < 4; i++) {
        entropy->derived_tbls[i] = NULL;
    }

    cinfo->coef_bits = (int(*)[DCTSIZE2])(*cinfo->mem->alloc_small)(cinfo, JPOOL_IMAGE,
        cinfo->num_components * DCTSIZE2 * sizeof(int));
    coef_bit_ptr = &cinfo->coef_bits[0][0];
    for (ci = 0; ci < cinfo->num_components; ci++)
        for (i = 0; i < DCTSIZE2; i++)
            *coef_bit_ptr++ = -1;
}

// FUNCTION: LOGS 0x10062560
void start_pass_phuff_decoder(j_decompress_ptr cinfo)
{
    phuff_entropy_ptr entropy = (phuff_entropy_ptr)cinfo->entropy;
    boolean is_DC_band, bad;
    int ci, coefi, tbl;
    int *coef_bit_ptr;
    jpeg_component_info *compptr;

    is_DC_band = (cinfo->Ss == 0);

    bad = FALSE;
    if (is_DC_band) {
        if (cinfo->Se != 0)
            bad = TRUE;
    } else {
        if (cinfo->Ss > cinfo->Se || cinfo->Se >= DCTSIZE2)
            bad = TRUE;
        if (cinfo->comps_in_scan != 1)
            bad = TRUE;
    }
    if (cinfo->Ah != 0) {
        if (cinfo->Al != cinfo->Ah - 1)
            bad = TRUE;
    }
    if (cinfo->Al > 13)
        bad = TRUE;
    if (bad)
        ERREXIT4(cinfo, JERR_BAD_PROGRESSION, cinfo->Ss, cinfo->Se, cinfo->Ah, cinfo->Al);

    for (ci = 0; ci < cinfo->comps_in_scan; ci++) {
        int cindex = cinfo->cur_comp_info[ci]->component_index;
        coef_bit_ptr = &cinfo->coef_bits[cindex][0];
        if (!is_DC_band && coef_bit_ptr[0] < 0)
            WARNMS2(cinfo, JWRN_BOGUS_PROGRESSION, cindex, 0);
        for (coefi = cinfo->Ss; coefi <= cinfo->Se; coefi++) {
            int expected = (coef_bit_ptr[coefi] < 0) ? 0 : coef_bit_ptr[coefi];
            if (cinfo->Ah != expected)
                WARNMS2(cinfo, JWRN_BOGUS_PROGRESSION, cindex, coefi);
            coef_bit_ptr[coefi] = cinfo->Al;
        }
    }

    if (cinfo->Ah == 0) {
        if (is_DC_band)
            entropy->pub.decode_mcu = decode_mcu_DC_first;
        else
            entropy->pub.decode_mcu = decode_mcu_AC_first;
    } else {
        if (is_DC_band)
            entropy->pub.decode_mcu = decode_mcu_DC_refine;
        else
            entropy->pub.decode_mcu = decode_mcu_AC_refine;
    }

    for (ci = 0; ci < cinfo->comps_in_scan; ci++) {
        compptr = cinfo->cur_comp_info[ci];
        if (is_DC_band) {
            if (cinfo->Ah == 0) {
                tbl = compptr->dc_tbl_no;
                if (tbl < 0 || tbl >= 4 || cinfo->dc_huff_tbl_ptrs[tbl] == NULL)
                    ERREXIT1(cinfo, JERR_NO_HUFF_TABLE, tbl);
                jpeg_make_d_derived_tbl(cinfo, cinfo->dc_huff_tbl_ptrs[tbl], &entropy->derived_tbls[tbl]);
            }
        } else {
            tbl = compptr->ac_tbl_no;
            if (tbl < 0 || tbl >= 4 || cinfo->ac_huff_tbl_ptrs[tbl] == NULL)
                ERREXIT1(cinfo, JERR_NO_HUFF_TABLE, tbl);
            jpeg_make_d_derived_tbl(cinfo, cinfo->ac_huff_tbl_ptrs[tbl], &entropy->derived_tbls[tbl]);
            entropy->ac_derived_tbl = entropy->derived_tbls[tbl];
        }
        entropy->saved.last_dc_val[ci] = 0;
    }

    entropy->bitstate.bits_left = 0;
    entropy->bitstate.get_buffer = 0;
    entropy->bitstate.printed_eod = FALSE;
    entropy->saved.EOBRUN = 0;
    entropy->restarts_to_go = cinfo->restart_interval;
}

static inline boolean process_restart(j_decompress_ptr cinfo)
{
    phuff_entropy_ptr entropy = (phuff_entropy_ptr)cinfo->entropy;
    int ci;

    cinfo->marker->discarded_bytes += entropy->bitstate.bits_left / 8;
    entropy->bitstate.bits_left = 0;

    if (!(*cinfo->marker->read_restart_marker)(cinfo))
        return FALSE;

    for (ci = 0; ci < cinfo->comps_in_scan; ci++)
        entropy->saved.last_dc_val[ci] = 0;
    entropy->saved.EOBRUN = 0;

    entropy->restarts_to_go = cinfo->restart_interval;
    entropy->bitstate.printed_eod = FALSE;
    return TRUE;
}

// FUNCTION: LOGS 0x10062860
boolean decode_mcu_DC_first(j_decompress_ptr cinfo, JBLOCKROW *MCU_data)
{
    phuff_entropy_ptr entropy = (phuff_entropy_ptr)cinfo->entropy;
    int Al = cinfo->Al;
    register int s, r;
    int blkn, ci;
    JBLOCKROW block;
    BITREAD_STATE_VARS;
    savable_state state;
    d_derived_tbl *tbl;
    jpeg_component_info *compptr;

    if (cinfo->restart_interval) {
        if (entropy->restarts_to_go == 0)
            if (!process_restart(cinfo))
                return FALSE;
    }

    BITREAD_LOAD_STATE(cinfo, entropy->bitstate);
    state = entropy->saved;

    for (blkn = 0; blkn < cinfo->blocks_in_MCU; blkn++) {
        block = MCU_data[blkn];
        ci = cinfo->MCU_membership[blkn];
        compptr = cinfo->cur_comp_info[ci];
        tbl = entropy->derived_tbls[compptr->dc_tbl_no];

        HUFF_DECODE(s, br_state, tbl, return FALSE, label1);
        if (s) {
            CHECK_BIT_BUFFER(br_state, s, return FALSE);
            r = GET_BITS(s);
            s = HUFF_EXTEND(r, s);
        }

        s += state.last_dc_val[ci];
        state.last_dc_val[ci] = s;
        (*block)[0] = (JCOEF)(s << Al);
    }

    BITREAD_SAVE_STATE(cinfo, entropy->bitstate);
    entropy->saved = state;

    entropy->restarts_to_go--;
    return TRUE;
}

// FUNCTION: LOGS 0x10062b10
boolean decode_mcu_AC_first(j_decompress_ptr cinfo, JBLOCKROW *MCU_data)
{
    phuff_entropy_ptr entropy = (phuff_entropy_ptr)cinfo->entropy;
    int Se = cinfo->Se;
    int Al = cinfo->Al;
    register int s, k, r;
    unsigned int EOBRUN;
    JBLOCKROW block;
    BITREAD_STATE_VARS;
    d_derived_tbl *tbl;

    if (cinfo->restart_interval) {
        if (entropy->restarts_to_go == 0)
            if (!process_restart(cinfo))
                return FALSE;
    }

    EOBRUN = entropy->saved.EOBRUN;

    if (EOBRUN > 0)
        EOBRUN--;
    else {
        BITREAD_LOAD_STATE(cinfo, entropy->bitstate);
        block = MCU_data[0];
        tbl = entropy->ac_derived_tbl;

        for (k = cinfo->Ss; k <= Se; k++) {
            HUFF_DECODE(s, br_state, tbl, return FALSE, label2);
            r = s >> 4;
            s &= 15;
            if (s) {
                k += r;
                CHECK_BIT_BUFFER(br_state, s, return FALSE);
                r = GET_BITS(s);
                s = HUFF_EXTEND(r, s);
                (*block)[jpeg_natural_order[k]] = (JCOEF)(s << Al);
            } else {
                if (r == 15) {
                    k += 15;
                } else {
                    EOBRUN = 1 << r;
                    if (r) {
                        CHECK_BIT_BUFFER(br_state, r, return FALSE);
                        r = GET_BITS(r);
                        EOBRUN += r;
                    }
                    EOBRUN--;
                    break;
                }
            }
        }

        BITREAD_SAVE_STATE(cinfo, entropy->bitstate);
    }

    entropy->saved.EOBRUN = EOBRUN;
    entropy->restarts_to_go--;
    return TRUE;
}

// FUNCTION: LOGS 0x10062dd0
boolean decode_mcu_DC_refine(j_decompress_ptr cinfo, JBLOCKROW *MCU_data)
{
    phuff_entropy_ptr entropy = (phuff_entropy_ptr)cinfo->entropy;
    int p1 = 1 << cinfo->Al;
    int blkn;
    JBLOCKROW block;
    BITREAD_STATE_VARS;

    if (cinfo->restart_interval) {
        if (entropy->restarts_to_go == 0)
            if (!process_restart(cinfo))
                return FALSE;
    }

    BITREAD_LOAD_STATE(cinfo, entropy->bitstate);

    for (blkn = 0; blkn < cinfo->blocks_in_MCU; blkn++) {
        block = MCU_data[blkn];
        CHECK_BIT_BUFFER(br_state, 1, return FALSE);
        if (GET_BITS(1))
            (*block)[0] |= p1;
    }

    BITREAD_SAVE_STATE(cinfo, entropy->bitstate);
    entropy->restarts_to_go--;
    return TRUE;
}

// FUNCTION: LOGS 0x10062f30
boolean decode_mcu_AC_refine(j_decompress_ptr cinfo, JBLOCKROW *MCU_data)
{
    phuff_entropy_ptr entropy = (phuff_entropy_ptr)cinfo->entropy;
    int Se = cinfo->Se;
    int p1 = 1 << cinfo->Al;
    int m1 = (-1) << cinfo->Al;
    register int s, k, r;
    unsigned int EOBRUN;
    JBLOCKROW block;
    JCOEFPTR thiscoef;
    BITREAD_STATE_VARS;
    d_derived_tbl *tbl;
    int num_newnz;
    int newnz_pos[DCTSIZE2];

    if (cinfo->restart_interval) {
        if (entropy->restarts_to_go == 0)
            if (!process_restart(cinfo))
                return FALSE;
    }

    BITREAD_LOAD_STATE(cinfo, entropy->bitstate);
    EOBRUN = entropy->saved.EOBRUN;

    block = MCU_data[0];
    tbl = entropy->ac_derived_tbl;

    num_newnz = 0;

    k = cinfo->Ss;

    if (EOBRUN == 0) {
        for (; k <= Se; k++) {
            HUFF_DECODE(s, br_state, tbl, goto undoit, label3);
            r = s >> 4;
            s &= 15;
            if (s) {
                if (s != 1)
                    WARNMS(cinfo, JWRN_HUFF_BAD_CODE);
                CHECK_BIT_BUFFER(br_state, 1, goto undoit);
                if (GET_BITS(1))
                    s = p1;
                else
                    s = m1;
            } else {
                if (r != 15) {
                    EOBRUN = 1 << r;
                    if (r) {
                        CHECK_BIT_BUFFER(br_state, r, goto undoit);
                        r = GET_BITS(r);
                        EOBRUN += r;
                    }
                    break;
                }
            }
            do {
                thiscoef = *block + jpeg_natural_order[k];
                if (*thiscoef != 0) {
                    CHECK_BIT_BUFFER(br_state, 1, goto undoit);
                    if (GET_BITS(1)) {
                        if ((*thiscoef & p1) == 0) {
                            if (*thiscoef >= 0)
                                *thiscoef += p1;
                            else
                                *thiscoef += m1;
                        }
                    }
                } else {
                    if (--r < 0)
                        break;
                }
                k++;
            } while (k <= Se);
            if (s) {
                int pos = jpeg_natural_order[k];
                (*block)[pos] = (JCOEF)s;
                newnz_pos[num_newnz++] = pos;
            }
        }
    }

    if (EOBRUN > 0) {
        for (; k <= Se; k++) {
            thiscoef = *block + jpeg_natural_order[k];
            if (*thiscoef != 0) {
                CHECK_BIT_BUFFER(br_state, 1, goto undoit);
                if (GET_BITS(1)) {
                    if ((*thiscoef & p1) == 0) {
                        if (*thiscoef >= 0)
                            *thiscoef += p1;
                        else
                            *thiscoef += m1;
                    }
                }
            }
        }
        EOBRUN--;
    }

    BITREAD_SAVE_STATE(cinfo, entropy->bitstate);
    entropy->saved.EOBRUN = EOBRUN;

    entropy->restarts_to_go--;
    return TRUE;

undoit:
    while (num_newnz > 0)
        (*block)[newnz_pos[--num_newnz]] = 0;

    return FALSE;
}

// ---- jdpostct.c

typedef struct {
    struct jpeg_d_post_controller pub;  // +0x00
    jvirt_sarray_ptr whole_image;       // +0x08
    JSAMPARRAY buffer;                  // +0x0c
    JDIMENSION strip_height;            // +0x10
    JDIMENSION starting_row;            // +0x14
    JDIMENSION next_row;                // +0x18
} my_post_controller;
typedef my_post_controller *my_post_ptr;

void start_pass_dpost(j_decompress_ptr cinfo, J_BUF_MODE pass_mode);
void post_process_1pass(j_decompress_ptr cinfo, JSAMPIMAGE input_buf, JDIMENSION *in_row_group_ctr,
    JDIMENSION in_row_groups_avail, JSAMPARRAY output_buf, JDIMENSION *out_row_ctr, JDIMENSION out_rows_avail);
void post_process_prepass(j_decompress_ptr cinfo, JSAMPIMAGE input_buf, JDIMENSION *in_row_group_ctr,
    JDIMENSION in_row_groups_avail, JSAMPARRAY output_buf, JDIMENSION *out_row_ctr, JDIMENSION out_rows_avail);
void post_process_2pass(j_decompress_ptr cinfo, JSAMPIMAGE input_buf, JDIMENSION *in_row_group_ctr,
    JDIMENSION in_row_groups_avail, JSAMPARRAY output_buf, JDIMENSION *out_row_ctr, JDIMENSION out_rows_avail);

// FUNCTION: LOGS 0x100633e0
void jinit_d_post_controller(j_decompress_ptr cinfo, boolean need_full_buffer)
{
    my_post_ptr post;

    post = (my_post_ptr)(*cinfo->mem->alloc_small)(cinfo, JPOOL_IMAGE, sizeof(my_post_controller));
    cinfo->post = (struct jpeg_d_post_controller *)post;
    post->pub.start_pass = start_pass_dpost;
    post->whole_image = NULL;
    post->buffer = NULL;

    if (cinfo->quantize_colors) {
        post->strip_height = (JDIMENSION)cinfo->max_v_samp_factor;
        if (need_full_buffer) {
            post->whole_image = (*cinfo->mem->request_virt_sarray)(cinfo, JPOOL_IMAGE, FALSE,
                cinfo->output_width * cinfo->out_color_components,
                (JDIMENSION)jround_up((long)cinfo->output_height, (long)post->strip_height), post->strip_height);
        } else {
            post->buffer = (*cinfo->mem->alloc_sarray)(cinfo, JPOOL_IMAGE,
                cinfo->output_width * cinfo->out_color_components, post->strip_height);
        }
    }
}

// FUNCTION: LOGS 0x10063470
void start_pass_dpost(j_decompress_ptr cinfo, J_BUF_MODE pass_mode)
{
    my_post_ptr post = (my_post_ptr)cinfo->post;

    switch (pass_mode) {
    case JBUF_PASS_THRU:
        if (cinfo->quantize_colors) {
            post->pub.post_process_data = post_process_1pass;
            if (post->buffer == NULL) {
                post->buffer = (*cinfo->mem->access_virt_sarray)(cinfo, post->whole_image, (JDIMENSION)0,
                    post->strip_height, TRUE);
            }
        } else {
            post->pub.post_process_data = cinfo->upsample->upsample;
        }
        break;
    case JBUF_SAVE_AND_PASS:
        if (post->whole_image == NULL)
            ERREXIT(cinfo, JERR_BAD_BUFFER_MODE);
        post->pub.post_process_data = post_process_prepass;
        break;
    case JBUF_CRANK_DEST:
        if (post->whole_image == NULL)
            ERREXIT(cinfo, JERR_BAD_BUFFER_MODE);
        post->pub.post_process_data = post_process_2pass;
        break;
    default:
        ERREXIT(cinfo, JERR_BAD_BUFFER_MODE);
        break;
    }
    post->starting_row = post->next_row = 0;
}

// FUNCTION: LOGS 0x10063570
void post_process_1pass(j_decompress_ptr cinfo, JSAMPIMAGE input_buf, JDIMENSION *in_row_group_ctr,
    JDIMENSION in_row_groups_avail, JSAMPARRAY output_buf, JDIMENSION *out_row_ctr, JDIMENSION out_rows_avail)
{
    my_post_ptr post = (my_post_ptr)cinfo->post;
    JDIMENSION num_rows, max_rows;

    max_rows = out_rows_avail - *out_row_ctr;
    if (max_rows > post->strip_height)
        max_rows = post->strip_height;
    num_rows = 0;
    (*cinfo->upsample->upsample)(cinfo, input_buf, in_row_group_ctr, in_row_groups_avail, post->buffer, &num_rows, max_rows);
    (*cinfo->cquantize->color_quantize)(cinfo, post->buffer, output_buf + *out_row_ctr, (int)num_rows);
    *out_row_ctr += num_rows;
}

// FUNCTION: LOGS 0x100635f0
void post_process_prepass(j_decompress_ptr cinfo, JSAMPIMAGE input_buf, JDIMENSION *in_row_group_ctr,
    JDIMENSION in_row_groups_avail, JSAMPARRAY output_buf, JDIMENSION *out_row_ctr, JDIMENSION out_rows_avail)
{
    my_post_ptr post = (my_post_ptr)cinfo->post;
    JDIMENSION old_next_row, num_rows;

    if (post->next_row == 0) {
        post->buffer = (*cinfo->mem->access_virt_sarray)(cinfo, post->whole_image, post->starting_row,
            post->strip_height, TRUE);
    }

    old_next_row = post->next_row;
    (*cinfo->upsample->upsample)(cinfo, input_buf, in_row_group_ctr, in_row_groups_avail, post->buffer,
        &post->next_row, post->strip_height);

    if (post->next_row > old_next_row) {
        num_rows = post->next_row - old_next_row;
        (*cinfo->cquantize->color_quantize)(cinfo, post->buffer + old_next_row, (JSAMPARRAY)NULL, (int)num_rows);
        *out_row_ctr += num_rows;
    }

    if (post->next_row >= post->strip_height) {
        post->starting_row += post->strip_height;
        post->next_row = 0;
    }
}

// FUNCTION: LOGS 0x10063690
void post_process_2pass(j_decompress_ptr cinfo, JSAMPIMAGE input_buf, JDIMENSION *in_row_group_ctr,
    JDIMENSION in_row_groups_avail, JSAMPARRAY output_buf, JDIMENSION *out_row_ctr, JDIMENSION out_rows_avail)
{
    my_post_ptr post = (my_post_ptr)cinfo->post;
    JDIMENSION num_rows, max_rows;

    if (post->next_row == 0) {
        post->buffer = (*cinfo->mem->access_virt_sarray)(cinfo, post->whole_image, post->starting_row,
            post->strip_height, FALSE);
    }

    num_rows = post->strip_height - post->next_row;
    max_rows = out_rows_avail - *out_row_ctr;
    if (num_rows > max_rows)
        num_rows = max_rows;
    max_rows = cinfo->output_height - post->starting_row;
    if (num_rows > max_rows)
        num_rows = max_rows;

    (*cinfo->cquantize->color_quantize)(cinfo, post->buffer + post->next_row, output_buf + *out_row_ctr, (int)num_rows);
    *out_row_ctr += num_rows;

    post->next_row += num_rows;
    if (post->next_row >= post->strip_height) {
        post->starting_row += post->strip_height;
        post->next_row = 0;
    }
}

// ---- jdsample.c

typedef void (*upsample1_ptr)(j_decompress_ptr cinfo, jpeg_component_info *compptr, JSAMPARRAY input_data,
    JSAMPARRAY *output_data_ptr);

typedef struct {
    struct jpeg_upsampler pub;          // +0x00
    JSAMPARRAY color_buf[10];           // +0x0c
    upsample1_ptr methods[10];          // +0x34
    int next_row_out;                   // +0x5c
    JDIMENSION rows_to_go;              // +0x60
    int rowgroup_height[10];            // +0x64
    UINT8 h_expand[10];                 // +0x8c
    UINT8 v_expand[10];                 // +0x96
} my_upsampler;
typedef my_upsampler *my_upsample_ptr;

void start_pass_upsample(j_decompress_ptr cinfo);
void sep_upsample(j_decompress_ptr cinfo, JSAMPIMAGE input_buf, JDIMENSION *in_row_group_ctr,
    JDIMENSION in_row_groups_avail, JSAMPARRAY output_buf, JDIMENSION *out_row_ctr, JDIMENSION out_rows_avail);
void fullsize_upsample(j_decompress_ptr cinfo, jpeg_component_info *compptr, JSAMPARRAY input_data, JSAMPARRAY *output_data_ptr);
void noop_upsample(j_decompress_ptr cinfo, jpeg_component_info *compptr, JSAMPARRAY input_data, JSAMPARRAY *output_data_ptr);
void int_upsample(j_decompress_ptr cinfo, jpeg_component_info *compptr, JSAMPARRAY input_data, JSAMPARRAY *output_data_ptr);
void h2v1_upsample(j_decompress_ptr cinfo, jpeg_component_info *compptr, JSAMPARRAY input_data, JSAMPARRAY *output_data_ptr);
void h2v2_upsample(j_decompress_ptr cinfo, jpeg_component_info *compptr, JSAMPARRAY input_data, JSAMPARRAY *output_data_ptr);
void h2v1_fancy_upsample(j_decompress_ptr cinfo, jpeg_component_info *compptr, JSAMPARRAY input_data, JSAMPARRAY *output_data_ptr);
void h2v2_fancy_upsample(j_decompress_ptr cinfo, jpeg_component_info *compptr, JSAMPARRAY input_data, JSAMPARRAY *output_data_ptr);

// FUNCTION: LOGS 0x10063730
void jinit_upsampler(j_decompress_ptr cinfo)
{
    my_upsample_ptr upsample;
    int ci;
    jpeg_component_info *compptr;
    boolean need_buffer, do_fancy;
    int h_in_group, v_in_group, h_out_group, v_out_group;

    upsample = (my_upsample_ptr)(*cinfo->mem->alloc_small)(cinfo, JPOOL_IMAGE, sizeof(my_upsampler));
    cinfo->upsample = (struct jpeg_upsampler *)upsample;
    upsample->pub.start_pass = start_pass_upsample;
    upsample->pub.upsample = sep_upsample;
    upsample->pub.need_context_rows = FALSE;

    if (cinfo->CCIR601_sampling)
        ERREXIT(cinfo, JERR_CCIR601_NOTIMPL);

    do_fancy = cinfo->do_fancy_upsampling && cinfo->min_DCT_scaled_size > 1;

    for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components; ci++, compptr++) {
        h_in_group = (compptr->h_samp_factor * compptr->DCT_scaled_size) / cinfo->min_DCT_scaled_size;
        v_in_group = (compptr->v_samp_factor * compptr->DCT_scaled_size) / cinfo->min_DCT_scaled_size;
        h_out_group = cinfo->max_h_samp_factor;
        v_out_group = cinfo->max_v_samp_factor;
        upsample->rowgroup_height[ci] = v_in_group;
        need_buffer = TRUE;
        if (!compptr->component_needed) {
            upsample->methods[ci] = noop_upsample;
            need_buffer = FALSE;
        } else if (h_in_group == h_out_group && v_in_group == v_out_group) {
            upsample->methods[ci] = fullsize_upsample;
            need_buffer = FALSE;
        } else if (h_in_group * 2 == h_out_group && v_in_group == v_out_group) {
            if (do_fancy && compptr->downsampled_width > 2)
                upsample->methods[ci] = h2v1_fancy_upsample;
            else
                upsample->methods[ci] = h2v1_upsample;
        } else if (h_in_group * 2 == h_out_group && v_in_group * 2 == v_out_group) {
            if (do_fancy && compptr->downsampled_width > 2) {
                upsample->methods[ci] = h2v2_fancy_upsample;
                upsample->pub.need_context_rows = TRUE;
            } else
                upsample->methods[ci] = h2v2_upsample;
        } else if ((h_out_group % h_in_group) == 0 && (v_out_group % v_in_group) == 0) {
            upsample->methods[ci] = int_upsample;
            upsample->h_expand[ci] = (UINT8)(h_out_group / h_in_group);
            upsample->v_expand[ci] = (UINT8)(v_out_group / v_in_group);
        } else
            ERREXIT(cinfo, JERR_FRACT_SAMPLE_NOTIMPL);
        if (need_buffer) {
            upsample->color_buf[ci] = (*cinfo->mem->alloc_sarray)(cinfo, JPOOL_IMAGE,
                (JDIMENSION)jround_up((long)cinfo->output_width, (long)cinfo->max_h_samp_factor),
                (JDIMENSION)cinfo->max_v_samp_factor);
        }
    }
}

// FUNCTION: LOGS 0x10063930
void start_pass_upsample(j_decompress_ptr cinfo)
{
    my_upsample_ptr upsample = (my_upsample_ptr)cinfo->upsample;

    upsample->next_row_out = cinfo->max_v_samp_factor;
    upsample->rows_to_go = cinfo->output_height;
}

// FUNCTION: LOGS 0x10063950
void sep_upsample(j_decompress_ptr cinfo, JSAMPIMAGE input_buf, JDIMENSION *in_row_group_ctr,
    JDIMENSION in_row_groups_avail, JSAMPARRAY output_buf, JDIMENSION *out_row_ctr, JDIMENSION out_rows_avail)
{
    my_upsample_ptr upsample = (my_upsample_ptr)cinfo->upsample;
    int ci;
    jpeg_component_info *compptr;
    JDIMENSION num_rows;

    if (upsample->next_row_out >= cinfo->max_v_samp_factor) {
        for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components; ci++, compptr++) {
            (*upsample->methods[ci])(cinfo, compptr,
                input_buf[ci] + (*in_row_group_ctr * upsample->rowgroup_height[ci]), upsample->color_buf + ci);
        }
        upsample->next_row_out = 0;
    }

    num_rows = (JDIMENSION)(cinfo->max_v_samp_factor - upsample->next_row_out);
    if (num_rows > upsample->rows_to_go)
        num_rows = upsample->rows_to_go;
    out_rows_avail -= *out_row_ctr;
    if (num_rows > out_rows_avail)
        num_rows = out_rows_avail;

    (*cinfo->cconvert->color_convert)(cinfo, upsample->color_buf, (JDIMENSION)upsample->next_row_out,
        output_buf + *out_row_ctr, (int)num_rows);

    *out_row_ctr += num_rows;
    upsample->rows_to_go -= num_rows;
    upsample->next_row_out += num_rows;
    if (upsample->next_row_out >= cinfo->max_v_samp_factor)
        (*in_row_group_ctr)++;
}

// FUNCTION: LOGS 0x10063a40
void fullsize_upsample(j_decompress_ptr cinfo, jpeg_component_info *compptr, JSAMPARRAY input_data, JSAMPARRAY *output_data_ptr)
{
    *output_data_ptr = input_data;
}

// FUNCTION: LOGS 0x10063a50
void noop_upsample(j_decompress_ptr cinfo, jpeg_component_info *compptr, JSAMPARRAY input_data, JSAMPARRAY *output_data_ptr)
{
    *output_data_ptr = NULL;
}

// FUNCTION: LOGS 0x10063a60
void int_upsample(j_decompress_ptr cinfo, jpeg_component_info *compptr, JSAMPARRAY input_data, JSAMPARRAY *output_data_ptr)
{
    my_upsample_ptr upsample = (my_upsample_ptr)cinfo->upsample;
    JSAMPARRAY output_data = *output_data_ptr;
    register JSAMPROW inptr, outptr;
    register JSAMPLE invalue;
    register int h;
    JSAMPROW outend;
    int h_expand, v_expand;
    int inrow, outrow;

    h_expand = upsample->h_expand[compptr->component_index];
    v_expand = upsample->v_expand[compptr->component_index];

    inrow = outrow = 0;
    while (outrow < cinfo->max_v_samp_factor) {
        inptr = input_data[inrow];
        outptr = output_data[outrow];
        outend = outptr + cinfo->output_width;
        while (outptr < outend) {
            invalue = *inptr++;
            for (h = h_expand; h > 0; h--) {
                *outptr++ = invalue;
            }
        }
        if (v_expand > 1) {
            jcopy_sample_rows(output_data, outrow, output_data, outrow + 1, v_expand - 1, cinfo->output_width);
        }
        inrow++;
        outrow += v_expand;
    }
}

// FUNCTION: LOGS 0x10063ba0
void h2v1_upsample(j_decompress_ptr cinfo, jpeg_component_info *compptr, JSAMPARRAY input_data, JSAMPARRAY *output_data_ptr)
{
    JSAMPARRAY output_data = *output_data_ptr;
    register JSAMPROW inptr, outptr;
    register JSAMPLE invalue;
    JSAMPROW outend;
    int inrow;

    for (inrow = 0; inrow < cinfo->max_v_samp_factor; inrow++) {
        inptr = input_data[inrow];
        outptr = output_data[inrow];
        outend = outptr + cinfo->output_width;
        while (outptr < outend) {
            invalue = *inptr++;
            *outptr++ = invalue;
            *outptr++ = invalue;
        }
    }
}

// FUNCTION: LOGS 0x10063c00
void h2v2_upsample(j_decompress_ptr cinfo, jpeg_component_info *compptr, JSAMPARRAY input_data, JSAMPARRAY *output_data_ptr)
{
    JSAMPARRAY output_data = *output_data_ptr;
    register JSAMPROW inptr, outptr;
    register JSAMPLE invalue;
    JSAMPROW outend;
    int inrow, outrow;

    inrow = outrow = 0;
    while (outrow < cinfo->max_v_samp_factor) {
        inptr = input_data[inrow];
        outptr = output_data[outrow];
        outend = outptr + cinfo->output_width;
        while (outptr < outend) {
            invalue = *inptr++;
            *outptr++ = invalue;
            *outptr++ = invalue;
        }
        jcopy_sample_rows(output_data, outrow, output_data, outrow + 1, 1, cinfo->output_width);
        inrow++;
        outrow += 2;
    }
}

// FUNCTION: LOGS 0x10063c80
void h2v1_fancy_upsample(j_decompress_ptr cinfo, jpeg_component_info *compptr, JSAMPARRAY input_data, JSAMPARRAY *output_data_ptr)
{
    JSAMPARRAY output_data = *output_data_ptr;
    register JSAMPROW inptr, outptr;
    register int invalue;
    register JDIMENSION colctr;
    int inrow;

    for (inrow = 0; inrow < cinfo->max_v_samp_factor; inrow++) {
        inptr = input_data[inrow];
        outptr = output_data[inrow];
        invalue = (int)*inptr++;
        *outptr++ = (JSAMPLE)invalue;
        *outptr++ = (JSAMPLE)((invalue * 3 + (int)*inptr + 2) >> 2);

        for (colctr = compptr->downsampled_width - 2; colctr > 0; colctr--) {
            invalue = (int)*inptr++ * 3;
            *outptr++ = (JSAMPLE)((invalue + (int)inptr[-2] + 1) >> 2);
            *outptr++ = (JSAMPLE)((invalue + (int)*inptr + 2) >> 2);
        }

        invalue = (int)*inptr;
        *outptr++ = (JSAMPLE)((invalue * 3 + (int)inptr[-1] + 1) >> 2);
        *outptr++ = (JSAMPLE)invalue;
    }
}

// FUNCTION: LOGS 0x10063d50
void h2v2_fancy_upsample(j_decompress_ptr cinfo, jpeg_component_info *compptr, JSAMPARRAY input_data, JSAMPARRAY *output_data_ptr)
{
    JSAMPARRAY output_data = *output_data_ptr;
    register JSAMPROW inptr0, inptr1, outptr;
    register int thiscolsum, lastcolsum, nextcolsum;
    register JDIMENSION colctr;
    int inrow, outrow, v;

    inrow = outrow = 0;
    while (outrow < cinfo->max_v_samp_factor) {
        for (v = 0; v < 2; v++) {
            inptr0 = input_data[inrow];
            if (v == 0)
                inptr1 = input_data[inrow - 1];
            else
                inptr1 = input_data[inrow + 1];
            outptr = output_data[outrow++];

            thiscolsum = (int)*inptr0++ * 3 + (int)*inptr1++;
            nextcolsum = (int)*inptr0++ * 3 + (int)*inptr1++;
            *outptr++ = (JSAMPLE)((thiscolsum * 4 + 8) >> 4);
            *outptr++ = (JSAMPLE)((thiscolsum * 3 + nextcolsum + 7) >> 4);
            lastcolsum = thiscolsum;
            thiscolsum = nextcolsum;

            for (colctr = compptr->downsampled_width - 2; colctr > 0; colctr--) {
                nextcolsum = (int)*inptr0++ * 3 + (int)*inptr1++;
                *outptr++ = (JSAMPLE)((thiscolsum * 3 + lastcolsum + 8) >> 4);
                *outptr++ = (JSAMPLE)((thiscolsum * 3 + nextcolsum + 7) >> 4);
                lastcolsum = thiscolsum;
                thiscolsum = nextcolsum;
            }

            *outptr++ = (JSAMPLE)((thiscolsum * 3 + lastcolsum + 8) >> 4);
            *outptr++ = (JSAMPLE)((thiscolsum * 4 + 7) >> 4);
        }
        inrow++;
    }
}

// ---- jerror.c

// FUNCTION: LOGS 0x10063eb0
void output_message(j_common_ptr cinfo)
{
    char buffer[200];

    (*cinfo->err->format_message)(cinfo, buffer);
    fprintf(stderr, "%s\n", buffer);
}

// FUNCTION: LOGS 0x10063ef0
void emit_message(j_common_ptr cinfo, int msg_level)
{
    struct jpeg_error_mgr *err = cinfo->err;

    if (msg_level < 0) {
        err->num_warnings++;
    } else {
        if (err->trace_level >= msg_level)
            (*err->output_message)(cinfo);
    }
}

// FUNCTION: LOGS 0x10063f10
void reset_error_mgr(j_common_ptr cinfo)
{
    cinfo->err->num_warnings = 0;
    cinfo->err->msg_code = 0;
}

// ---- jidctint.c

typedef int ISLOW_MULT_TYPE;

#define CONST_BITS 13
#define PASS1_BITS 2
#define ONE ((INT32)1)

#define FIX_0_298631336 ((INT32)2446)
#define FIX_0_390180644 ((INT32)3196)
#define FIX_0_541196100 ((INT32)4433)
#define FIX_0_765366865 ((INT32)6270)
#define FIX_0_899976223 ((INT32)7373)
#define FIX_1_175875602 ((INT32)9633)
#define FIX_1_501321110 ((INT32)12299)
#define FIX_1_847759065 ((INT32)15137)
#define FIX_1_961570560 ((INT32)16069)
#define FIX_2_053119869 ((INT32)16819)
#define FIX_2_562915447 ((INT32)20995)
#define FIX_3_072711026 ((INT32)25172)

#define MULTIPLY(var, const) ((var) * (const))
#define DEQUANTIZE(coef, quantval) (((ISLOW_MULT_TYPE)(coef)) * (quantval))
#define DESCALE(x, n) (((x) + (ONE << ((n) - 1))) >> (n))
#define IDCT_range_limit(cinfo) ((cinfo)->sample_range_limit + CENTERJSAMPLE)

// FUNCTION: LOGS 0x10063f30
void jpeg_idct_islow(j_decompress_ptr cinfo, jpeg_component_info *compptr, JCOEFPTR coef_block, JSAMPARRAY output_buf, JDIMENSION output_col)
{
    INT32 tmp0, tmp1, tmp2, tmp3;
    INT32 tmp10, tmp11, tmp12, tmp13;
    INT32 z1, z2, z3, z4, z5;
    JCOEFPTR inptr;
    ISLOW_MULT_TYPE *quantptr;
    int *wsptr;
    JSAMPROW outptr;
    JSAMPLE *range_limit = IDCT_range_limit(cinfo);
    int ctr;
    int workspace[DCTSIZE2];

    // Pass 1: process columns from input, store into work array.
    inptr = coef_block;
    quantptr = (ISLOW_MULT_TYPE *)compptr->dct_table;
    wsptr = workspace;
    for (ctr = DCTSIZE; ctr > 0; ctr--) {
        if ((inptr[DCTSIZE*1] | inptr[DCTSIZE*2] | inptr[DCTSIZE*3] |
             inptr[DCTSIZE*4] | inptr[DCTSIZE*5] | inptr[DCTSIZE*6] |
             inptr[DCTSIZE*7]) == 0) {
            int dcval = DEQUANTIZE(inptr[DCTSIZE*0], quantptr[DCTSIZE*0]) << PASS1_BITS;

            wsptr[DCTSIZE*0] = dcval;
            wsptr[DCTSIZE*1] = dcval;
            wsptr[DCTSIZE*2] = dcval;
            wsptr[DCTSIZE*3] = dcval;
            wsptr[DCTSIZE*4] = dcval;
            wsptr[DCTSIZE*5] = dcval;
            wsptr[DCTSIZE*6] = dcval;
            wsptr[DCTSIZE*7] = dcval;

            inptr++;
            quantptr++;
            wsptr++;
            continue;
        }

        // Even part
        z2 = DEQUANTIZE(inptr[DCTSIZE*2], quantptr[DCTSIZE*2]);
        z3 = DEQUANTIZE(inptr[DCTSIZE*6], quantptr[DCTSIZE*6]);

        z1 = MULTIPLY(z2 + z3, FIX_0_541196100);
        tmp2 = z1 + MULTIPLY(z3, -FIX_1_847759065);
        tmp3 = z1 + MULTIPLY(z2, FIX_0_765366865);

        z2 = DEQUANTIZE(inptr[DCTSIZE*0], quantptr[DCTSIZE*0]);
        z3 = DEQUANTIZE(inptr[DCTSIZE*4], quantptr[DCTSIZE*4]);

        tmp0 = (z2 + z3) << CONST_BITS;
        tmp1 = (z2 - z3) << CONST_BITS;

        tmp10 = tmp0 + tmp3;
        tmp13 = tmp0 - tmp3;
        tmp11 = tmp1 + tmp2;
        tmp12 = tmp1 - tmp2;

        // Odd part
        tmp0 = DEQUANTIZE(inptr[DCTSIZE*7], quantptr[DCTSIZE*7]);
        tmp1 = DEQUANTIZE(inptr[DCTSIZE*5], quantptr[DCTSIZE*5]);
        tmp2 = DEQUANTIZE(inptr[DCTSIZE*3], quantptr[DCTSIZE*3]);
        tmp3 = DEQUANTIZE(inptr[DCTSIZE*1], quantptr[DCTSIZE*1]);

        z1 = tmp0 + tmp3;
        z2 = tmp1 + tmp2;
        z3 = tmp0 + tmp2;
        z4 = tmp1 + tmp3;
        z5 = MULTIPLY(z3 + z4, FIX_1_175875602);

        tmp0 = MULTIPLY(tmp0, FIX_0_298631336);
        tmp1 = MULTIPLY(tmp1, FIX_2_053119869);
        tmp2 = MULTIPLY(tmp2, FIX_3_072711026);
        tmp3 = MULTIPLY(tmp3, FIX_1_501321110);
        z1 = MULTIPLY(z1, -FIX_0_899976223);
        z2 = MULTIPLY(z2, -FIX_2_562915447);
        z3 = MULTIPLY(z3, -FIX_1_961570560);
        z4 = MULTIPLY(z4, -FIX_0_390180644);

        z3 += z5;
        z4 += z5;

        tmp0 += z1 + z3;
        tmp1 += z2 + z4;
        tmp2 += z2 + z3;
        tmp3 += z1 + z4;

        wsptr[DCTSIZE*0] = (int)DESCALE(tmp10 + tmp3, CONST_BITS-PASS1_BITS);
        wsptr[DCTSIZE*7] = (int)DESCALE(tmp10 - tmp3, CONST_BITS-PASS1_BITS);
        wsptr[DCTSIZE*1] = (int)DESCALE(tmp11 + tmp2, CONST_BITS-PASS1_BITS);
        wsptr[DCTSIZE*6] = (int)DESCALE(tmp11 - tmp2, CONST_BITS-PASS1_BITS);
        wsptr[DCTSIZE*2] = (int)DESCALE(tmp12 + tmp1, CONST_BITS-PASS1_BITS);
        wsptr[DCTSIZE*5] = (int)DESCALE(tmp12 - tmp1, CONST_BITS-PASS1_BITS);
        wsptr[DCTSIZE*3] = (int)DESCALE(tmp13 + tmp0, CONST_BITS-PASS1_BITS);
        wsptr[DCTSIZE*4] = (int)DESCALE(tmp13 - tmp0, CONST_BITS-PASS1_BITS);

        inptr++;
        quantptr++;
        wsptr++;
    }

    // Pass 2: process rows from work array, store into output array.
    wsptr = workspace;
    for (ctr = 0; ctr < DCTSIZE; ctr++) {
        outptr = output_buf[ctr] + output_col;
        if ((wsptr[1] | wsptr[2] | wsptr[3] | wsptr[4] | wsptr[5] | wsptr[6] | wsptr[7]) == 0) {
            JSAMPLE dcval = range_limit[(int)DESCALE((INT32)wsptr[0], PASS1_BITS+3) & RANGE_MASK];

            outptr[0] = dcval;
            outptr[1] = dcval;
            outptr[2] = dcval;
            outptr[3] = dcval;
            outptr[4] = dcval;
            outptr[5] = dcval;
            outptr[6] = dcval;
            outptr[7] = dcval;

            wsptr += DCTSIZE;
            continue;
        }

        // Even part
        z2 = (INT32)wsptr[2];
        z3 = (INT32)wsptr[6];

        z1 = MULTIPLY(z2 + z3, FIX_0_541196100);
        tmp2 = z1 + MULTIPLY(z3, -FIX_1_847759065);
        tmp3 = z1 + MULTIPLY(z2, FIX_0_765366865);

        tmp0 = ((INT32)wsptr[0] + (INT32)wsptr[4]) << CONST_BITS;
        tmp1 = ((INT32)wsptr[0] - (INT32)wsptr[4]) << CONST_BITS;

        tmp10 = tmp0 + tmp3;
        tmp13 = tmp0 - tmp3;
        tmp11 = tmp1 + tmp2;
        tmp12 = tmp1 - tmp2;

        // Odd part
        tmp0 = (INT32)wsptr[7];
        tmp1 = (INT32)wsptr[5];
        tmp2 = (INT32)wsptr[3];
        tmp3 = (INT32)wsptr[1];

        z1 = tmp0 + tmp3;
        z2 = tmp1 + tmp2;
        z3 = tmp0 + tmp2;
        z4 = tmp1 + tmp3;
        z5 = MULTIPLY(z3 + z4, FIX_1_175875602);

        tmp0 = MULTIPLY(tmp0, FIX_0_298631336);
        tmp1 = MULTIPLY(tmp1, FIX_2_053119869);
        tmp2 = MULTIPLY(tmp2, FIX_3_072711026);
        tmp3 = MULTIPLY(tmp3, FIX_1_501321110);
        z1 = MULTIPLY(z1, -FIX_0_899976223);
        z2 = MULTIPLY(z2, -FIX_2_562915447);
        z3 = MULTIPLY(z3, -FIX_1_961570560);
        z4 = MULTIPLY(z4, -FIX_0_390180644);

        z3 += z5;
        z4 += z5;

        tmp0 += z1 + z3;
        tmp1 += z2 + z4;
        tmp2 += z2 + z3;
        tmp3 += z1 + z4;

        outptr[0] = range_limit[(int)DESCALE(tmp10 + tmp3, CONST_BITS+PASS1_BITS+3) & RANGE_MASK];
        outptr[7] = range_limit[(int)DESCALE(tmp10 - tmp3, CONST_BITS+PASS1_BITS+3) & RANGE_MASK];
        outptr[1] = range_limit[(int)DESCALE(tmp11 + tmp2, CONST_BITS+PASS1_BITS+3) & RANGE_MASK];
        outptr[6] = range_limit[(int)DESCALE(tmp11 - tmp2, CONST_BITS+PASS1_BITS+3) & RANGE_MASK];
        outptr[2] = range_limit[(int)DESCALE(tmp12 + tmp1, CONST_BITS+PASS1_BITS+3) & RANGE_MASK];
        outptr[5] = range_limit[(int)DESCALE(tmp12 - tmp1, CONST_BITS+PASS1_BITS+3) & RANGE_MASK];
        outptr[3] = range_limit[(int)DESCALE(tmp13 + tmp0, CONST_BITS+PASS1_BITS+3) & RANGE_MASK];
        outptr[4] = range_limit[(int)DESCALE(tmp13 - tmp0, CONST_BITS+PASS1_BITS+3) & RANGE_MASK];

        wsptr += DCTSIZE;
    }
}

// ---- jidctred.c

#define FIX_0_211164243 ((INT32)1730)
#define FIX_0_509795579 ((INT32)4176)
#define FIX_0_601344887 ((INT32)4926)
#define FIX_0_720959822 ((INT32)5906)
#define FIX_0_850430095 ((INT32)6967)
#define FIX_1_061594337 ((INT32)8697)
#define FIX_1_272758580 ((INT32)10426)
#define FIX_1_451774981 ((INT32)11893)
#define FIX_2_172734803 ((INT32)17799)
#define FIX_3_624509785 ((INT32)29692)

// FUNCTION: LOGS 0x10064550
void jpeg_idct_4x4(j_decompress_ptr cinfo, jpeg_component_info *compptr, JCOEFPTR coef_block, JSAMPARRAY output_buf, JDIMENSION output_col)
{
    INT32 tmp0, tmp2, tmp10, tmp12;
    INT32 z1, z2, z3, z4;
    JCOEFPTR inptr;
    ISLOW_MULT_TYPE *quantptr;
    int *wsptr;
    JSAMPROW outptr;
    JSAMPLE *range_limit = IDCT_range_limit(cinfo);
    int ctr;
    int workspace[DCTSIZE*4];

    inptr = coef_block;
    quantptr = (ISLOW_MULT_TYPE *)compptr->dct_table;
    wsptr = workspace;
    for (ctr = DCTSIZE; ctr > 0; inptr++, quantptr++, wsptr++, ctr--) {
        if (ctr == DCTSIZE-4)
            continue;
        if ((inptr[DCTSIZE*1] | inptr[DCTSIZE*2] | inptr[DCTSIZE*3] |
             inptr[DCTSIZE*5] | inptr[DCTSIZE*6] | inptr[DCTSIZE*7]) == 0) {
            int dcval = DEQUANTIZE(inptr[DCTSIZE*0], quantptr[DCTSIZE*0]) << PASS1_BITS;

            wsptr[DCTSIZE*0] = dcval;
            wsptr[DCTSIZE*1] = dcval;
            wsptr[DCTSIZE*2] = dcval;
            wsptr[DCTSIZE*3] = dcval;

            continue;
        }

        // Even part
        tmp0 = DEQUANTIZE(inptr[DCTSIZE*0], quantptr[DCTSIZE*0]);
        tmp0 <<= (CONST_BITS+1);

        z2 = DEQUANTIZE(inptr[DCTSIZE*2], quantptr[DCTSIZE*2]);
        z3 = DEQUANTIZE(inptr[DCTSIZE*6], quantptr[DCTSIZE*6]);

        tmp2 = MULTIPLY(z2, FIX_1_847759065) + MULTIPLY(z3, -FIX_0_765366865);

        tmp10 = tmp0 + tmp2;
        tmp12 = tmp0 - tmp2;

        // Odd part
        z1 = DEQUANTIZE(inptr[DCTSIZE*7], quantptr[DCTSIZE*7]);
        z2 = DEQUANTIZE(inptr[DCTSIZE*5], quantptr[DCTSIZE*5]);
        z3 = DEQUANTIZE(inptr[DCTSIZE*3], quantptr[DCTSIZE*3]);
        z4 = DEQUANTIZE(inptr[DCTSIZE*1], quantptr[DCTSIZE*1]);

        tmp0 = MULTIPLY(z1, -FIX_0_211164243)
             + MULTIPLY(z2, FIX_1_451774981)
             + MULTIPLY(z3, -FIX_2_172734803)
             + MULTIPLY(z4, FIX_1_061594337);

        tmp2 = MULTIPLY(z1, -FIX_0_509795579)
             + MULTIPLY(z2, -FIX_0_601344887)
             + MULTIPLY(z3, FIX_0_899976223)
             + MULTIPLY(z4, FIX_2_562915447);

        wsptr[DCTSIZE*0] = (int)DESCALE(tmp10 + tmp2, CONST_BITS-PASS1_BITS+1);
        wsptr[DCTSIZE*3] = (int)DESCALE(tmp10 - tmp2, CONST_BITS-PASS1_BITS+1);
        wsptr[DCTSIZE*1] = (int)DESCALE(tmp12 + tmp0, CONST_BITS-PASS1_BITS+1);
        wsptr[DCTSIZE*2] = (int)DESCALE(tmp12 - tmp0, CONST_BITS-PASS1_BITS+1);
    }

    wsptr = workspace;
    for (ctr = 0; ctr < 4; ctr++) {
        outptr = output_buf[ctr] + output_col;
        if ((wsptr[1] | wsptr[2] | wsptr[3] | wsptr[5] | wsptr[6] | wsptr[7]) == 0) {
            JSAMPLE dcval = range_limit[(int)DESCALE((INT32)wsptr[0], PASS1_BITS+3) & RANGE_MASK];

            outptr[0] = dcval;
            outptr[1] = dcval;
            outptr[2] = dcval;
            outptr[3] = dcval;

            wsptr += DCTSIZE;
            continue;
        }

        // Even part
        tmp0 = ((INT32)wsptr[0]) << (CONST_BITS+1);

        tmp2 = MULTIPLY((INT32)wsptr[2], FIX_1_847759065) + MULTIPLY((INT32)wsptr[6], -FIX_0_765366865);

        tmp10 = tmp0 + tmp2;
        tmp12 = tmp0 - tmp2;

        // Odd part
        z1 = (INT32)wsptr[7];
        z2 = (INT32)wsptr[5];
        z3 = (INT32)wsptr[3];
        z4 = (INT32)wsptr[1];

        tmp0 = MULTIPLY(z1, -FIX_0_211164243)
             + MULTIPLY(z2, FIX_1_451774981)
             + MULTIPLY(z3, -FIX_2_172734803)
             + MULTIPLY(z4, FIX_1_061594337);

        tmp2 = MULTIPLY(z1, -FIX_0_509795579)
             + MULTIPLY(z2, -FIX_0_601344887)
             + MULTIPLY(z3, FIX_0_899976223)
             + MULTIPLY(z4, FIX_2_562915447);

        outptr[0] = range_limit[(int)DESCALE(tmp10 + tmp2, CONST_BITS+PASS1_BITS+3+1) & RANGE_MASK];
        outptr[3] = range_limit[(int)DESCALE(tmp10 - tmp2, CONST_BITS+PASS1_BITS+3+1) & RANGE_MASK];
        outptr[1] = range_limit[(int)DESCALE(tmp12 + tmp0, CONST_BITS+PASS1_BITS+3+1) & RANGE_MASK];
        outptr[2] = range_limit[(int)DESCALE(tmp12 - tmp0, CONST_BITS+PASS1_BITS+3+1) & RANGE_MASK];

        wsptr += DCTSIZE;
    }
}

// FUNCTION: LOGS 0x10064910
void jpeg_idct_2x2(j_decompress_ptr cinfo, jpeg_component_info *compptr, JCOEFPTR coef_block, JSAMPARRAY output_buf, JDIMENSION output_col)
{
    INT32 tmp0, tmp10, z1;
    JCOEFPTR inptr;
    ISLOW_MULT_TYPE *quantptr;
    int *wsptr;
    JSAMPROW outptr;
    JSAMPLE *range_limit = IDCT_range_limit(cinfo);
    int ctr;
    int workspace[DCTSIZE*2];

    inptr = coef_block;
    quantptr = (ISLOW_MULT_TYPE *)compptr->dct_table;
    wsptr = workspace;
    for (ctr = DCTSIZE; ctr > 0; inptr++, quantptr++, wsptr++, ctr--) {
        if (ctr == DCTSIZE-2 || ctr == DCTSIZE-4 || ctr == DCTSIZE-6)
            continue;
        if ((inptr[DCTSIZE*1] | inptr[DCTSIZE*3] | inptr[DCTSIZE*5] | inptr[DCTSIZE*7]) == 0) {
            int dcval = DEQUANTIZE(inptr[DCTSIZE*0], quantptr[DCTSIZE*0]) << PASS1_BITS;

            wsptr[DCTSIZE*0] = dcval;
            wsptr[DCTSIZE*1] = dcval;

            continue;
        }

        z1 = DEQUANTIZE(inptr[DCTSIZE*0], quantptr[DCTSIZE*0]);
        tmp10 = z1 << (CONST_BITS+2);

        z1 = DEQUANTIZE(inptr[DCTSIZE*7], quantptr[DCTSIZE*7]);
        tmp0 = MULTIPLY(z1, -FIX_0_720959822);
        z1 = DEQUANTIZE(inptr[DCTSIZE*5], quantptr[DCTSIZE*5]);
        tmp0 += MULTIPLY(z1, FIX_0_850430095);
        z1 = DEQUANTIZE(inptr[DCTSIZE*3], quantptr[DCTSIZE*3]);
        tmp0 += MULTIPLY(z1, -FIX_1_272758580);
        z1 = DEQUANTIZE(inptr[DCTSIZE*1], quantptr[DCTSIZE*1]);
        tmp0 += MULTIPLY(z1, FIX_3_624509785);

        wsptr[DCTSIZE*0] = (int)DESCALE(tmp10 + tmp0, CONST_BITS-PASS1_BITS+2);
        wsptr[DCTSIZE*1] = (int)DESCALE(tmp10 - tmp0, CONST_BITS-PASS1_BITS+2);
    }

    wsptr = workspace;
    for (ctr = 0; ctr < 2; ctr++) {
        outptr = output_buf[ctr] + output_col;
        if ((wsptr[1] | wsptr[3] | wsptr[5] | wsptr[7]) == 0) {
            JSAMPLE dcval = range_limit[(int)DESCALE((INT32)wsptr[0], PASS1_BITS+3) & RANGE_MASK];

            outptr[0] = dcval;
            outptr[1] = dcval;

            wsptr += DCTSIZE;
            continue;
        }

        tmp10 = ((INT32)wsptr[0]) << (CONST_BITS+2);

        tmp0 = MULTIPLY((INT32)wsptr[7], -FIX_0_720959822)
             + MULTIPLY((INT32)wsptr[5], FIX_0_850430095)
             + MULTIPLY((INT32)wsptr[3], -FIX_1_272758580)
             + MULTIPLY((INT32)wsptr[1], FIX_3_624509785);

        outptr[0] = range_limit[(int)DESCALE(tmp10 + tmp0, CONST_BITS+PASS1_BITS+3+2) & RANGE_MASK];
        outptr[1] = range_limit[(int)DESCALE(tmp10 - tmp0, CONST_BITS+PASS1_BITS+3+2) & RANGE_MASK];

        wsptr += DCTSIZE;
    }
}

// FUNCTION: LOGS 0x10064b30
void jpeg_idct_1x1(j_decompress_ptr cinfo, jpeg_component_info *compptr, JCOEFPTR coef_block, JSAMPARRAY output_buf, JDIMENSION output_col)
{
    int dcval;
    ISLOW_MULT_TYPE *quantptr;
    JSAMPLE *range_limit = IDCT_range_limit(cinfo);

    quantptr = (ISLOW_MULT_TYPE *)compptr->dct_table;
    dcval = DEQUANTIZE(coef_block[0], quantptr[0]);
    dcval = (int)DESCALE((INT32)dcval, 3);

    output_buf[0][output_col] = range_limit[dcval & RANGE_MASK];
}
