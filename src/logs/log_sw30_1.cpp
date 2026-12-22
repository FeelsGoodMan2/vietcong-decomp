// logs.dll: IJG libjpeg 6a decompressor, part 1: jdcolor.c, jddctmgr.c, jdhuff.c, jdmainct.c, jdmaster.c, jdmerge.c.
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

// ---- jdcolor.c

typedef struct {
    struct jpeg_color_deconverter pub;  // +0x00
    int *Cr_r_tab;                      // +0x08
    int *Cb_b_tab;                      // +0x0c
    INT32 *Cr_g_tab;                    // +0x10
    INT32 *Cb_g_tab;                    // +0x14
} my_color_deconverter;
typedef my_color_deconverter *my_cconvert_ptr;

#define SCALEBITS 16

void build_ycc_rgb_table(j_decompress_ptr cinfo); // 0x1005c180
void null_convert(j_decompress_ptr cinfo, JSAMPIMAGE input_buf, JDIMENSION input_row, JSAMPARRAY output_buf, int num_rows);
void grayscale_convert(j_decompress_ptr cinfo, JSAMPIMAGE input_buf, JDIMENSION input_row, JSAMPARRAY output_buf, int num_rows);
void ycc_rgb_convert(j_decompress_ptr cinfo, JSAMPIMAGE input_buf, JDIMENSION input_row, JSAMPARRAY output_buf, int num_rows);
void ycck_cmyk_convert(j_decompress_ptr cinfo, JSAMPIMAGE input_buf, JDIMENSION input_row, JSAMPARRAY output_buf, int num_rows);

// FUNCTION: LOGS 0x100603c0
void jinit_color_deconverter(j_decompress_ptr cinfo)
{
    my_cconvert_ptr cconvert;
    int ci;

    cconvert = (my_cconvert_ptr)(*cinfo->mem->alloc_small)(cinfo, JPOOL_IMAGE, sizeof(my_color_deconverter));
    cinfo->cconvert = (struct jpeg_color_deconverter *)cconvert;
    cconvert->pub.start_pass = start_pass_dcolor;

    switch (cinfo->jpeg_color_space) {
    case JCS_GRAYSCALE:
        if (cinfo->num_components != 1)
            ERREXIT(cinfo, JERR_BAD_J_COLORSPACE);
        break;
    case JCS_RGB:
    case JCS_YCbCr:
        if (cinfo->num_components != 3)
            ERREXIT(cinfo, JERR_BAD_J_COLORSPACE);
        break;
    case JCS_CMYK:
    case JCS_YCCK:
        if (cinfo->num_components != 4)
            ERREXIT(cinfo, JERR_BAD_J_COLORSPACE);
        break;
    default:
        if (cinfo->num_components < 1)
            ERREXIT(cinfo, JERR_BAD_J_COLORSPACE);
        break;
    }

    switch (cinfo->out_color_space) {
    case JCS_GRAYSCALE:
        cinfo->out_color_components = 1;
        if (cinfo->jpeg_color_space == JCS_GRAYSCALE || cinfo->jpeg_color_space == JCS_YCbCr) {
            cconvert->pub.color_convert = grayscale_convert;
            for (ci = 1; ci < cinfo->num_components; ci++)
                cinfo->comp_info[ci].component_needed = FALSE;
        } else
            ERREXIT(cinfo, JERR_CONVERSION_NOTIMPL);
        break;
    case JCS_RGB:
        cinfo->out_color_components = 3;
        if (cinfo->jpeg_color_space == JCS_YCbCr) {
            cconvert->pub.color_convert = ycc_rgb_convert;
            build_ycc_rgb_table(cinfo);
        } else if (cinfo->jpeg_color_space == JCS_RGB) {
            cconvert->pub.color_convert = null_convert;
        } else
            ERREXIT(cinfo, JERR_CONVERSION_NOTIMPL);
        break;
    case JCS_CMYK:
        cinfo->out_color_components = 4;
        if (cinfo->jpeg_color_space == JCS_YCCK) {
            cconvert->pub.color_convert = ycck_cmyk_convert;
            build_ycc_rgb_table(cinfo);
        } else if (cinfo->jpeg_color_space == JCS_CMYK) {
            cconvert->pub.color_convert = null_convert;
        } else
            ERREXIT(cinfo, JERR_CONVERSION_NOTIMPL);
        break;
    default:
        if (cinfo->out_color_space == cinfo->jpeg_color_space) {
            cinfo->out_color_components = cinfo->num_components;
            cconvert->pub.color_convert = null_convert;
        } else
            ERREXIT(cinfo, JERR_CONVERSION_NOTIMPL);
        break;
    }

    if (cinfo->quantize_colors)
        cinfo->output_components = 1;
    else
        cinfo->output_components = cinfo->out_color_components;
}

// FUNCTION: LOGS 0x10060580
void ycc_rgb_convert(j_decompress_ptr cinfo, JSAMPIMAGE input_buf, JDIMENSION input_row, JSAMPARRAY output_buf, int num_rows)
{
    my_cconvert_ptr cconvert = (my_cconvert_ptr)cinfo->cconvert;
    register int y, cb, cr;
    register JSAMPROW outptr;
    register JSAMPROW inptr0, inptr1, inptr2;
    register JDIMENSION col;
    JDIMENSION num_cols = cinfo->output_width;
    register JSAMPLE *range_limit = cinfo->sample_range_limit;
    register int *Crrtab = cconvert->Cr_r_tab;
    register int *Cbbtab = cconvert->Cb_b_tab;
    register INT32 *Crgtab = cconvert->Cr_g_tab;
    register INT32 *Cbgtab = cconvert->Cb_g_tab;

    while (--num_rows >= 0) {
        inptr0 = input_buf[0][input_row];
        inptr1 = input_buf[1][input_row];
        inptr2 = input_buf[2][input_row];
        input_row++;
        outptr = *output_buf++;
        for (col = 0; col < num_cols; col++) {
            y = (int)inptr0[col];
            cb = (int)inptr1[col];
            cr = (int)inptr2[col];
            outptr[0] = range_limit[y + Crrtab[cr]];
            outptr[1] = range_limit[y + ((int)((Cbgtab[cb] + Crgtab[cr]) >> SCALEBITS))];
            outptr[2] = range_limit[y + Cbbtab[cb]];
            outptr += 3;
        }
    }
}

// FUNCTION: LOGS 0x100606b0
void null_convert(j_decompress_ptr cinfo, JSAMPIMAGE input_buf, JDIMENSION input_row, JSAMPARRAY output_buf, int num_rows)
{
    register JSAMPROW inptr, outptr;
    register JDIMENSION count;
    register int num_components = cinfo->num_components;
    JDIMENSION num_cols = cinfo->output_width;
    int ci;

    while (--num_rows >= 0) {
        for (ci = 0; ci < num_components; ci++) {
            inptr = input_buf[ci][input_row];
            outptr = output_buf[0] + ci;
            for (count = num_cols; count > 0; count--) {
                *outptr = *inptr++;
                outptr += num_components;
            }
        }
        input_row++;
        output_buf++;
    }
}

// FUNCTION: LOGS 0x10060740
void grayscale_convert(j_decompress_ptr cinfo, JSAMPIMAGE input_buf, JDIMENSION input_row, JSAMPARRAY output_buf, int num_rows)
{
    jcopy_sample_rows(input_buf[0], (int)input_row, output_buf, 0, num_rows, cinfo->output_width);
}

// FUNCTION: LOGS 0x100607a0
void ycck_cmyk_convert(j_decompress_ptr cinfo, JSAMPIMAGE input_buf, JDIMENSION input_row, JSAMPARRAY output_buf, int num_rows)
{
    my_cconvert_ptr cconvert = (my_cconvert_ptr)cinfo->cconvert;
    register int y, cb, cr;
    register JSAMPROW outptr;
    register JSAMPROW inptr0, inptr1, inptr2, inptr3;
    register JDIMENSION col;
    JDIMENSION num_cols = cinfo->output_width;
    register JSAMPLE *range_limit = cinfo->sample_range_limit;
    register int *Crrtab = cconvert->Cr_r_tab;
    register int *Cbbtab = cconvert->Cb_b_tab;
    register INT32 *Crgtab = cconvert->Cr_g_tab;
    register INT32 *Cbgtab = cconvert->Cb_g_tab;

    while (--num_rows >= 0) {
        inptr0 = input_buf[0][input_row];
        inptr1 = input_buf[1][input_row];
        inptr2 = input_buf[2][input_row];
        inptr3 = input_buf[3][input_row];
        input_row++;
        outptr = *output_buf++;
        for (col = 0; col < num_cols; col++) {
            y = (int)inptr0[col];
            cb = (int)inptr1[col];
            cr = (int)inptr2[col];
            outptr[0] = range_limit[MAXJSAMPLE - (y + Crrtab[cr])];
            outptr[1] = range_limit[MAXJSAMPLE - (y + ((int)((Cbgtab[cb] + Crgtab[cr]) >> SCALEBITS)))];
            outptr[2] = range_limit[MAXJSAMPLE - (y + Cbbtab[cb])];
            outptr[3] = inptr3[col];
            outptr += 4;
        }
    }
}

// ---- jddctmgr.c

typedef struct {
    struct jpeg_inverse_dct pub;        // +0x00
    int cur_method[10];                 // +0x2c
} my_idct_controller;
typedef my_idct_controller *my_idct_ptr;

typedef int ISLOW_MULT_TYPE;
typedef union {
    ISLOW_MULT_TYPE islow_array[DCTSIZE2];
} multiplier_table;

void jpeg_idct_islow(j_decompress_ptr cinfo, jpeg_component_info *compptr, JCOEFPTR coef_block, JSAMPARRAY output_buf, JDIMENSION output_col); // 0x10063f30
void jpeg_idct_4x4(j_decompress_ptr cinfo, jpeg_component_info *compptr, JCOEFPTR coef_block, JSAMPARRAY output_buf, JDIMENSION output_col); // 0x10064550
void jpeg_idct_2x2(j_decompress_ptr cinfo, jpeg_component_info *compptr, JCOEFPTR coef_block, JSAMPARRAY output_buf, JDIMENSION output_col); // 0x10064910
void jpeg_idct_1x1(j_decompress_ptr cinfo, jpeg_component_info *compptr, JCOEFPTR coef_block, JSAMPARRAY output_buf, JDIMENSION output_col); // 0x10064b30
void start_pass_idct(j_decompress_ptr cinfo);

// FUNCTION: LOGS 0x10060900
void jinit_inverse_dct(j_decompress_ptr cinfo)
{
    my_idct_ptr idct;
    int ci;
    jpeg_component_info *compptr;

    idct = (my_idct_ptr)(*cinfo->mem->alloc_small)(cinfo, JPOOL_IMAGE, sizeof(my_idct_controller));
    cinfo->idct = (struct jpeg_inverse_dct *)idct;
    idct->pub.start_pass = start_pass_idct;

    for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components; ci++, compptr++) {
        compptr->dct_table = (*cinfo->mem->alloc_small)(cinfo, JPOOL_IMAGE, sizeof(multiplier_table));
        memset(compptr->dct_table, 0, sizeof(multiplier_table));
        idct->cur_method[ci] = -1;
    }
}

// FUNCTION: LOGS 0x10060980
void start_pass_idct(j_decompress_ptr cinfo)
{
    my_idct_ptr idct = (my_idct_ptr)cinfo->idct;
    int ci, i;
    jpeg_component_info *compptr;
    int method = 0;
    inverse_DCT_method_ptr method_ptr = NULL;
    JQUANT_TBL *qtbl;

    for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components; ci++, compptr++) {
        switch (compptr->DCT_scaled_size) {
        case 1:
            method_ptr = jpeg_idct_1x1;
            method = JDCT_ISLOW;
            break;
        case 2:
            method_ptr = jpeg_idct_2x2;
            method = JDCT_ISLOW;
            break;
        case 4:
            method_ptr = jpeg_idct_4x4;
            method = JDCT_ISLOW;
            break;
        case DCTSIZE:
            switch (cinfo->dct_method) {
            case JDCT_ISLOW:
                method_ptr = jpeg_idct_islow;
                method = JDCT_ISLOW;
                break;
            default:
                ERREXIT(cinfo, JERR_NOT_COMPILED);
                break;
            }
            break;
        default:
            ERREXIT1(cinfo, JERR_BAD_DCTSIZE, compptr->DCT_scaled_size);
            break;
        }
        idct->pub.inverse_DCT[ci] = method_ptr;
        if (!compptr->component_needed || idct->cur_method[ci] == method)
            continue;
        qtbl = compptr->quant_table;
        if (qtbl == NULL)
            continue;
        idct->cur_method[ci] = method;
        switch (method) {
        case JDCT_ISLOW:
            {
                ISLOW_MULT_TYPE *ismtbl = (ISLOW_MULT_TYPE *)compptr->dct_table;
                for (i = 0; i < DCTSIZE2; i++) {
                    ismtbl[i] = (ISLOW_MULT_TYPE)qtbl->quantval[i];
                }
            }
            break;
        default:
            ERREXIT(cinfo, JERR_NOT_COMPILED);
            break;
        }
    }
}

// ---- jdhuff.c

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
    int last_dc_val[4];
} savable_state;

typedef struct {
    struct jpeg_entropy_decoder pub;    // +0x00
    bitread_perm_state bitstate;        // +0x08
    savable_state saved;                // +0x14
    unsigned int restarts_to_go;        // +0x24
    d_derived_tbl *dc_derived_tbls[4];  // +0x28
    d_derived_tbl *ac_derived_tbls[4];  // +0x38
} huff_entropy_decoder;
typedef huff_entropy_decoder *huff_entropy_ptr;

void start_pass_huff_decoder(j_decompress_ptr cinfo);
boolean decode_mcu(j_decompress_ptr cinfo, JBLOCKROW *MCU_data);

// FUNCTION: LOGS 0x10060a90
void jinit_huff_decoder(j_decompress_ptr cinfo)
{
    huff_entropy_ptr entropy;
    int i;

    entropy = (huff_entropy_ptr)(*cinfo->mem->alloc_small)(cinfo, JPOOL_IMAGE, sizeof(huff_entropy_decoder));
    cinfo->entropy = (struct jpeg_entropy_decoder *)entropy;
    entropy->pub.start_pass = start_pass_huff_decoder;
    entropy->pub.decode_mcu = decode_mcu;

    for (i = 0; i < 4; i++) {
        entropy->dc_derived_tbls[i] = entropy->ac_derived_tbls[i] = NULL;
    }
}

// FUNCTION: LOGS 0x10060ad0
void start_pass_huff_decoder(j_decompress_ptr cinfo)
{
    huff_entropy_ptr entropy = (huff_entropy_ptr)cinfo->entropy;
    int ci, dctbl, actbl;
    jpeg_component_info *compptr;

    if (cinfo->Ss != 0 || cinfo->Se != DCTSIZE2 - 1 || cinfo->Ah != 0 || cinfo->Al != 0)
        WARNMS(cinfo, JWRN_NOT_SEQUENTIAL);

    for (ci = 0; ci < cinfo->comps_in_scan; ci++) {
        compptr = cinfo->cur_comp_info[ci];
        dctbl = compptr->dc_tbl_no;
        actbl = compptr->ac_tbl_no;
        if (dctbl < 0 || dctbl >= 4 || cinfo->dc_huff_tbl_ptrs[dctbl] == NULL)
            ERREXIT1(cinfo, JERR_NO_HUFF_TABLE, dctbl);
        if (actbl < 0 || actbl >= 4 || cinfo->ac_huff_tbl_ptrs[actbl] == NULL)
            ERREXIT1(cinfo, JERR_NO_HUFF_TABLE, actbl);
        jpeg_make_d_derived_tbl(cinfo, cinfo->dc_huff_tbl_ptrs[dctbl], &entropy->dc_derived_tbls[dctbl]);
        jpeg_make_d_derived_tbl(cinfo, cinfo->ac_huff_tbl_ptrs[actbl], &entropy->ac_derived_tbls[actbl]);
        entropy->saved.last_dc_val[ci] = 0;
    }

    entropy->bitstate.bits_left = 0;
    entropy->bitstate.get_buffer = 0;
    entropy->bitstate.printed_eod = FALSE;
    entropy->restarts_to_go = cinfo->restart_interval;
}

// FUNCTION: LOGS 0x10060c20
void jpeg_make_d_derived_tbl(j_decompress_ptr cinfo, JHUFF_TBL *htbl, d_derived_tbl **pdtbl)
{
    d_derived_tbl *dtbl;
    int p, i, l, si;
    int lookbits, ctr;
    char huffsize[257];
    unsigned int huffcode[257];
    unsigned int code;

    if (*pdtbl == NULL)
        *pdtbl = (d_derived_tbl *)(*cinfo->mem->alloc_small)(cinfo, JPOOL_IMAGE, sizeof(d_derived_tbl));
    dtbl = *pdtbl;
    dtbl->pub = htbl;

    p = 0;
    for (l = 1; l <= 16; l++) {
        for (i = 1; i <= (int)htbl->bits[l]; i++)
            huffsize[p++] = (char)l;
    }
    huffsize[p] = 0;

    code = 0;
    si = huffsize[0];
    p = 0;
    while (huffsize[p]) {
        while (((int)huffsize[p]) == si) {
            huffcode[p++] = code;
            code++;
        }
        code <<= 1;
        si++;
    }

    p = 0;
    for (l = 1; l <= 16; l++) {
        if (htbl->bits[l]) {
            dtbl->valptr[l] = p;
            dtbl->mincode[l] = huffcode[p];
            p += htbl->bits[l];
            dtbl->maxcode[l] = huffcode[p - 1];
        } else {
            dtbl->maxcode[l] = -1;
        }
    }
    dtbl->maxcode[17] = 0xFFFFFL;

    memset(dtbl->look_nbits, 0, sizeof(dtbl->look_nbits));

    p = 0;
    for (l = 1; l <= HUFF_LOOKAHEAD; l++) {
        for (i = 1; i <= (int)htbl->bits[l]; i++, p++) {
            lookbits = huffcode[p] << (HUFF_LOOKAHEAD - l);
            for (ctr = 1 << (HUFF_LOOKAHEAD - l); ctr > 0; ctr--) {
                dtbl->look_nbits[lookbits] = l;
                dtbl->look_sym[lookbits] = htbl->huffval[p];
                lookbits++;
            }
        }
    }
}

static inline boolean process_restart(j_decompress_ptr cinfo)
{
    huff_entropy_ptr entropy = (huff_entropy_ptr)cinfo->entropy;
    int ci;

    cinfo->marker->discarded_bytes += entropy->bitstate.bits_left / 8;
    entropy->bitstate.bits_left = 0;

    if (!(*cinfo->marker->read_restart_marker)(cinfo))
        return FALSE;

    for (ci = 0; ci < cinfo->comps_in_scan; ci++)
        entropy->saved.last_dc_val[ci] = 0;

    entropy->restarts_to_go = cinfo->restart_interval;
    entropy->bitstate.printed_eod = FALSE;
    return TRUE;
}

// FUNCTION: LOGS 0x10060e10
boolean decode_mcu(j_decompress_ptr cinfo, JBLOCKROW *MCU_data)
{
    huff_entropy_ptr entropy = (huff_entropy_ptr)cinfo->entropy;
    register int s, k, r;
    int blkn, ci;
    JBLOCKROW block;
    BITREAD_STATE_VARS;
    savable_state state;
    d_derived_tbl *dctbl;
    d_derived_tbl *actbl;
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
        dctbl = entropy->dc_derived_tbls[compptr->dc_tbl_no];
        actbl = entropy->ac_derived_tbls[compptr->ac_tbl_no];

        HUFF_DECODE(s, br_state, dctbl, return FALSE, label1);
        if (s) {
            CHECK_BIT_BUFFER(br_state, s, return FALSE);
            r = GET_BITS(s);
            s = HUFF_EXTEND(r, s);
        }

        if (!compptr->component_needed)
            goto skip_ACs;

        s += state.last_dc_val[ci];
        state.last_dc_val[ci] = s;
        (*block)[0] = (JCOEF)s;

        if (compptr->DCT_scaled_size > 1) {
            for (k = 1; k < DCTSIZE2; k++) {
                HUFF_DECODE(s, br_state, actbl, return FALSE, label2);

                r = s >> 4;
                s &= 15;

                if (s) {
                    k += r;
                    CHECK_BIT_BUFFER(br_state, s, return FALSE);
                    r = GET_BITS(s);
                    s = HUFF_EXTEND(r, s);
                    (*block)[jpeg_natural_order[k]] = (JCOEF)s;
                } else {
                    if (r != 15)
                        break;
                    k += 15;
                }
            }
        } else {
skip_ACs:
            for (k = 1; k < DCTSIZE2; k++) {
                HUFF_DECODE(s, br_state, actbl, return FALSE, label3);

                r = s >> 4;
                s &= 15;

                if (s) {
                    k += r;
                    CHECK_BIT_BUFFER(br_state, s, return FALSE);
                    DROP_BITS(s);
                } else {
                    if (r != 15)
                        break;
                    k += 15;
                }
            }
        }
    }

    BITREAD_SAVE_STATE(cinfo, entropy->bitstate);
    entropy->saved = state;

    entropy->restarts_to_go--;
    return TRUE;
}

// FUNCTION: LOGS 0x100612b0
boolean jpeg_fill_bit_buffer(bitread_working_state *state, register bit_buf_type get_buffer, register int bits_left, int nbits)
{
    register const JOCTET *next_input_byte = state->next_input_byte;
    register size_t bytes_in_buffer = state->bytes_in_buffer;
    register int c;

    while (bits_left < MIN_GET_BITS) {
        if (state->unread_marker != 0)
            goto no_more_data;

        if (bytes_in_buffer == 0) {
            if (!(*state->cinfo->src->fill_input_buffer)(state->cinfo))
                return FALSE;
            next_input_byte = state->cinfo->src->next_input_byte;
            bytes_in_buffer = state->cinfo->src->bytes_in_buffer;
        }
        bytes_in_buffer--;
        c = *next_input_byte++;

        if (c == 0xFF) {
            do {
                if (bytes_in_buffer == 0) {
                    if (!(*state->cinfo->src->fill_input_buffer)(state->cinfo))
                        return FALSE;
                    next_input_byte = state->cinfo->src->next_input_byte;
                    bytes_in_buffer = state->cinfo->src->bytes_in_buffer;
                }
                bytes_in_buffer--;
                c = *next_input_byte++;
            } while (c == 0xFF);

            if (c == 0) {
                c = 0xFF;
            } else {
                state->unread_marker = c;
no_more_data:
                if (bits_left >= nbits)
                    break;
                if (!*(state->printed_eod_ptr)) {
                    WARNMS(state->cinfo, JWRN_HIT_MARKER);
                    *(state->printed_eod_ptr) = TRUE;
                }
                c = 0;
            }
        }

        get_buffer = (get_buffer << 8) | c;
        bits_left += 8;
    }

    state->next_input_byte = next_input_byte;
    state->bytes_in_buffer = bytes_in_buffer;
    state->get_buffer = get_buffer;
    state->bits_left = bits_left;
    return TRUE;
}

// FUNCTION: LOGS 0x100613b0
int jpeg_huff_decode(bitread_working_state *state, register bit_buf_type get_buffer, register int bits_left,
    d_derived_tbl *htbl, int min_bits)
{
    register int l = min_bits;
    register INT32 code;

    CHECK_BIT_BUFFER(*state, l, return -1);
    code = GET_BITS(l);

    while (code > htbl->maxcode[l]) {
        code <<= 1;
        CHECK_BIT_BUFFER(*state, 1, return -1);
        code |= GET_BITS(1);
        l++;
    }

    state->get_buffer = get_buffer;
    state->bits_left = bits_left;

    if (l > 16) {
        WARNMS(state->cinfo, JWRN_HUFF_BAD_CODE);
        return 0;
    }

    return htbl->pub->huffval[htbl->valptr[l] + ((int)(code - htbl->mincode[l]))];
}

// ---- jdmainct.c

typedef struct {
    struct jpeg_d_main_controller pub;  // +0x00
    JSAMPARRAY buffer[10];              // +0x08
    boolean buffer_full;                // +0x30
    JDIMENSION rowgroup_ctr;            // +0x34
    JSAMPIMAGE xbuffer[2];              // +0x38
    int whichptr;                       // +0x40
    int context_state;                  // +0x44
    JDIMENSION rowgroups_avail;         // +0x48
    JDIMENSION iMCU_row_ctr;            // +0x4c
} my_main_controller;
typedef my_main_controller *my_main_ptr;

#define CTX_PREPARE_FOR_IMCU 0
#define CTX_PROCESS_IMCU 1
#define CTX_POSTPONED_ROW 2

void start_pass_main(j_decompress_ptr cinfo, J_BUF_MODE pass_mode);
void process_data_simple_main(j_decompress_ptr cinfo, JSAMPARRAY output_buf, JDIMENSION *out_row_ctr, JDIMENSION out_rows_avail);
void process_data_context_main(j_decompress_ptr cinfo, JSAMPARRAY output_buf, JDIMENSION *out_row_ctr, JDIMENSION out_rows_avail);
void process_data_crank_post(j_decompress_ptr cinfo, JSAMPARRAY output_buf, JDIMENSION *out_row_ctr, JDIMENSION out_rows_avail);

static inline void alloc_funny_pointers(j_decompress_ptr cinfo)
{
    my_main_ptr main = (my_main_ptr)cinfo->main;
    int ci, rgroup;
    int M = cinfo->min_DCT_scaled_size;
    jpeg_component_info *compptr;
    JSAMPARRAY xbuf;

    main->xbuffer[0] = (JSAMPIMAGE)(*cinfo->mem->alloc_small)(cinfo, JPOOL_IMAGE,
        cinfo->num_components * 2 * sizeof(JSAMPARRAY));
    main->xbuffer[1] = main->xbuffer[0] + cinfo->num_components;

    for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components; ci++, compptr++) {
        rgroup = (compptr->v_samp_factor * compptr->DCT_scaled_size) / cinfo->min_DCT_scaled_size;
        xbuf = (JSAMPARRAY)(*cinfo->mem->alloc_small)(cinfo, JPOOL_IMAGE,
            2 * (rgroup * (M + 4)) * sizeof(JSAMPROW));
        xbuf += rgroup;
        main->xbuffer[0][ci] = xbuf;
        xbuf += rgroup * (M + 4);
        main->xbuffer[1][ci] = xbuf;
    }
}

static inline void make_funny_pointers(j_decompress_ptr cinfo)
{
    my_main_ptr main = (my_main_ptr)cinfo->main;
    int ci, i, rgroup;
    int M = cinfo->min_DCT_scaled_size;
    jpeg_component_info *compptr;
    JSAMPARRAY buf, xbuf0, xbuf1;

    for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components; ci++, compptr++) {
        rgroup = (compptr->v_samp_factor * compptr->DCT_scaled_size) / cinfo->min_DCT_scaled_size;
        xbuf0 = main->xbuffer[0][ci];
        xbuf1 = main->xbuffer[1][ci];
        buf = main->buffer[ci];
        for (i = 0; i < rgroup * (M + 2); i++) {
            xbuf0[i] = xbuf1[i] = buf[i];
        }
        for (i = 0; i < rgroup * 2; i++) {
            xbuf1[rgroup * (M - 2) + i] = buf[rgroup * M + i];
            xbuf1[rgroup * M + i] = buf[rgroup * (M - 2) + i];
        }
        for (i = 0; i < rgroup; i++) {
            xbuf0[i - rgroup] = xbuf0[0];
        }
    }
}

static inline void set_wraparound_pointers(j_decompress_ptr cinfo)
{
    my_main_ptr main = (my_main_ptr)cinfo->main;
    int ci, i, rgroup;
    int M = cinfo->min_DCT_scaled_size;
    jpeg_component_info *compptr;
    JSAMPARRAY xbuf0, xbuf1;

    for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components; ci++, compptr++) {
        rgroup = (compptr->v_samp_factor * compptr->DCT_scaled_size) / cinfo->min_DCT_scaled_size;
        xbuf0 = main->xbuffer[0][ci];
        xbuf1 = main->xbuffer[1][ci];
        for (i = 0; i < rgroup; i++) {
            xbuf0[i - rgroup] = xbuf0[rgroup * (M + 1) + i];
            xbuf1[i - rgroup] = xbuf1[rgroup * (M + 1) + i];
            xbuf0[rgroup * (M + 2) + i] = xbuf0[i];
            xbuf1[rgroup * (M + 2) + i] = xbuf1[i];
        }
    }
}

static inline void set_bottom_pointers(j_decompress_ptr cinfo)
{
    my_main_ptr main = (my_main_ptr)cinfo->main;
    int ci, i, rgroup, iMCUheight, rows_left;
    jpeg_component_info *compptr;
    JSAMPARRAY xbuf;

    for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components; ci++, compptr++) {
        iMCUheight = compptr->v_samp_factor * compptr->DCT_scaled_size;
        rgroup = iMCUheight / cinfo->min_DCT_scaled_size;
        rows_left = (int)(compptr->downsampled_height % (JDIMENSION)iMCUheight);
        if (rows_left == 0)
            rows_left = iMCUheight;
        if (ci == 0) {
            main->rowgroups_avail = (JDIMENSION)((rows_left - 1) / rgroup + 1);
        }
        xbuf = main->xbuffer[main->whichptr][ci];
        for (i = 0; i < rgroup * 2; i++) {
            xbuf[rows_left + i] = xbuf[rows_left - 1];
        }
    }
}

// FUNCTION: LOGS 0x100614a0
void jinit_d_main_controller(j_decompress_ptr cinfo, boolean need_full_buffer)
{
    my_main_ptr main;
    int ci, rgroup, ngroups;
    jpeg_component_info *compptr;

    main = (my_main_ptr)(*cinfo->mem->alloc_small)(cinfo, JPOOL_IMAGE, sizeof(my_main_controller));
    cinfo->main = (struct jpeg_d_main_controller *)main;
    main->pub.start_pass = start_pass_main;

    if (need_full_buffer)
        ERREXIT(cinfo, JERR_BAD_BUFFER_MODE);

    if (cinfo->upsample->need_context_rows) {
        if (cinfo->min_DCT_scaled_size < 2)
            ERREXIT(cinfo, JERR_NOTIMPL);
        alloc_funny_pointers(cinfo);
        ngroups = cinfo->min_DCT_scaled_size + 2;
    } else {
        ngroups = cinfo->min_DCT_scaled_size;
    }

    for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components; ci++, compptr++) {
        rgroup = (compptr->v_samp_factor * compptr->DCT_scaled_size) / cinfo->min_DCT_scaled_size;
        main->buffer[ci] = (*cinfo->mem->alloc_sarray)(cinfo, JPOOL_IMAGE,
            compptr->width_in_blocks * compptr->DCT_scaled_size, (JDIMENSION)(rgroup * ngroups));
    }
}

// FUNCTION: LOGS 0x10061620
void start_pass_main(j_decompress_ptr cinfo, J_BUF_MODE pass_mode)
{
    my_main_ptr main = (my_main_ptr)cinfo->main;

    switch (pass_mode) {
    case JBUF_PASS_THRU:
        if (cinfo->upsample->need_context_rows) {
            main->pub.process_data = process_data_context_main;
            make_funny_pointers(cinfo);
            main->whichptr = 0;
            main->context_state = CTX_PREPARE_FOR_IMCU;
            main->iMCU_row_ctr = 0;
        } else {
            main->pub.process_data = process_data_simple_main;
        }
        main->buffer_full = FALSE;
        main->rowgroup_ctr = 0;
        break;
    case JBUF_CRANK_DEST:
        main->pub.process_data = process_data_crank_post;
        break;
    default:
        ERREXIT(cinfo, JERR_BAD_BUFFER_MODE);
        break;
    }
}

// FUNCTION: LOGS 0x100617e0
void process_data_simple_main(j_decompress_ptr cinfo, JSAMPARRAY output_buf, JDIMENSION *out_row_ctr, JDIMENSION out_rows_avail)
{
    my_main_ptr main = (my_main_ptr)cinfo->main;
    JDIMENSION rowgroups_avail;

    if (!main->buffer_full) {
        if (!(*cinfo->coef->decompress_data)(cinfo, main->buffer))
            return;
        main->buffer_full = TRUE;
    }

    rowgroups_avail = (JDIMENSION)cinfo->min_DCT_scaled_size;

    (*cinfo->post->post_process_data)(cinfo, main->buffer, &main->rowgroup_ctr, rowgroups_avail,
        output_buf, out_row_ctr, out_rows_avail);

    if (main->rowgroup_ctr >= rowgroups_avail) {
        main->buffer_full = FALSE;
        main->rowgroup_ctr = 0;
    }
}

// FUNCTION: LOGS 0x10061860
void process_data_context_main(j_decompress_ptr cinfo, JSAMPARRAY output_buf, JDIMENSION *out_row_ctr, JDIMENSION out_rows_avail)
{
    my_main_ptr main = (my_main_ptr)cinfo->main;

    if (!main->buffer_full) {
        if (!(*cinfo->coef->decompress_data)(cinfo, main->xbuffer[main->whichptr]))
            return;
        main->buffer_full = TRUE;
        main->iMCU_row_ctr++;
    }

    switch (main->context_state) {
    case CTX_POSTPONED_ROW:
        (*cinfo->post->post_process_data)(cinfo, main->xbuffer[main->whichptr], &main->rowgroup_ctr,
            main->rowgroups_avail, output_buf, out_row_ctr, out_rows_avail);
        if (main->rowgroup_ctr < main->rowgroups_avail)
            return;
        main->context_state = CTX_PREPARE_FOR_IMCU;
        if (*out_row_ctr >= out_rows_avail)
            return;
        // fall through
    case CTX_PREPARE_FOR_IMCU:
        main->rowgroup_ctr = 0;
        main->rowgroups_avail = (JDIMENSION)(cinfo->min_DCT_scaled_size - 1);
        if (main->iMCU_row_ctr == cinfo->total_iMCU_rows)
            set_bottom_pointers(cinfo);
        main->context_state = CTX_PROCESS_IMCU;
        // fall through
    case CTX_PROCESS_IMCU:
        (*cinfo->post->post_process_data)(cinfo, main->xbuffer[main->whichptr], &main->rowgroup_ctr,
            main->rowgroups_avail, output_buf, out_row_ctr, out_rows_avail);
        if (main->rowgroup_ctr < main->rowgroups_avail)
            return;
        if (main->iMCU_row_ctr == 1)
            set_wraparound_pointers(cinfo);
        main->whichptr ^= 1;
        main->buffer_full = FALSE;
        main->rowgroup_ctr = (JDIMENSION)(cinfo->min_DCT_scaled_size + 1);
        main->rowgroups_avail = (JDIMENSION)(cinfo->min_DCT_scaled_size + 2);
        main->context_state = CTX_POSTPONED_ROW;
    }
}

// FUNCTION: LOGS 0x10061b50
void process_data_crank_post(j_decompress_ptr cinfo, JSAMPARRAY output_buf, JDIMENSION *out_row_ctr, JDIMENSION out_rows_avail)
{
    (*cinfo->post->post_process_data)(cinfo, (JSAMPIMAGE)NULL, (JDIMENSION *)NULL, (JDIMENSION)0,
        output_buf, out_row_ctr, out_rows_avail);
}

// ---- jdmaster.c

typedef struct {
    struct jpeg_decomp_master pub;      // +0x00
    int pass_number;                    // +0x0c
    boolean using_merged_upsample;      // +0x10
    struct jpeg_color_quantizer *quantizer_1pass; // +0x14
    struct jpeg_color_quantizer *quantizer_2pass; // +0x18
} my_decomp_master;
typedef my_decomp_master *my_master_ptr;

#define DSTATE_READY 202

// FUNCTION: LOGS 0x10061b80
boolean use_merged_upsample(j_decompress_ptr cinfo)
{
    if (cinfo->do_fancy_upsampling || cinfo->CCIR601_sampling)
        return FALSE;
    if (cinfo->jpeg_color_space != JCS_YCbCr || cinfo->num_components != 3 ||
        cinfo->out_color_space != JCS_RGB || cinfo->out_color_components != 3)
        return FALSE;
    if (cinfo->comp_info[0].h_samp_factor != 2 || cinfo->comp_info[1].h_samp_factor != 1 ||
        cinfo->comp_info[2].h_samp_factor != 1 || cinfo->comp_info[0].v_samp_factor > 2 ||
        cinfo->comp_info[1].v_samp_factor != 1 || cinfo->comp_info[2].v_samp_factor != 1)
        return FALSE;
    if (cinfo->comp_info[0].DCT_scaled_size != cinfo->min_DCT_scaled_size ||
        cinfo->comp_info[1].DCT_scaled_size != cinfo->min_DCT_scaled_size ||
        cinfo->comp_info[2].DCT_scaled_size != cinfo->min_DCT_scaled_size)
        return FALSE;
    return TRUE;
}

// FUNCTION: LOGS 0x10061c10
void jpeg_calc_output_dimensions(j_decompress_ptr cinfo)
{
    int ci;
    jpeg_component_info *compptr;

    if (cinfo->global_state != DSTATE_READY)
        ERREXIT1(cinfo, JERR_BAD_STATE, cinfo->global_state);

    if (cinfo->scale_num * 8 <= cinfo->scale_denom) {
        cinfo->output_width = (JDIMENSION)jdiv_round_up((long)cinfo->image_width, 8L);
        cinfo->output_height = (JDIMENSION)jdiv_round_up((long)cinfo->image_height, 8L);
        cinfo->min_DCT_scaled_size = 1;
    } else if (cinfo->scale_num * 4 <= cinfo->scale_denom) {
        cinfo->output_width = (JDIMENSION)jdiv_round_up((long)cinfo->image_width, 4L);
        cinfo->output_height = (JDIMENSION)jdiv_round_up((long)cinfo->image_height, 4L);
        cinfo->min_DCT_scaled_size = 2;
    } else if (cinfo->scale_num * 2 <= cinfo->scale_denom) {
        cinfo->output_width = (JDIMENSION)jdiv_round_up((long)cinfo->image_width, 2L);
        cinfo->output_height = (JDIMENSION)jdiv_round_up((long)cinfo->image_height, 2L);
        cinfo->min_DCT_scaled_size = 4;
    } else {
        cinfo->output_width = cinfo->image_width;
        cinfo->output_height = cinfo->image_height;
        cinfo->min_DCT_scaled_size = DCTSIZE;
    }

    for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components; ci++, compptr++) {
        int ssize = cinfo->min_DCT_scaled_size;
        while (ssize < DCTSIZE &&
               (compptr->h_samp_factor * ssize * 2 <= cinfo->max_h_samp_factor * cinfo->min_DCT_scaled_size) &&
               (compptr->v_samp_factor * ssize * 2 <= cinfo->max_v_samp_factor * cinfo->min_DCT_scaled_size)) {
            ssize = ssize * 2;
        }
        compptr->DCT_scaled_size = ssize;
    }

    for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components; ci++, compptr++) {
        compptr->downsampled_width = (JDIMENSION)jdiv_round_up((long)cinfo->image_width *
            (long)(compptr->h_samp_factor * compptr->DCT_scaled_size), (long)(cinfo->max_h_samp_factor * DCTSIZE));
        compptr->downsampled_height = (JDIMENSION)jdiv_round_up((long)cinfo->image_height *
            (long)(compptr->v_samp_factor * compptr->DCT_scaled_size), (long)(cinfo->max_v_samp_factor * DCTSIZE));
    }

    switch (cinfo->out_color_space) {
    case JCS_GRAYSCALE:
        cinfo->out_color_components = 1;
        break;
    case JCS_RGB:
    case JCS_YCbCr:
        cinfo->out_color_components = 3;
        break;
    case JCS_CMYK:
    case JCS_YCCK:
        cinfo->out_color_components = 4;
        break;
    default:
        cinfo->out_color_components = cinfo->num_components;
        break;
    }
    cinfo->output_components = (cinfo->quantize_colors ? 1 : cinfo->out_color_components);

    if (use_merged_upsample(cinfo))
        cinfo->rec_outbuf_height = cinfo->max_v_samp_factor;
    else
        cinfo->rec_outbuf_height = 1;
}

// FUNCTION: LOGS 0x10061e40
void prepare_for_output_pass(j_decompress_ptr cinfo)
{
    my_master_ptr master = (my_master_ptr)cinfo->master;

    if (master->pub.is_dummy_pass) {
        master->pub.is_dummy_pass = FALSE;
        (*cinfo->cquantize->start_pass)(cinfo, FALSE);
        (*cinfo->post->start_pass)(cinfo, JBUF_CRANK_DEST);
        (*cinfo->main->start_pass)(cinfo, JBUF_CRANK_DEST);
    } else {
        if (cinfo->quantize_colors && cinfo->colormap == NULL) {
            if (cinfo->two_pass_quantize && cinfo->enable_2pass_quant) {
                cinfo->cquantize = master->quantizer_2pass;
                master->pub.is_dummy_pass = TRUE;
            } else if (cinfo->enable_1pass_quant) {
                cinfo->cquantize = master->quantizer_1pass;
            } else {
                ERREXIT(cinfo, JERR_MODE_CHANGE);
            }
        }
        (*cinfo->idct->start_pass)(cinfo);
        (*cinfo->coef->start_output_pass)(cinfo);
        if (!cinfo->raw_data_out) {
            if (!master->using_merged_upsample)
                (*cinfo->cconvert->start_pass)(cinfo);
            (*cinfo->upsample->start_pass)(cinfo);
            if (cinfo->quantize_colors)
                (*cinfo->cquantize->start_pass)(cinfo, master->pub.is_dummy_pass);
            (*cinfo->post->start_pass)(cinfo, (master->pub.is_dummy_pass ? JBUF_SAVE_AND_PASS : JBUF_PASS_THRU));
            (*cinfo->main->start_pass)(cinfo, JBUF_PASS_THRU);
        }
    }

    if (cinfo->progress != NULL) {
        cinfo->progress->completed_passes = master->pass_number;
        cinfo->progress->total_passes = master->pass_number + (master->pub.is_dummy_pass ? 2 : 1);
        if (cinfo->buffered_image && !cinfo->inputctl->eoi_reached) {
            cinfo->progress->total_passes += (cinfo->enable_2pass_quant ? 2 : 1);
        }
    }
}

// FUNCTION: LOGS 0x10061fa0
void finish_output_pass(j_decompress_ptr cinfo)
{
    my_master_ptr master = (my_master_ptr)cinfo->master;

    if (cinfo->quantize_colors)
        (*cinfo->cquantize->finish_pass)(cinfo);
    master->pass_number++;
}

// ---- jdmerge.c

typedef struct {
    struct jpeg_upsampler pub;          // +0x00
    void (*upmethod)(j_decompress_ptr cinfo, JSAMPIMAGE input_buf, JDIMENSION in_row_group_ctr, JSAMPARRAY output_buf); // +0x0c
    int *Cr_r_tab;                      // +0x10
    int *Cb_b_tab;                      // +0x14
    INT32 *Cr_g_tab;                    // +0x18
    INT32 *Cb_g_tab;                    // +0x1c
    JSAMPROW spare_row;                 // +0x20
    boolean spare_full;                 // +0x24
    JDIMENSION out_row_width;           // +0x28
    JDIMENSION rows_to_go;              // +0x2c
} my_merged_upsampler;
typedef my_merged_upsampler *my_merged_ptr;

void start_pass_merged_upsample(j_decompress_ptr cinfo);
void merged_2v_upsample(j_decompress_ptr cinfo, JSAMPIMAGE input_buf, JDIMENSION *in_row_group_ctr,
    JDIMENSION in_row_groups_avail, JSAMPARRAY output_buf, JDIMENSION *out_row_ctr, JDIMENSION out_rows_avail);
void merged_1v_upsample(j_decompress_ptr cinfo, JSAMPIMAGE input_buf, JDIMENSION *in_row_group_ctr,
    JDIMENSION in_row_groups_avail, JSAMPARRAY output_buf, JDIMENSION *out_row_ctr, JDIMENSION out_rows_avail);
void h2v1_merged_upsample(j_decompress_ptr cinfo, JSAMPIMAGE input_buf, JDIMENSION in_row_group_ctr, JSAMPARRAY output_buf);
void h2v2_merged_upsample(j_decompress_ptr cinfo, JSAMPIMAGE input_buf, JDIMENSION in_row_group_ctr, JSAMPARRAY output_buf);

// The original calls the build_ycc_rgb_table of jdcolor.c here (the two static functions were merged by the linker).
// FUNCTION: LOGS 0x10061fd0
void jinit_merged_upsampler(j_decompress_ptr cinfo)
{
    my_merged_ptr upsample;

    upsample = (my_merged_ptr)(*cinfo->mem->alloc_small)(cinfo, JPOOL_IMAGE, sizeof(my_merged_upsampler));
    cinfo->upsample = (struct jpeg_upsampler *)upsample;
    upsample->pub.start_pass = start_pass_merged_upsample;
    upsample->pub.need_context_rows = FALSE;

    upsample->out_row_width = cinfo->output_width * cinfo->out_color_components;

    if (cinfo->max_v_samp_factor == 2) {
        upsample->pub.upsample = merged_2v_upsample;
        upsample->upmethod = h2v2_merged_upsample;
        upsample->spare_row = (JSAMPROW)(*cinfo->mem->alloc_large)(cinfo, JPOOL_IMAGE,
            (size_t)(upsample->out_row_width * sizeof(JSAMPLE)));
    } else {
        upsample->pub.upsample = merged_1v_upsample;
        upsample->upmethod = h2v1_merged_upsample;
        upsample->spare_row = NULL;
    }

    build_ycc_rgb_table(cinfo);
}

// FUNCTION: LOGS 0x10062060
void start_pass_merged_upsample(j_decompress_ptr cinfo)
{
    my_merged_ptr upsample = (my_merged_ptr)cinfo->upsample;

    upsample->spare_full = FALSE;
    upsample->rows_to_go = cinfo->output_height;
}

// FUNCTION: LOGS 0x10062080
void merged_2v_upsample(j_decompress_ptr cinfo, JSAMPIMAGE input_buf, JDIMENSION *in_row_group_ctr,
    JDIMENSION in_row_groups_avail, JSAMPARRAY output_buf, JDIMENSION *out_row_ctr, JDIMENSION out_rows_avail)
{
    my_merged_ptr upsample = (my_merged_ptr)cinfo->upsample;
    JSAMPROW work_ptrs[2];
    JDIMENSION num_rows;

    if (upsample->spare_full) {
        jcopy_sample_rows(&upsample->spare_row, 0, output_buf + *out_row_ctr, 0, 1, upsample->out_row_width);
        num_rows = 1;
        upsample->spare_full = FALSE;
    } else {
        num_rows = 2;
        if (num_rows > upsample->rows_to_go)
            num_rows = upsample->rows_to_go;
        out_rows_avail -= *out_row_ctr;
        if (num_rows > out_rows_avail)
            num_rows = out_rows_avail;
        work_ptrs[0] = output_buf[*out_row_ctr];
        if (num_rows > 1) {
            work_ptrs[1] = output_buf[*out_row_ctr + 1];
        } else {
            work_ptrs[1] = upsample->spare_row;
            upsample->spare_full = TRUE;
        }
        (*upsample->upmethod)(cinfo, input_buf, *in_row_group_ctr, work_ptrs);
    }

    *out_row_ctr += num_rows;
    upsample->rows_to_go -= num_rows;
    if (!upsample->spare_full)
        (*in_row_group_ctr)++;
}

// FUNCTION: LOGS 0x10062150
void merged_1v_upsample(j_decompress_ptr cinfo, JSAMPIMAGE input_buf, JDIMENSION *in_row_group_ctr,
    JDIMENSION in_row_groups_avail, JSAMPARRAY output_buf, JDIMENSION *out_row_ctr, JDIMENSION out_rows_avail)
{
    my_merged_ptr upsample = (my_merged_ptr)cinfo->upsample;

    (*upsample->upmethod)(cinfo, input_buf, *in_row_group_ctr, output_buf + *out_row_ctr);
    (*out_row_ctr)++;
    (*in_row_group_ctr)++;
}

// FUNCTION: LOGS 0x10062190
void h2v1_merged_upsample(j_decompress_ptr cinfo, JSAMPIMAGE input_buf, JDIMENSION in_row_group_ctr, JSAMPARRAY output_buf)
{
    my_merged_ptr upsample = (my_merged_ptr)cinfo->upsample;
    register int y, cred, cgreen, cblue;
    int cb, cr;
    register JSAMPROW outptr;
    JSAMPROW inptr0, inptr1, inptr2;
    JDIMENSION col;
    register JSAMPLE *range_limit = cinfo->sample_range_limit;
    int *Crrtab = upsample->Cr_r_tab;
    int *Cbbtab = upsample->Cb_b_tab;
    INT32 *Crgtab = upsample->Cr_g_tab;
    INT32 *Cbgtab = upsample->Cb_g_tab;

    inptr0 = input_buf[0][in_row_group_ctr];
    inptr1 = input_buf[1][in_row_group_ctr];
    inptr2 = input_buf[2][in_row_group_ctr];
    outptr = output_buf[0];
    for (col = cinfo->output_width >> 1; col > 0; col--) {
        cb = (int)*inptr1++;
        cr = (int)*inptr2++;
        cred = Crrtab[cr];
        cgreen = (int)((Cbgtab[cb] + Crgtab[cr]) >> SCALEBITS);
        cblue = Cbbtab[cb];
        y = (int)*inptr0++;
        outptr[0] = range_limit[y + cred];
        outptr[1] = range_limit[y + cgreen];
        outptr[2] = range_limit[y + cblue];
        outptr += 3;
        y = (int)*inptr0++;
        outptr[0] = range_limit[y + cred];
        outptr[1] = range_limit[y + cgreen];
        outptr[2] = range_limit[y + cblue];
        outptr += 3;
    }
    if (cinfo->output_width & 1) {
        cb = (int)*inptr1;
        cr = (int)*inptr2;
        cred = Crrtab[cr];
        cgreen = (int)((Cbgtab[cb] + Crgtab[cr]) >> SCALEBITS);
        cblue = Cbbtab[cb];
        y = (int)*inptr0;
        outptr[0] = range_limit[y + cred];
        outptr[1] = range_limit[y + cgreen];
        outptr[2] = range_limit[y + cblue];
    }
}

// FUNCTION: LOGS 0x100622e0
void h2v2_merged_upsample(j_decompress_ptr cinfo, JSAMPIMAGE input_buf, JDIMENSION in_row_group_ctr, JSAMPARRAY output_buf)
{
    my_merged_ptr upsample = (my_merged_ptr)cinfo->upsample;
    register int y, cred, cgreen, cblue;
    int cb, cr;
    register JSAMPROW outptr0, outptr1;
    JSAMPROW inptr00, inptr01, inptr1, inptr2;
    JDIMENSION col;
    register JSAMPLE *range_limit = cinfo->sample_range_limit;
    int *Crrtab = upsample->Cr_r_tab;
    int *Cbbtab = upsample->Cb_b_tab;
    INT32 *Crgtab = upsample->Cr_g_tab;
    INT32 *Cbgtab = upsample->Cb_g_tab;

    inptr00 = input_buf[0][in_row_group_ctr * 2];
    inptr01 = input_buf[0][in_row_group_ctr * 2 + 1];
    inptr1 = input_buf[1][in_row_group_ctr];
    inptr2 = input_buf[2][in_row_group_ctr];
    outptr0 = output_buf[0];
    outptr1 = output_buf[1];
    for (col = cinfo->output_width >> 1; col > 0; col--) {
        cb = (int)*inptr1++;
        cr = (int)*inptr2++;
        cred = Crrtab[cr];
        cgreen = (int)((Cbgtab[cb] + Crgtab[cr]) >> SCALEBITS);
        cblue = Cbbtab[cb];
        y = (int)*inptr00++;
        outptr0[0] = range_limit[y + cred];
        outptr0[1] = range_limit[y + cgreen];
        outptr0[2] = range_limit[y + cblue];
        outptr0 += 3;
        y = (int)*inptr00++;
        outptr0[0] = range_limit[y + cred];
        outptr0[1] = range_limit[y + cgreen];
        outptr0[2] = range_limit[y + cblue];
        outptr0 += 3;
        y = (int)*inptr01++;
        outptr1[0] = range_limit[y + cred];
        outptr1[1] = range_limit[y + cgreen];
        outptr1[2] = range_limit[y + cblue];
        outptr1 += 3;
        y = (int)*inptr01++;
        outptr1[0] = range_limit[y + cred];
        outptr1[1] = range_limit[y + cgreen];
        outptr1[2] = range_limit[y + cblue];
        outptr1 += 3;
    }
    if (cinfo->output_width & 1) {
        cb = (int)*inptr1;
        cr = (int)*inptr2;
        cred = Crrtab[cr];
        cgreen = (int)((Cbgtab[cb] + Crgtab[cr]) >> SCALEBITS);
        cblue = Cbbtab[cb];
        y = (int)*inptr00;
        outptr0[0] = range_limit[y + cred];
        outptr0[1] = range_limit[y + cgreen];
        outptr0[2] = range_limit[y + cblue];
        y = (int)*inptr01;
        outptr1[0] = range_limit[y + cred];
        outptr1[1] = range_limit[y + cgreen];
        outptr1[2] = range_limit[y + cblue];
    }
}
