// logs.dll: IJG libjpeg 6a decompressor, part 3: jmemmgr.c, jquant1.c, jquant2.c.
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

// ---- jmemmgr.c

#define JPOOL_NUMPOOLS 2
#define MAX_ALLOC_CHUNK 1000000000L

typedef union small_pool_struct *small_pool_ptr;
typedef union small_pool_struct {
    struct {
        small_pool_ptr next;            // +0x00
        size_t bytes_used;              // +0x04
        size_t bytes_left;              // +0x08
    } hdr;
    double dummy;
} small_pool_hdr;

typedef union large_pool_struct *large_pool_ptr;
typedef union large_pool_struct {
    struct {
        large_pool_ptr next;            // +0x00
        size_t bytes_used;              // +0x04
        size_t bytes_left;              // +0x08
    } hdr;
    double dummy;
} large_pool_hdr;

typedef struct backing_store_struct *backing_store_ptr;
typedef struct backing_store_struct {
    void (*read_backing_store)(j_common_ptr cinfo, backing_store_ptr info, void *buffer_address,
        long file_offset, long byte_count);                     // +0x00
    void (*write_backing_store)(j_common_ptr cinfo, backing_store_ptr info, void *buffer_address,
        long file_offset, long byte_count);                     // +0x04
    void (*close_backing_store)(j_common_ptr cinfo, backing_store_ptr info); // +0x08
    FILE *temp_file;                                            // +0x0c
    char temp_name[64];                                         // +0x10
} backing_store_info;

typedef struct {
    struct jpeg_memory_mgr pub;                 // +0x00
    small_pool_ptr small_list[JPOOL_NUMPOOLS];  // +0x30
    large_pool_ptr large_list[JPOOL_NUMPOOLS];  // +0x38
    jvirt_sarray_ptr virt_sarray_list;          // +0x40
    jvirt_barray_ptr virt_barray_list;          // +0x44
    long total_space_allocated;                 // +0x48
    JDIMENSION last_rowsperchunk;               // +0x4c
} my_memory_mgr;
typedef my_memory_mgr *my_mem_ptr;

struct jvirt_sarray_control {
    JSAMPARRAY mem_buffer;          // +0x00
    JDIMENSION rows_in_array;       // +0x04
    JDIMENSION samplesperrow;       // +0x08
    JDIMENSION maxaccess;           // +0x0c
    JDIMENSION rows_in_mem;         // +0x10
    JDIMENSION rowsperchunk;        // +0x14
    JDIMENSION cur_start_row;       // +0x18
    JDIMENSION first_undef_row;     // +0x1c
    boolean pre_zero;               // +0x20
    boolean dirty;                  // +0x24
    boolean b_s_open;               // +0x28
    jvirt_sarray_ptr next;          // +0x2c
    backing_store_info b_s_info;    // +0x30
};

struct jvirt_barray_control {
    JBLOCKARRAY mem_buffer;         // +0x00
    JDIMENSION rows_in_array;       // +0x04
    JDIMENSION blocksperrow;        // +0x08
    JDIMENSION maxaccess;           // +0x0c
    JDIMENSION rows_in_mem;         // +0x10
    JDIMENSION rowsperchunk;        // +0x14
    JDIMENSION cur_start_row;       // +0x18
    JDIMENSION first_undef_row;     // +0x1c
    boolean pre_zero;               // +0x20
    boolean dirty;                  // +0x24
    boolean b_s_open;               // +0x28
    jvirt_barray_ptr next;          // +0x2c
    backing_store_info b_s_info;    // +0x30
};

extern const size_t g_10160724[JPOOL_NUMPOOLS];
extern const size_t g_1016072c[JPOOL_NUMPOOLS];
#define first_pool_slop g_10160724
#define extra_pool_slop g_1016072c
#define MIN_SLOP 50
#define MIN(a, b) ((a) < (b) ? (a) : (b))

static inline void out_of_memory(j_common_ptr cinfo, int which)
{
    ERREXIT1(cinfo, JERR_OUT_OF_MEMORY, which);
}

// FUNCTION: LOGS 0x10064b70
void *alloc_small(j_common_ptr cinfo, int pool_id, size_t sizeofobject)
{
    my_mem_ptr mem = (my_mem_ptr)cinfo->mem;
    small_pool_ptr hdr_ptr, prev_hdr_ptr;
    char *data_ptr;
    size_t odd_bytes, min_request, slop;

    if (sizeofobject > (size_t)(MAX_ALLOC_CHUNK - sizeof(small_pool_hdr)))
        out_of_memory(cinfo, 1);

    odd_bytes = sizeofobject % sizeof(double);
    if (odd_bytes > 0)
        sizeofobject += sizeof(double) - odd_bytes;

    if (pool_id < 0 || pool_id >= JPOOL_NUMPOOLS)
        ERREXIT1(cinfo, JERR_BAD_POOL_ID, pool_id);
    prev_hdr_ptr = NULL;
    hdr_ptr = mem->small_list[pool_id];
    while (hdr_ptr != NULL) {
        if (hdr_ptr->hdr.bytes_left >= sizeofobject)
            break;
        prev_hdr_ptr = hdr_ptr;
        hdr_ptr = hdr_ptr->hdr.next;
    }

    if (hdr_ptr == NULL) {
        min_request = sizeofobject + sizeof(small_pool_hdr);
        if (prev_hdr_ptr == NULL)
            slop = first_pool_slop[pool_id];
        else
            slop = extra_pool_slop[pool_id];
        if (slop > (size_t)(MAX_ALLOC_CHUNK - min_request))
            slop = (size_t)(MAX_ALLOC_CHUNK - min_request);
        for (;;) {
            hdr_ptr = (small_pool_ptr)malloc(min_request + slop);
            if (hdr_ptr != NULL)
                break;
            slop /= 2;
            if (slop < MIN_SLOP)
                out_of_memory(cinfo, 2);
        }
        mem->total_space_allocated += min_request + slop;
        hdr_ptr->hdr.next = NULL;
        hdr_ptr->hdr.bytes_used = 0;
        hdr_ptr->hdr.bytes_left = sizeofobject + slop;
        if (prev_hdr_ptr == NULL)
            mem->small_list[pool_id] = hdr_ptr;
        else
            prev_hdr_ptr->hdr.next = hdr_ptr;
    }

    data_ptr = (char *)(hdr_ptr + 1);
    data_ptr += hdr_ptr->hdr.bytes_used;
    hdr_ptr->hdr.bytes_used += sizeofobject;
    hdr_ptr->hdr.bytes_left -= sizeofobject;

    return (void *)data_ptr;
}

// FUNCTION: LOGS 0x10064cc0
void *alloc_large(j_common_ptr cinfo, int pool_id, size_t sizeofobject)
{
    my_mem_ptr mem = (my_mem_ptr)cinfo->mem;
    large_pool_ptr hdr_ptr;
    size_t odd_bytes;

    if (sizeofobject > (size_t)(MAX_ALLOC_CHUNK - sizeof(large_pool_hdr)))
        out_of_memory(cinfo, 3);

    odd_bytes = sizeofobject % sizeof(double);
    if (odd_bytes > 0)
        sizeofobject += sizeof(double) - odd_bytes;

    if (pool_id < 0 || pool_id >= JPOOL_NUMPOOLS)
        ERREXIT1(cinfo, JERR_BAD_POOL_ID, pool_id);

    hdr_ptr = (large_pool_ptr)malloc(sizeofobject + sizeof(large_pool_hdr));
    if (hdr_ptr == NULL)
        out_of_memory(cinfo, 4);
    mem->total_space_allocated += sizeofobject + sizeof(large_pool_hdr);

    hdr_ptr->hdr.next = mem->large_list[pool_id];
    hdr_ptr->hdr.bytes_used = sizeofobject;
    hdr_ptr->hdr.bytes_left = 0;
    mem->large_list[pool_id] = hdr_ptr;

    return (void *)(hdr_ptr + 1);
}

// FUNCTION: LOGS 0x10064d80
JSAMPARRAY alloc_sarray(j_common_ptr cinfo, int pool_id, JDIMENSION samplesperrow, JDIMENSION numrows)
{
    my_mem_ptr mem = (my_mem_ptr)cinfo->mem;
    JSAMPARRAY result;
    JSAMPROW workspace;
    JDIMENSION rowsperchunk, currow, i;
    long ltemp;

    ltemp = ((long)(MAX_ALLOC_CHUNK - sizeof(large_pool_hdr))) / ((long)samplesperrow * sizeof(JSAMPLE));
    if (ltemp <= 0)
        ERREXIT(cinfo, JERR_WIDTH_OVERFLOW);
    if (ltemp < (long)numrows)
        rowsperchunk = (JDIMENSION)ltemp;
    else
        rowsperchunk = numrows;
    mem->last_rowsperchunk = rowsperchunk;

    result = (JSAMPARRAY)alloc_small(cinfo, pool_id, (size_t)(numrows * sizeof(JSAMPROW)));

    currow = 0;
    while (currow < numrows) {
        rowsperchunk = MIN(rowsperchunk, numrows - currow);
        workspace = (JSAMPROW)alloc_large(cinfo, pool_id,
            (size_t)((size_t)rowsperchunk * (size_t)samplesperrow * sizeof(JSAMPLE)));
        for (i = rowsperchunk; i > 0; i--) {
            result[currow++] = workspace;
            workspace += samplesperrow;
        }
    }

    return result;
}

// FUNCTION: LOGS 0x10064e30
JBLOCKARRAY alloc_barray(j_common_ptr cinfo, int pool_id, JDIMENSION blocksperrow, JDIMENSION numrows)
{
    my_mem_ptr mem = (my_mem_ptr)cinfo->mem;
    JBLOCKARRAY result;
    JBLOCKROW workspace;
    JDIMENSION rowsperchunk, currow, i;
    long ltemp;

    ltemp = ((long)(MAX_ALLOC_CHUNK - sizeof(large_pool_hdr))) / ((long)blocksperrow * sizeof(JBLOCK));
    if (ltemp <= 0)
        ERREXIT(cinfo, JERR_WIDTH_OVERFLOW);
    if (ltemp < (long)numrows)
        rowsperchunk = (JDIMENSION)ltemp;
    else
        rowsperchunk = numrows;
    mem->last_rowsperchunk = rowsperchunk;

    result = (JBLOCKARRAY)alloc_small(cinfo, pool_id, (size_t)(numrows * sizeof(JBLOCKROW)));

    currow = 0;
    while (currow < numrows) {
        rowsperchunk = MIN(rowsperchunk, numrows - currow);
        workspace = (JBLOCKROW)alloc_large(cinfo, pool_id,
            (size_t)((size_t)rowsperchunk * (size_t)blocksperrow * sizeof(JBLOCK)));
        for (i = rowsperchunk; i > 0; i--) {
            result[currow++] = workspace;
            workspace += blocksperrow;
        }
    }

    return result;
}

// FUNCTION: LOGS 0x10064ee0
jvirt_sarray_ptr request_virt_sarray(j_common_ptr cinfo, int pool_id, boolean pre_zero,
    JDIMENSION samplesperrow, JDIMENSION numrows, JDIMENSION maxaccess)
{
    my_mem_ptr mem = (my_mem_ptr)cinfo->mem;
    jvirt_sarray_ptr result;

    if (pool_id != JPOOL_IMAGE)
        ERREXIT1(cinfo, JERR_BAD_POOL_ID, pool_id);

    result = (jvirt_sarray_ptr)alloc_small(cinfo, pool_id, sizeof(struct jvirt_sarray_control));

    result->mem_buffer = NULL;
    result->rows_in_array = numrows;
    result->samplesperrow = samplesperrow;
    result->maxaccess = maxaccess;
    result->pre_zero = pre_zero;
    result->b_s_open = FALSE;
    result->next = mem->virt_sarray_list;
    mem->virt_sarray_list = result;

    return result;
}

// FUNCTION: LOGS 0x10064f50
jvirt_barray_ptr request_virt_barray(j_common_ptr cinfo, int pool_id, boolean pre_zero,
    JDIMENSION blocksperrow, JDIMENSION numrows, JDIMENSION maxaccess)
{
    my_mem_ptr mem = (my_mem_ptr)cinfo->mem;
    jvirt_barray_ptr result;

    if (pool_id != JPOOL_IMAGE)
        ERREXIT1(cinfo, JERR_BAD_POOL_ID, pool_id);

    result = (jvirt_barray_ptr)alloc_small(cinfo, pool_id, sizeof(struct jvirt_barray_control));

    result->mem_buffer = NULL;
    result->rows_in_array = numrows;
    result->blocksperrow = blocksperrow;
    result->maxaccess = maxaccess;
    result->pre_zero = pre_zero;
    result->b_s_open = FALSE;
    result->next = mem->virt_barray_list;
    mem->virt_barray_list = result;

    return result;
}

// FUNCTION: LOGS 0x10064fc0
void realize_virt_arrays(j_common_ptr cinfo)
{
    my_mem_ptr mem = (my_mem_ptr)cinfo->mem;
    long space_per_minheight, maximum_space, avail_mem;
    long minheights, max_minheights;
    jvirt_sarray_ptr sptr;
    jvirt_barray_ptr bptr;

    space_per_minheight = 0;
    maximum_space = 0;
    for (sptr = mem->virt_sarray_list; sptr != NULL; sptr = sptr->next) {
        if (sptr->mem_buffer == NULL) {
            space_per_minheight += (long)sptr->maxaccess * (long)sptr->samplesperrow * sizeof(JSAMPLE);
            maximum_space += (long)sptr->rows_in_array * (long)sptr->samplesperrow * sizeof(JSAMPLE);
        }
    }
    for (bptr = mem->virt_barray_list; bptr != NULL; bptr = bptr->next) {
        if (bptr->mem_buffer == NULL) {
            space_per_minheight += (long)bptr->maxaccess * (long)bptr->blocksperrow * sizeof(JBLOCK);
            maximum_space += (long)bptr->rows_in_array * (long)bptr->blocksperrow * sizeof(JBLOCK);
        }
    }

    if (space_per_minheight <= 0)
        return;

    avail_mem = mem->pub.max_memory_to_use - mem->total_space_allocated;

    if (avail_mem >= maximum_space)
        max_minheights = 1000000000L;
    else {
        max_minheights = avail_mem / space_per_minheight;
        if (max_minheights <= 0)
            max_minheights = 1;
    }

    for (sptr = mem->virt_sarray_list; sptr != NULL; sptr = sptr->next) {
        if (sptr->mem_buffer == NULL) {
            minheights = ((long)sptr->rows_in_array - 1L) / sptr->maxaccess + 1L;
            if (minheights <= max_minheights) {
                sptr->rows_in_mem = sptr->rows_in_array;
            } else {
                sptr->rows_in_mem = (JDIMENSION)(max_minheights * sptr->maxaccess);
                sptr->b_s_open = TRUE;
            }
            sptr->mem_buffer = alloc_sarray(cinfo, JPOOL_IMAGE, sptr->samplesperrow, sptr->rows_in_mem);
            sptr->rowsperchunk = mem->last_rowsperchunk;
            sptr->cur_start_row = 0;
            sptr->first_undef_row = 0;
            sptr->dirty = FALSE;
        }
    }

    for (bptr = mem->virt_barray_list; bptr != NULL; bptr = bptr->next) {
        if (bptr->mem_buffer == NULL) {
            minheights = ((long)bptr->rows_in_array - 1L) / bptr->maxaccess + 1L;
            if (minheights <= max_minheights) {
                bptr->rows_in_mem = bptr->rows_in_array;
            } else {
                bptr->rows_in_mem = (JDIMENSION)(max_minheights * bptr->maxaccess);
                bptr->b_s_open = TRUE;
            }
            bptr->mem_buffer = alloc_barray(cinfo, JPOOL_IMAGE, bptr->blocksperrow, bptr->rows_in_mem);
            bptr->rowsperchunk = mem->last_rowsperchunk;
            bptr->cur_start_row = 0;
            bptr->first_undef_row = 0;
            bptr->dirty = FALSE;
        }
    }
}

void do_sarray_io(j_common_ptr cinfo, jvirt_sarray_ptr ptr, boolean writing);
void do_barray_io(j_common_ptr cinfo, jvirt_barray_ptr ptr, boolean writing);

// FUNCTION: LOGS 0x10065110
JSAMPARRAY access_virt_sarray(j_common_ptr cinfo, jvirt_sarray_ptr ptr, JDIMENSION start_row,
    JDIMENSION num_rows, boolean writable)
{
    JDIMENSION end_row = start_row + num_rows;
    JDIMENSION undef_row;

    if (end_row > ptr->rows_in_array || num_rows > ptr->maxaccess || ptr->mem_buffer == NULL)
        ERREXIT(cinfo, JERR_BAD_VIRTUAL_ACCESS);

    if (start_row < ptr->cur_start_row || end_row > ptr->cur_start_row + ptr->rows_in_mem) {
        if (!ptr->b_s_open)
            ERREXIT(cinfo, JERR_VIRTUAL_BUG);
        if (ptr->dirty) {
            do_sarray_io(cinfo, ptr, TRUE);
            ptr->dirty = FALSE;
        }
        if (start_row > ptr->cur_start_row) {
            ptr->cur_start_row = start_row;
        } else {
            long ltemp;

            ltemp = (long)end_row - (long)ptr->rows_in_mem;
            if (ltemp < 0)
                ltemp = 0;
            ptr->cur_start_row = (JDIMENSION)ltemp;
        }
        do_sarray_io(cinfo, ptr, FALSE);
    }

    if (ptr->first_undef_row < end_row) {
        if (ptr->first_undef_row < start_row) {
            if (writable)
                ERREXIT(cinfo, JERR_BAD_VIRTUAL_ACCESS);
            undef_row = start_row;
        } else {
            undef_row = ptr->first_undef_row;
        }
        if (writable)
            ptr->first_undef_row = end_row;
        if (ptr->pre_zero) {
            size_t bytesperrow = (size_t)ptr->samplesperrow * sizeof(JSAMPLE);
            undef_row -= ptr->cur_start_row;
            end_row -= ptr->cur_start_row;
            while (undef_row < end_row) {
                memset(ptr->mem_buffer[undef_row], 0, bytesperrow);
                undef_row++;
            }
        } else {
            if (!writable)
                ERREXIT(cinfo, JERR_BAD_VIRTUAL_ACCESS);
        }
    }
    if (writable)
        ptr->dirty = TRUE;
    return ptr->mem_buffer + (start_row - ptr->cur_start_row);
}

// FUNCTION: LOGS 0x10065270
void do_sarray_io(j_common_ptr cinfo, jvirt_sarray_ptr ptr, boolean writing)
{
    long bytesperrow, file_offset, byte_count, rows, thisrow, i;

    bytesperrow = (long)ptr->samplesperrow * sizeof(JSAMPLE);
    file_offset = ptr->cur_start_row * bytesperrow;
    for (i = 0; i < (long)ptr->rows_in_mem; i += ptr->rowsperchunk) {
        rows = MIN((long)ptr->rowsperchunk, (long)ptr->rows_in_mem - i);
        thisrow = (long)ptr->cur_start_row + i;
        rows = MIN(rows, (long)ptr->first_undef_row - thisrow);
        rows = MIN(rows, (long)ptr->rows_in_array - thisrow);
        if (rows <= 0)
            break;
        byte_count = rows * bytesperrow;
        if (writing)
            (*ptr->b_s_info.write_backing_store)(cinfo, &ptr->b_s_info, (void *)ptr->mem_buffer[i], file_offset, byte_count);
        else
            (*ptr->b_s_info.read_backing_store)(cinfo, &ptr->b_s_info, (void *)ptr->mem_buffer[i], file_offset, byte_count);
        file_offset += byte_count;
    }
}

// FUNCTION: LOGS 0x10065310
JBLOCKARRAY access_virt_barray(j_common_ptr cinfo, jvirt_barray_ptr ptr, JDIMENSION start_row,
    JDIMENSION num_rows, boolean writable)
{
    JDIMENSION end_row = start_row + num_rows;
    JDIMENSION undef_row;

    if (end_row > ptr->rows_in_array || num_rows > ptr->maxaccess || ptr->mem_buffer == NULL)
        ERREXIT(cinfo, JERR_BAD_VIRTUAL_ACCESS);

    if (start_row < ptr->cur_start_row || end_row > ptr->cur_start_row + ptr->rows_in_mem) {
        if (!ptr->b_s_open)
            ERREXIT(cinfo, JERR_VIRTUAL_BUG);
        if (ptr->dirty) {
            do_barray_io(cinfo, ptr, TRUE);
            ptr->dirty = FALSE;
        }
        if (start_row > ptr->cur_start_row) {
            ptr->cur_start_row = start_row;
        } else {
            long ltemp;

            ltemp = (long)end_row - (long)ptr->rows_in_mem;
            if (ltemp < 0)
                ltemp = 0;
            ptr->cur_start_row = (JDIMENSION)ltemp;
        }
        do_barray_io(cinfo, ptr, FALSE);
    }

    if (ptr->first_undef_row < end_row) {
        if (ptr->first_undef_row < start_row) {
            if (writable)
                ERREXIT(cinfo, JERR_BAD_VIRTUAL_ACCESS);
            undef_row = start_row;
        } else {
            undef_row = ptr->first_undef_row;
        }
        if (writable)
            ptr->first_undef_row = end_row;
        if (ptr->pre_zero) {
            size_t bytesperrow = (size_t)ptr->blocksperrow * sizeof(JBLOCK);
            undef_row -= ptr->cur_start_row;
            end_row -= ptr->cur_start_row;
            while (undef_row < end_row) {
                memset(ptr->mem_buffer[undef_row], 0, bytesperrow);
                undef_row++;
            }
        } else {
            if (!writable)
                ERREXIT(cinfo, JERR_BAD_VIRTUAL_ACCESS);
        }
    }
    if (writable)
        ptr->dirty = TRUE;
    return ptr->mem_buffer + (start_row - ptr->cur_start_row);
}

// FUNCTION: LOGS 0x10065470
void do_barray_io(j_common_ptr cinfo, jvirt_barray_ptr ptr, boolean writing)
{
    long bytesperrow, file_offset, byte_count, rows, thisrow, i;

    bytesperrow = (long)ptr->blocksperrow * sizeof(JBLOCK);
    file_offset = ptr->cur_start_row * bytesperrow;
    for (i = 0; i < (long)ptr->rows_in_mem; i += ptr->rowsperchunk) {
        rows = MIN((long)ptr->rowsperchunk, (long)ptr->rows_in_mem - i);
        thisrow = (long)ptr->cur_start_row + i;
        rows = MIN(rows, (long)ptr->first_undef_row - thisrow);
        rows = MIN(rows, (long)ptr->rows_in_array - thisrow);
        if (rows <= 0)
            break;
        byte_count = rows * bytesperrow;
        if (writing)
            (*ptr->b_s_info.write_backing_store)(cinfo, &ptr->b_s_info, (void *)ptr->mem_buffer[i], file_offset, byte_count);
        else
            (*ptr->b_s_info.read_backing_store)(cinfo, &ptr->b_s_info, (void *)ptr->mem_buffer[i], file_offset, byte_count);
        file_offset += byte_count;
    }
}

// FUNCTION: LOGS 0x10065510
void free_pool(j_common_ptr cinfo, int pool_id)
{
    my_mem_ptr mem = (my_mem_ptr)cinfo->mem;
    small_pool_ptr shdr_ptr;
    large_pool_ptr lhdr_ptr;
    size_t space_freed;

    if (pool_id < 0 || pool_id >= JPOOL_NUMPOOLS)
        ERREXIT1(cinfo, JERR_BAD_POOL_ID, pool_id);

    if (pool_id == JPOOL_IMAGE) {
        jvirt_sarray_ptr sptr;
        jvirt_barray_ptr bptr;

        for (sptr = mem->virt_sarray_list; sptr != NULL; sptr = sptr->next) {
            if (sptr->b_s_open) {
                sptr->b_s_open = FALSE;
                (*sptr->b_s_info.close_backing_store)(cinfo, &sptr->b_s_info);
            }
        }
        mem->virt_sarray_list = NULL;
        for (bptr = mem->virt_barray_list; bptr != NULL; bptr = bptr->next) {
            if (bptr->b_s_open) {
                bptr->b_s_open = FALSE;
                (*bptr->b_s_info.close_backing_store)(cinfo, &bptr->b_s_info);
            }
        }
        mem->virt_barray_list = NULL;
    }

    lhdr_ptr = mem->large_list[pool_id];
    mem->large_list[pool_id] = NULL;

    while (lhdr_ptr != NULL) {
        large_pool_ptr next_lhdr_ptr = lhdr_ptr->hdr.next;
        space_freed = lhdr_ptr->hdr.bytes_used + lhdr_ptr->hdr.bytes_left + sizeof(large_pool_hdr);
        free(lhdr_ptr);
        mem->total_space_allocated -= space_freed;
        lhdr_ptr = next_lhdr_ptr;
    }

    shdr_ptr = mem->small_list[pool_id];
    mem->small_list[pool_id] = NULL;

    while (shdr_ptr != NULL) {
        small_pool_ptr next_shdr_ptr = shdr_ptr->hdr.next;
        space_freed = shdr_ptr->hdr.bytes_used + shdr_ptr->hdr.bytes_left + sizeof(small_pool_hdr);
        free(shdr_ptr);
        mem->total_space_allocated -= space_freed;
        shdr_ptr = next_shdr_ptr;
    }
}

// FUNCTION: LOGS 0x10065600
void self_destruct(j_common_ptr cinfo)
{
    int pool;

    for (pool = JPOOL_NUMPOOLS - 1; pool >= JPOOL_PERMANENT; pool--) {
        free_pool(cinfo, pool);
    }

    free(cinfo->mem);
    cinfo->mem = NULL;
}

// ---- jquant1.c

#define ODITHER_SIZE 16
#define ODITHER_CELLS (ODITHER_SIZE * ODITHER_SIZE)
#define ODITHER_MASK (ODITHER_SIZE - 1)
typedef int ODITHER_MATRIX[ODITHER_SIZE][ODITHER_SIZE];
typedef int (*ODITHER_MATRIX_PTR)[ODITHER_SIZE];

extern const UINT8 g_10160734[ODITHER_SIZE][ODITHER_SIZE];
extern const int g_10160834[3];
#define base_dither_matrix g_10160734
#define RGB_order g_10160834

typedef INT16 FSERROR;
typedef int LOCFSERROR;
typedef FSERROR *FSERRPTR;

#define MAX_Q_COMPS 4

typedef struct {
    struct jpeg_color_quantizer pub;        // +0x00
    JSAMPARRAY sv_colormap;                 // +0x10
    int sv_actual;                          // +0x14
    JSAMPARRAY colorindex;                  // +0x18
    boolean is_padded;                      // +0x1c
    int Ncolors[MAX_Q_COMPS];               // +0x20
    int row_index;                          // +0x30
    ODITHER_MATRIX_PTR odither[MAX_Q_COMPS]; // +0x34
    FSERRPTR fserrors[MAX_Q_COMPS];         // +0x44
    boolean on_odd_row;                     // +0x54
} my_cquantizer;
typedef my_cquantizer *my_cquantize_ptr;

int select_ncolors(j_decompress_ptr cinfo, int Ncolors[]);
void create_colorindex(j_decompress_ptr cinfo);
void start_pass_1_quant(j_decompress_ptr cinfo, boolean is_pre_scan);
void color_quantize(j_decompress_ptr cinfo, JSAMPARRAY input_buf, JSAMPARRAY output_buf, int num_rows);
void color_quantize3(j_decompress_ptr cinfo, JSAMPARRAY input_buf, JSAMPARRAY output_buf, int num_rows);
void quantize_ord_dither(j_decompress_ptr cinfo, JSAMPARRAY input_buf, JSAMPARRAY output_buf, int num_rows);
void quantize3_ord_dither(j_decompress_ptr cinfo, JSAMPARRAY input_buf, JSAMPARRAY output_buf, int num_rows);
void quantize_fs_dither(j_decompress_ptr cinfo, JSAMPARRAY input_buf, JSAMPARRAY output_buf, int num_rows);
void finish_pass_1_quant(j_decompress_ptr cinfo); // 0x1005cda0
void new_color_map_1_quant(j_decompress_ptr cinfo);

static inline int output_value(j_decompress_ptr cinfo, int ci, int j, int maxj)
{
    return (int)(((INT32)j * MAXJSAMPLE + maxj / 2) / maxj);
}

static inline int largest_input_value(j_decompress_ptr cinfo, int ci, int j, int maxj)
{
    return (int)(((INT32)(2 * j + 1) * MAXJSAMPLE + maxj) / (2 * maxj));
}

static inline void create_colormap(j_decompress_ptr cinfo)
{
    my_cquantize_ptr cquantize = (my_cquantize_ptr)cinfo->cquantize;
    JSAMPARRAY colormap;
    int total_colors;
    int i, j, k, nci, blksize, blkdist, ptr, val;

    total_colors = select_ncolors(cinfo, cquantize->Ncolors);

    if (cinfo->out_color_components == 3) {
        TRACEMS4(cinfo, 1, JTRC_QUANT_3_NCOLORS, total_colors, cquantize->Ncolors[0],
            cquantize->Ncolors[1], cquantize->Ncolors[2]);
    } else
        TRACEMS1(cinfo, 1, JTRC_QUANT_NCOLORS, total_colors);

    colormap = (*cinfo->mem->alloc_sarray)(cinfo, JPOOL_IMAGE, (JDIMENSION)total_colors,
        (JDIMENSION)cinfo->out_color_components);

    blkdist = total_colors;

    for (i = 0; i < cinfo->out_color_components; i++) {
        nci = cquantize->Ncolors[i];
        blksize = blkdist / nci;
        for (j = 0; j < nci; j++) {
            val = output_value(cinfo, i, j, nci - 1);
            for (ptr = j * blksize; ptr < total_colors; ptr += blkdist) {
                for (k = 0; k < blksize; k++)
                    colormap[i][ptr + k] = (JSAMPLE)val;
            }
        }
        blkdist = blksize;
    }

    cquantize->sv_colormap = colormap;
    cquantize->sv_actual = total_colors;
}

static inline ODITHER_MATRIX_PTR make_odither_array(j_decompress_ptr cinfo, int ncolors)
{
    ODITHER_MATRIX_PTR odither;
    int j, k;
    INT32 num, den;

    odither = (ODITHER_MATRIX_PTR)(*cinfo->mem->alloc_small)(cinfo, JPOOL_IMAGE, sizeof(ODITHER_MATRIX));
    den = 2 * ODITHER_CELLS * ((INT32)(ncolors - 1));
    for (j = 0; j < ODITHER_SIZE; j++) {
        for (k = 0; k < ODITHER_SIZE; k++) {
            num = ((INT32)(ODITHER_CELLS - 1 - 2 * ((int)base_dither_matrix[j][k]))) * MAXJSAMPLE;
            odither[j][k] = (int)(num / den);
        }
    }
    return odither;
}

static inline void create_odither_tables(j_decompress_ptr cinfo)
{
    my_cquantize_ptr cquantize = (my_cquantize_ptr)cinfo->cquantize;
    ODITHER_MATRIX_PTR odither;
    int i, j, nci;

    for (i = 0; i < cinfo->out_color_components; i++) {
        nci = cquantize->Ncolors[i];
        odither = NULL;
        for (j = 0; j < i; j++) {
            if (nci == cquantize->Ncolors[j]) {
                odither = cquantize->odither[j];
                break;
            }
        }
        if (odither == NULL)
            odither = make_odither_array(cinfo, nci);
        cquantize->odither[i] = odither;
    }
}

static inline void alloc_fs_workspace(j_decompress_ptr cinfo)
{
    my_cquantize_ptr cquantize = (my_cquantize_ptr)cinfo->cquantize;
    size_t arraysize;
    int i;

    arraysize = (size_t)((cinfo->output_width + 2) * sizeof(FSERROR));
    for (i = 0; i < cinfo->out_color_components; i++) {
        cquantize->fserrors[i] = (FSERRPTR)(*cinfo->mem->alloc_large)(cinfo, JPOOL_IMAGE, arraysize);
    }
}

// FUNCTION: LOGS 0x10065630
void jinit_1pass_quantizer(j_decompress_ptr cinfo)
{
    my_cquantize_ptr cquantize;

    cquantize = (my_cquantize_ptr)(*cinfo->mem->alloc_small)(cinfo, JPOOL_IMAGE, sizeof(my_cquantizer));
    cinfo->cquantize = (struct jpeg_color_quantizer *)cquantize;
    cquantize->pub.start_pass = start_pass_1_quant;
    cquantize->pub.finish_pass = finish_pass_1_quant;
    cquantize->pub.new_color_map = new_color_map_1_quant;
    cquantize->fserrors[0] = NULL;
    cquantize->odither[0] = NULL;

    if (cinfo->out_color_components > MAX_Q_COMPS)
        ERREXIT1(cinfo, JERR_QUANT_COMPONENTS, MAX_Q_COMPS);
    if (cinfo->desired_number_of_colors > (MAXJSAMPLE + 1))
        ERREXIT1(cinfo, JERR_QUANT_MANY_COLORS, MAXJSAMPLE + 1);

    create_colormap(cinfo);
    create_colorindex(cinfo);

    if (cinfo->dither_mode == JDITHER_FS)
        alloc_fs_workspace(cinfo);
}

// FUNCTION: LOGS 0x10065870
int select_ncolors(j_decompress_ptr cinfo, int Ncolors[])
{
    int nc = cinfo->out_color_components;
    int max_colors = cinfo->desired_number_of_colors;
    int total_colors, iroot, i, j;
    boolean changed;
    long temp;

    iroot = 1;
    do {
        iroot++;
        temp = iroot;
        for (i = 1; i < nc; i++)
            temp *= iroot;
    } while (temp <= (long)max_colors);
    iroot--;

    if (iroot < 2)
        ERREXIT1(cinfo, JERR_QUANT_FEW_COLORS, (int)temp);

    total_colors = 1;
    for (i = 0; i < nc; i++) {
        Ncolors[i] = iroot;
        total_colors *= iroot;
    }
    do {
        changed = FALSE;
        for (i = 0; i < nc; i++) {
            j = (cinfo->out_color_space == JCS_RGB ? RGB_order[i] : i);
            temp = total_colors / Ncolors[j];
            temp *= Ncolors[j] + 1;
            if (temp > (long)max_colors)
                break;
            Ncolors[j]++;
            total_colors = (int)temp;
            changed = TRUE;
        }
    } while (changed);

    return total_colors;
}

// FUNCTION: LOGS 0x10065960
void create_colorindex(j_decompress_ptr cinfo)
{
    my_cquantize_ptr cquantize = (my_cquantize_ptr)cinfo->cquantize;
    JSAMPROW indexptr;
    int i, j, k, nci, blksize, val, pad;

    if (cinfo->dither_mode == JDITHER_ORDERED) {
        pad = MAXJSAMPLE * 2;
        cquantize->is_padded = TRUE;
    } else {
        pad = 0;
        cquantize->is_padded = FALSE;
    }

    cquantize->colorindex = (*cinfo->mem->alloc_sarray)(cinfo, JPOOL_IMAGE, (JDIMENSION)(MAXJSAMPLE + 1 + pad),
        (JDIMENSION)cinfo->out_color_components);

    blksize = cquantize->sv_actual;

    for (i = 0; i < cinfo->out_color_components; i++) {
        nci = cquantize->Ncolors[i];
        blksize = blksize / nci;

        if (pad)
            cquantize->colorindex[i] += MAXJSAMPLE;

        indexptr = cquantize->colorindex[i];
        val = 0;
        k = largest_input_value(cinfo, i, 0, nci - 1);
        for (j = 0; j <= MAXJSAMPLE; j++) {
            while (j > k)
                k = largest_input_value(cinfo, i, ++val, nci - 1);
            indexptr[j] = (JSAMPLE)(val * blksize);
        }
        if (pad)
            for (j = 1; j <= MAXJSAMPLE; j++) {
                indexptr[-j] = indexptr[0];
                indexptr[MAXJSAMPLE + j] = indexptr[MAXJSAMPLE];
            }
    }
}

// STUB: LOGS 0x10065ab0 complete, the zero register is not shared with the index of the inlined alloc_fs_workspace loop
void start_pass_1_quant(j_decompress_ptr cinfo, boolean is_pre_scan)
{
    my_cquantize_ptr cquantize = (my_cquantize_ptr)cinfo->cquantize;
    size_t arraysize;
    int i;

    cinfo->colormap = cquantize->sv_colormap;
    cinfo->actual_number_of_colors = cquantize->sv_actual;

    switch (cinfo->dither_mode) {
    case JDITHER_NONE:
        if (cinfo->out_color_components == 3)
            cquantize->pub.color_quantize = color_quantize3;
        else
            cquantize->pub.color_quantize = color_quantize;
        break;
    case JDITHER_ORDERED:
        if (cinfo->out_color_components == 3)
            cquantize->pub.color_quantize = quantize3_ord_dither;
        else
            cquantize->pub.color_quantize = quantize_ord_dither;
        cquantize->row_index = 0;
        if (!cquantize->is_padded)
            create_colorindex(cinfo);
        if (cquantize->odither[0] == NULL)
            create_odither_tables(cinfo);
        break;
    case JDITHER_FS:
        cquantize->pub.color_quantize = quantize_fs_dither;
        cquantize->on_odd_row = FALSE;
        if (cquantize->fserrors[0] == NULL)
            alloc_fs_workspace(cinfo);
        arraysize = (size_t)((cinfo->output_width + 2) * sizeof(FSERROR));
        for (i = 0; i < cinfo->out_color_components; i++)
            memset(cquantize->fserrors[i], 0, arraysize);
        break;
    default:
        ERREXIT(cinfo, JERR_NOT_COMPILED);
        break;
    }
}

// FUNCTION: LOGS 0x10065cc0
void color_quantize(j_decompress_ptr cinfo, JSAMPARRAY input_buf, JSAMPARRAY output_buf, int num_rows)
{
    my_cquantize_ptr cquantize = (my_cquantize_ptr)cinfo->cquantize;
    JSAMPARRAY colorindex = cquantize->colorindex;
    register int pixcode, ci;
    register JSAMPROW ptrin, ptrout;
    int row;
    JDIMENSION col;
    JDIMENSION width = cinfo->output_width;
    register int nc = cinfo->out_color_components;

    for (row = 0; row < num_rows; row++) {
        ptrin = input_buf[row];
        ptrout = output_buf[row];
        for (col = width; col > 0; col--) {
            pixcode = 0;
            for (ci = 0; ci < nc; ci++) {
                pixcode += (int)colorindex[ci][(int)*ptrin++];
            }
            *ptrout++ = (JSAMPLE)pixcode;
        }
    }
}

// FUNCTION: LOGS 0x10065d80
void color_quantize3(j_decompress_ptr cinfo, JSAMPARRAY input_buf, JSAMPARRAY output_buf, int num_rows)
{
    my_cquantize_ptr cquantize = (my_cquantize_ptr)cinfo->cquantize;
    register int pixcode;
    register JSAMPROW ptrin, ptrout;
    JSAMPROW colorindex0 = cquantize->colorindex[0];
    JSAMPROW colorindex1 = cquantize->colorindex[1];
    JSAMPROW colorindex2 = cquantize->colorindex[2];
    int row;
    JDIMENSION col;
    JDIMENSION width = cinfo->output_width;

    for (row = 0; row < num_rows; row++) {
        ptrin = input_buf[row];
        ptrout = output_buf[row];
        for (col = width; col > 0; col--) {
            pixcode = (int)colorindex0[(int)*ptrin++];
            pixcode += (int)colorindex1[(int)*ptrin++];
            pixcode += (int)colorindex2[(int)*ptrin++];
            *ptrout++ = (JSAMPLE)pixcode;
        }
    }
}

// FUNCTION: LOGS 0x10065e40
void quantize_ord_dither(j_decompress_ptr cinfo, JSAMPARRAY input_buf, JSAMPARRAY output_buf, int num_rows)
{
    my_cquantize_ptr cquantize = (my_cquantize_ptr)cinfo->cquantize;
    register JSAMPROW input_ptr;
    register JSAMPROW output_ptr;
    JSAMPROW colorindex_ci;
    int *dither;
    int row_index, col_index;
    int nc = cinfo->out_color_components;
    int ci;
    int row;
    JDIMENSION col;
    JDIMENSION width = cinfo->output_width;

    for (row = 0; row < num_rows; row++) {
        memset(output_buf[row], 0, (size_t)(width * sizeof(JSAMPLE)));
        row_index = cquantize->row_index;
        for (ci = 0; ci < nc; ci++) {
            input_ptr = input_buf[row] + ci;
            output_ptr = output_buf[row];
            colorindex_ci = cquantize->colorindex[ci];
            dither = cquantize->odither[ci][row_index];
            col_index = 0;

            for (col = width; col > 0; col--) {
                *output_ptr += colorindex_ci[(int)*input_ptr + dither[col_index]];
                input_ptr += nc;
                output_ptr++;
                col_index = (col_index + 1) & ODITHER_MASK;
            }
        }
        row_index = (row_index + 1) & ODITHER_MASK;
        cquantize->row_index = row_index;
    }
}

// FUNCTION: LOGS 0x10065f60
void quantize3_ord_dither(j_decompress_ptr cinfo, JSAMPARRAY input_buf, JSAMPARRAY output_buf, int num_rows)
{
    my_cquantize_ptr cquantize = (my_cquantize_ptr)cinfo->cquantize;
    register int pixcode;
    register JSAMPROW input_ptr;
    register JSAMPROW output_ptr;
    JSAMPROW colorindex0 = cquantize->colorindex[0];
    JSAMPROW colorindex1 = cquantize->colorindex[1];
    JSAMPROW colorindex2 = cquantize->colorindex[2];
    int *dither0;
    int *dither1;
    int *dither2;
    int row_index, col_index;
    int row;
    JDIMENSION col;
    JDIMENSION width = cinfo->output_width;

    for (row = 0; row < num_rows; row++) {
        row_index = cquantize->row_index;
        input_ptr = input_buf[row];
        output_ptr = output_buf[row];
        dither0 = cquantize->odither[0][row_index];
        dither1 = cquantize->odither[1][row_index];
        dither2 = cquantize->odither[2][row_index];
        col_index = 0;

        for (col = width; col > 0; col--) {
            pixcode = (int)colorindex0[(int)*input_ptr++ + dither0[col_index]];
            pixcode += (int)colorindex1[(int)*input_ptr++ + dither1[col_index]];
            pixcode += (int)colorindex2[(int)*input_ptr++ + dither2[col_index]];
            *output_ptr++ = (JSAMPLE)pixcode;
            col_index = (col_index + 1) & ODITHER_MASK;
        }
        row_index = (row_index + 1) & ODITHER_MASK;
        cquantize->row_index = row_index;
    }
}

// FUNCTION: LOGS 0x10066090
void quantize_fs_dither(j_decompress_ptr cinfo, JSAMPARRAY input_buf, JSAMPARRAY output_buf, int num_rows)
{
    my_cquantize_ptr cquantize = (my_cquantize_ptr)cinfo->cquantize;
    register LOCFSERROR cur;
    LOCFSERROR belowerr;
    LOCFSERROR bpreverr;
    LOCFSERROR bnexterr;
    LOCFSERROR delta;
    register FSERRPTR errorptr;
    register JSAMPROW input_ptr;
    register JSAMPROW output_ptr;
    JSAMPROW colorindex_ci;
    JSAMPROW colormap_ci;
    int pixcode;
    int nc = cinfo->out_color_components;
    int dir;
    int dirnc;
    int ci;
    int row;
    JDIMENSION col;
    JDIMENSION width = cinfo->output_width;
    JSAMPLE *range_limit = cinfo->sample_range_limit;

    for (row = 0; row < num_rows; row++) {
        memset(output_buf[row], 0, (size_t)(width * sizeof(JSAMPLE)));
        for (ci = 0; ci < nc; ci++) {
            input_ptr = input_buf[row] + ci;
            output_ptr = output_buf[row];
            if (cquantize->on_odd_row) {
                input_ptr += (width - 1) * nc;
                output_ptr += width - 1;
                dir = -1;
                dirnc = -nc;
                errorptr = cquantize->fserrors[ci] + (width + 1);
            } else {
                dir = 1;
                dirnc = nc;
                errorptr = cquantize->fserrors[ci];
            }
            colorindex_ci = cquantize->colorindex[ci];
            colormap_ci = cquantize->sv_colormap[ci];
            cur = 0;
            belowerr = bpreverr = 0;

            for (col = width; col > 0; col--) {
                cur = (cur + errorptr[dir] + 8) >> 4;
                cur += (int)*input_ptr;
                cur = (int)range_limit[cur];
                pixcode = (int)colorindex_ci[cur];
                *output_ptr += (JSAMPLE)pixcode;
                cur -= (int)colormap_ci[pixcode];
                bnexterr = cur;
                delta = cur * 2;
                cur += delta;
                errorptr[0] = (FSERROR)(bpreverr + cur);
                cur += delta;
                bpreverr = belowerr + cur;
                belowerr = bnexterr;
                cur += delta;
                input_ptr += dirnc;
                output_ptr += dir;
                errorptr += dir;
            }
            errorptr[0] = (FSERROR)bpreverr;
        }
        cquantize->on_odd_row = (cquantize->on_odd_row ? FALSE : TRUE);
    }
}

// FUNCTION: LOGS 0x10066250
void new_color_map_1_quant(j_decompress_ptr cinfo)
{
    ERREXIT(cinfo, JERR_MODE_CHANGE);
}

// ---- jquant2.c

#define MAXNUMCOLORS (MAXJSAMPLE + 1)
#define HIST_C0_ELEMS 32
#define HIST_C1_ELEMS 64
#define HIST_C2_ELEMS 32
#define C0_SHIFT 3
#define C1_SHIFT 2
#define C2_SHIFT 3
#define C0_SCALE 2
#define C1_SCALE 3
#define C2_SCALE 1

typedef UINT16 histcell;
typedef histcell *histptr;
typedef histcell hist1d[HIST_C2_ELEMS];
typedef hist1d *hist2d;
typedef hist2d *hist3d;

typedef struct {
    struct jpeg_color_quantizer pub;    // +0x00
    JSAMPARRAY sv_colormap;             // +0x10
    int desired;                        // +0x14
    hist3d histogram;                   // +0x18
    boolean needs_zeroed;               // +0x1c
    FSERRPTR fserrors;                  // +0x20
    boolean on_odd_row;                 // +0x24
    int *error_limiter;                 // +0x28
} my_cquantizer2;
typedef my_cquantizer2 *my_cquantize2_ptr;

typedef struct {
    int c0min, c0max;                   // +0x00
    int c1min, c1max;                   // +0x08
    int c2min, c2max;                   // +0x10
    INT32 volume;                       // +0x18
    long colorcount;                    // +0x1c
} box;
typedef box *boxptr;

void start_pass_2_quant(j_decompress_ptr cinfo, boolean is_pre_scan);
void init_error_limit(j_decompress_ptr cinfo);
void prescan_quantize(j_decompress_ptr cinfo, JSAMPARRAY input_buf, JSAMPARRAY output_buf, int num_rows);
void pass2_no_dither(j_decompress_ptr cinfo, JSAMPARRAY input_buf, JSAMPARRAY output_buf, int num_rows);
void pass2_fs_dither(j_decompress_ptr cinfo, JSAMPARRAY input_buf, JSAMPARRAY output_buf, int num_rows);
void fill_inverse_cmap(j_decompress_ptr cinfo, int c0, int c1, int c2);
void find_best_colors(j_decompress_ptr cinfo, int minc0, int minc1, int minc2, int numcolors,
    JSAMPLE colorlist[], JSAMPLE bestcolor[]);
void finish_pass1(j_decompress_ptr cinfo);
void finish_pass2(j_decompress_ptr cinfo); // 0x1005cda0
void new_color_map_2_quant(j_decompress_ptr cinfo);
void update_box(j_decompress_ptr cinfo, boxptr boxp);
void compute_color(j_decompress_ptr cinfo, boxptr boxp, int icolor);

// FUNCTION: LOGS 0x10066270
void jinit_2pass_quantizer(j_decompress_ptr cinfo)
{
    my_cquantize2_ptr cquantize;
    int i;

    cquantize = (my_cquantize2_ptr)(*cinfo->mem->alloc_small)(cinfo, JPOOL_IMAGE, sizeof(my_cquantizer2));
    cinfo->cquantize = (struct jpeg_color_quantizer *)cquantize;
    cquantize->pub.start_pass = start_pass_2_quant;
    cquantize->pub.new_color_map = new_color_map_2_quant;
    cquantize->fserrors = NULL;
    cquantize->error_limiter = NULL;

    if (cinfo->out_color_components != 3)
        ERREXIT(cinfo, JERR_NOTIMPL);

    cquantize->histogram = (hist3d)(*cinfo->mem->alloc_small)(cinfo, JPOOL_IMAGE, HIST_C0_ELEMS * sizeof(hist2d));
    for (i = 0; i < HIST_C0_ELEMS; i++) {
        cquantize->histogram[i] = (hist2d)(*cinfo->mem->alloc_large)(cinfo, JPOOL_IMAGE,
            HIST_C1_ELEMS * HIST_C2_ELEMS * sizeof(histcell));
    }
    cquantize->needs_zeroed = TRUE;

    if (cinfo->enable_2pass_quant) {
        int desired = cinfo->desired_number_of_colors;
        if (desired < 8)
            ERREXIT1(cinfo, JERR_QUANT_FEW_COLORS, 8);
        if (desired > MAXNUMCOLORS)
            ERREXIT1(cinfo, JERR_QUANT_MANY_COLORS, MAXNUMCOLORS);
        cquantize->sv_colormap = (*cinfo->mem->alloc_sarray)(cinfo, JPOOL_IMAGE, (JDIMENSION)desired, (JDIMENSION)3);
        cquantize->desired = desired;
    } else
        cquantize->sv_colormap = NULL;

    if (cinfo->dither_mode != JDITHER_NONE)
        cinfo->dither_mode = JDITHER_FS;

    if (cinfo->dither_mode == JDITHER_FS) {
        cquantize->fserrors = (FSERRPTR)(*cinfo->mem->alloc_large)(cinfo, JPOOL_IMAGE,
            (size_t)((cinfo->output_width + 2) * (3 * sizeof(FSERROR))));
        init_error_limit(cinfo);
    }
}

// FUNCTION: LOGS 0x100663a0
void init_error_limit(j_decompress_ptr cinfo)
{
    my_cquantize2_ptr cquantize = (my_cquantize2_ptr)cinfo->cquantize;
    int *table;
    int in, out;

    table = (int *)(*cinfo->mem->alloc_small)(cinfo, JPOOL_IMAGE, (MAXJSAMPLE * 2 + 1) * sizeof(int));
    table += MAXJSAMPLE;
    cquantize->error_limiter = table;

#define STEPSIZE ((MAXJSAMPLE + 1) / 16)
    out = 0;
    for (in = 0; in < STEPSIZE; in++, out++) {
        table[in] = out;
        table[-in] = -out;
    }
    for (; in < STEPSIZE * 3; in++, out += (in & 1) ? 0 : 1) {
        table[in] = out;
        table[-in] = -out;
    }
    for (; in <= MAXJSAMPLE; in++) {
        table[in] = out;
        table[-in] = -out;
    }
#undef STEPSIZE
}

// FUNCTION: LOGS 0x10066440
void start_pass_2_quant(j_decompress_ptr cinfo, boolean is_pre_scan)
{
    my_cquantize2_ptr cquantize = (my_cquantize2_ptr)cinfo->cquantize;
    hist3d histogram = cquantize->histogram;
    int i;

    if (cinfo->dither_mode != JDITHER_NONE)
        cinfo->dither_mode = JDITHER_FS;

    if (is_pre_scan) {
        cquantize->pub.color_quantize = prescan_quantize;
        cquantize->pub.finish_pass = finish_pass1;
        cquantize->needs_zeroed = TRUE;
    } else {
        if (cinfo->dither_mode == JDITHER_FS)
            cquantize->pub.color_quantize = pass2_fs_dither;
        else
            cquantize->pub.color_quantize = pass2_no_dither;
        cquantize->pub.finish_pass = finish_pass2;

        i = cinfo->actual_number_of_colors;
        if (i < 1)
            ERREXIT1(cinfo, JERR_QUANT_FEW_COLORS, 1);
        if (i > MAXNUMCOLORS)
            ERREXIT1(cinfo, JERR_QUANT_MANY_COLORS, MAXNUMCOLORS);

        if (cinfo->dither_mode == JDITHER_FS) {
            size_t arraysize = (size_t)((cinfo->output_width + 2) * (3 * sizeof(FSERROR)));
            if (cquantize->fserrors == NULL)
                cquantize->fserrors = (FSERRPTR)(*cinfo->mem->alloc_large)(cinfo, JPOOL_IMAGE, arraysize);
            memset(cquantize->fserrors, 0, arraysize);
            if (cquantize->error_limiter == NULL)
                init_error_limit(cinfo);
            cquantize->on_odd_row = FALSE;
        }
    }
    if (cquantize->needs_zeroed) {
        for (i = 0; i < HIST_C0_ELEMS; i++) {
            memset(histogram[i], 0, HIST_C1_ELEMS * HIST_C2_ELEMS * sizeof(histcell));
        }
        cquantize->needs_zeroed = FALSE;
    }
}

// FUNCTION: LOGS 0x10066570
void prescan_quantize(j_decompress_ptr cinfo, JSAMPARRAY input_buf, JSAMPARRAY output_buf, int num_rows)
{
    my_cquantize2_ptr cquantize = (my_cquantize2_ptr)cinfo->cquantize;
    register JSAMPROW ptr;
    register histptr histp;
    register hist3d histogram = cquantize->histogram;
    int row;
    JDIMENSION col;
    JDIMENSION width = cinfo->output_width;

    for (row = 0; row < num_rows; row++) {
        ptr = input_buf[row];
        for (col = width; col > 0; col--) {
            histp = &histogram[(int)ptr[0] >> C0_SHIFT][(int)ptr[1] >> C1_SHIFT][(int)ptr[2] >> C2_SHIFT];
            if (++(*histp) <= 0)
                (*histp)--;
            ptr += 3;
        }
    }
}

// FUNCTION: LOGS 0x100665f0
void pass2_no_dither(j_decompress_ptr cinfo, JSAMPARRAY input_buf, JSAMPARRAY output_buf, int num_rows)
{
    my_cquantize2_ptr cquantize = (my_cquantize2_ptr)cinfo->cquantize;
    hist3d histogram = cquantize->histogram;
    register JSAMPROW inptr, outptr;
    register histptr cachep;
    register int c0, c1, c2;
    int row;
    JDIMENSION col;
    JDIMENSION width = cinfo->output_width;

    for (row = 0; row < num_rows; row++) {
        inptr = input_buf[row];
        outptr = output_buf[row];
        for (col = width; col > 0; col--) {
            c0 = (int)*inptr++ >> C0_SHIFT;
            c1 = (int)*inptr++ >> C1_SHIFT;
            c2 = (int)*inptr++ >> C2_SHIFT;
            cachep = &histogram[c0][c1][c2];
            if (*cachep == 0)
                fill_inverse_cmap(cinfo, c0, c1, c2);
            *outptr++ = (JSAMPLE)(*cachep - 1);
        }
    }
}

#define BOX_C0_LOG 2
#define BOX_C1_LOG 3
#define BOX_C2_LOG 2
#define BOX_C0_ELEMS (1 << BOX_C0_LOG)
#define BOX_C1_ELEMS (1 << BOX_C1_LOG)
#define BOX_C2_ELEMS (1 << BOX_C2_LOG)
#define BOX_C0_SHIFT (C0_SHIFT + BOX_C0_LOG)
#define BOX_C1_SHIFT (C1_SHIFT + BOX_C1_LOG)
#define BOX_C2_SHIFT (C2_SHIFT + BOX_C2_LOG)

static inline int find_nearby_colors(j_decompress_ptr cinfo, int minc0, int minc1, int minc2, JSAMPLE colorlist[])
{
    int numcolors = cinfo->actual_number_of_colors;
    int maxc0, maxc1, maxc2;
    int centerc0, centerc1, centerc2;
    int i, x, ncolors;
    INT32 minmaxdist, min_dist, max_dist, tdist;
    INT32 mindist[MAXNUMCOLORS];

    maxc0 = minc0 + ((1 << BOX_C0_SHIFT) - (1 << C0_SHIFT));
    centerc0 = (minc0 + maxc0) >> 1;
    maxc1 = minc1 + ((1 << BOX_C1_SHIFT) - (1 << C1_SHIFT));
    centerc1 = (minc1 + maxc1) >> 1;
    maxc2 = minc2 + ((1 << BOX_C2_SHIFT) - (1 << C2_SHIFT));
    centerc2 = (minc2 + maxc2) >> 1;

    minmaxdist = 0x7FFFFFFFL;

    for (i = 0; i < numcolors; i++) {
        x = (int)cinfo->colormap[0][i];
        if (x < minc0) {
            tdist = (x - minc0) * C0_SCALE;
            min_dist = tdist * tdist;
            tdist = (x - maxc0) * C0_SCALE;
            max_dist = tdist * tdist;
        } else if (x > maxc0) {
            tdist = (x - maxc0) * C0_SCALE;
            min_dist = tdist * tdist;
            tdist = (x - minc0) * C0_SCALE;
            max_dist = tdist * tdist;
        } else {
            min_dist = 0;
            if (x <= centerc0) {
                tdist = (x - maxc0) * C0_SCALE;
                max_dist = tdist * tdist;
            } else {
                tdist = (x - minc0) * C0_SCALE;
                max_dist = tdist * tdist;
            }
        }

        x = (int)cinfo->colormap[1][i];
        if (x < minc1) {
            tdist = (x - minc1) * C1_SCALE;
            min_dist += tdist * tdist;
            tdist = (x - maxc1) * C1_SCALE;
            max_dist += tdist * tdist;
        } else if (x > maxc1) {
            tdist = (x - maxc1) * C1_SCALE;
            min_dist += tdist * tdist;
            tdist = (x - minc1) * C1_SCALE;
            max_dist += tdist * tdist;
        } else {
            if (x <= centerc1) {
                tdist = (x - maxc1) * C1_SCALE;
                max_dist += tdist * tdist;
            } else {
                tdist = (x - minc1) * C1_SCALE;
                max_dist += tdist * tdist;
            }
        }

        x = (int)cinfo->colormap[2][i];
        if (x < minc2) {
            tdist = (x - minc2) * C2_SCALE;
            min_dist += tdist * tdist;
            tdist = (x - maxc2) * C2_SCALE;
            max_dist += tdist * tdist;
        } else if (x > maxc2) {
            tdist = (x - maxc2) * C2_SCALE;
            min_dist += tdist * tdist;
            tdist = (x - minc2) * C2_SCALE;
            max_dist += tdist * tdist;
        } else {
            if (x <= centerc2) {
                tdist = (x - maxc2) * C2_SCALE;
                max_dist += tdist * tdist;
            } else {
                tdist = (x - minc2) * C2_SCALE;
                max_dist += tdist * tdist;
            }
        }

        mindist[i] = min_dist;
        if (max_dist < minmaxdist)
            minmaxdist = max_dist;
    }

    ncolors = 0;
    for (i = 0; i < numcolors; i++) {
        if (mindist[i] <= minmaxdist)
            colorlist[ncolors++] = (JSAMPLE)i;
    }
    return ncolors;
}

// FUNCTION: LOGS 0x100666c0
void fill_inverse_cmap(j_decompress_ptr cinfo, int c0, int c1, int c2)
{
    my_cquantize2_ptr cquantize = (my_cquantize2_ptr)cinfo->cquantize;
    hist3d histogram = cquantize->histogram;
    int minc0, minc1, minc2;
    int ic0, ic1, ic2;
    register JSAMPLE *cptr;
    register histptr cachep;
    JSAMPLE colorlist[MAXNUMCOLORS];
    int numcolors;
    JSAMPLE bestcolor[BOX_C0_ELEMS * BOX_C1_ELEMS * BOX_C2_ELEMS];

    c0 >>= BOX_C0_LOG;
    c1 >>= BOX_C1_LOG;
    c2 >>= BOX_C2_LOG;

    minc0 = (c0 << BOX_C0_SHIFT) + ((1 << C0_SHIFT) >> 1);
    minc1 = (c1 << BOX_C1_SHIFT) + ((1 << C1_SHIFT) >> 1);
    minc2 = (c2 << BOX_C2_SHIFT) + ((1 << C2_SHIFT) >> 1);

    numcolors = find_nearby_colors(cinfo, minc0, minc1, minc2, colorlist);

    find_best_colors(cinfo, minc0, minc1, minc2, numcolors, colorlist, bestcolor);

    c0 <<= BOX_C0_LOG;
    c1 <<= BOX_C1_LOG;
    c2 <<= BOX_C2_LOG;
    cptr = bestcolor;
    for (ic0 = 0; ic0 < BOX_C0_ELEMS; ic0++) {
        for (ic1 = 0; ic1 < BOX_C1_ELEMS; ic1++) {
            cachep = &histogram[c0 + ic0][c1 + ic1][c2];
            for (ic2 = 0; ic2 < BOX_C2_ELEMS; ic2++) {
                *cachep++ = (histcell)((int)*cptr++ + 1);
            }
        }
    }
}

// FUNCTION: LOGS 0x100669d0
void find_best_colors(j_decompress_ptr cinfo, int minc0, int minc1, int minc2, int numcolors,
    JSAMPLE colorlist[], JSAMPLE bestcolor[])
{
    int ic0, ic1, ic2;
    int i, icolor;
    register INT32 *bptr;
    JSAMPLE *cptr;
    INT32 dist0, dist1;
    register INT32 dist2;
    INT32 xx0, xx1;
    register INT32 xx2;
    INT32 inc0, inc1, inc2;
    INT32 bestdist[BOX_C0_ELEMS * BOX_C1_ELEMS * BOX_C2_ELEMS];

    bptr = bestdist;
    for (i = BOX_C0_ELEMS * BOX_C1_ELEMS * BOX_C2_ELEMS - 1; i >= 0; i--)
        *bptr++ = 0x7FFFFFFFL;

#define STEP_C0 ((1 << C0_SHIFT) * C0_SCALE)
#define STEP_C1 ((1 << C1_SHIFT) * C1_SCALE)
#define STEP_C2 ((1 << C2_SHIFT) * C2_SCALE)

    for (i = 0; i < numcolors; i++) {
        icolor = (int)colorlist[i];
        inc0 = (minc0 - (int)cinfo->colormap[0][icolor]) * C0_SCALE;
        dist0 = inc0 * inc0;
        inc1 = (minc1 - (int)cinfo->colormap[1][icolor]) * C1_SCALE;
        dist0 += inc1 * inc1;
        inc2 = (minc2 - (int)cinfo->colormap[2][icolor]) * C2_SCALE;
        dist0 += inc2 * inc2;
        inc0 = inc0 * (2 * STEP_C0) + STEP_C0 * STEP_C0;
        inc1 = inc1 * (2 * STEP_C1) + STEP_C1 * STEP_C1;
        inc2 = inc2 * (2 * STEP_C2) + STEP_C2 * STEP_C2;
        bptr = bestdist;
        cptr = bestcolor;
        xx0 = inc0;
        for (ic0 = BOX_C0_ELEMS - 1; ic0 >= 0; ic0--) {
            dist1 = dist0;
            xx1 = inc1;
            for (ic1 = BOX_C1_ELEMS - 1; ic1 >= 0; ic1--) {
                dist2 = dist1;
                xx2 = inc2;
                for (ic2 = BOX_C2_ELEMS - 1; ic2 >= 0; ic2--) {
                    if (dist2 < *bptr) {
                        *bptr = dist2;
                        *cptr = (JSAMPLE)icolor;
                    }
                    dist2 += xx2;
                    xx2 += 2 * STEP_C2 * STEP_C2;
                    bptr++;
                    cptr++;
                }
                dist1 += xx1;
                xx1 += 2 * STEP_C1 * STEP_C1;
            }
            dist0 += xx0;
            xx0 += 2 * STEP_C0 * STEP_C0;
        }
    }
}

// FUNCTION: LOGS 0x10066b30
void pass2_fs_dither(j_decompress_ptr cinfo, JSAMPARRAY input_buf, JSAMPARRAY output_buf, int num_rows)
{
    my_cquantize2_ptr cquantize = (my_cquantize2_ptr)cinfo->cquantize;
    hist3d histogram = cquantize->histogram;
    register LOCFSERROR cur0, cur1, cur2;
    LOCFSERROR belowerr0, belowerr1, belowerr2;
    LOCFSERROR bpreverr0, bpreverr1, bpreverr2;
    register FSERRPTR errorptr;
    JSAMPROW inptr;
    JSAMPROW outptr;
    histptr cachep;
    int dir;
    int dir3;
    int row;
    JDIMENSION col;
    JDIMENSION width = cinfo->output_width;
    JSAMPLE *range_limit = cinfo->sample_range_limit;
    int *error_limit = cquantize->error_limiter;
    JSAMPROW colormap0 = cinfo->colormap[0];
    JSAMPROW colormap1 = cinfo->colormap[1];
    JSAMPROW colormap2 = cinfo->colormap[2];

    for (row = 0; row < num_rows; row++) {
        inptr = input_buf[row];
        outptr = output_buf[row];
        if (cquantize->on_odd_row) {
            inptr += (width - 1) * 3;
            outptr += width - 1;
            dir = -1;
            dir3 = -3;
            errorptr = cquantize->fserrors + (width + 1) * 3;
            cquantize->on_odd_row = FALSE;
        } else {
            dir = 1;
            dir3 = 3;
            errorptr = cquantize->fserrors;
            cquantize->on_odd_row = TRUE;
        }
        cur0 = cur1 = cur2 = 0;
        belowerr0 = belowerr1 = belowerr2 = 0;
        bpreverr0 = bpreverr1 = bpreverr2 = 0;

        for (col = width; col > 0; col--) {
            cur0 = (cur0 + errorptr[dir3 + 0] + 8) >> 4;
            cur1 = (cur1 + errorptr[dir3 + 1] + 8) >> 4;
            cur2 = (cur2 + errorptr[dir3 + 2] + 8) >> 4;
            cur0 = error_limit[cur0];
            cur1 = error_limit[cur1];
            cur2 = error_limit[cur2];
            cur0 += (int)inptr[0];
            cur1 += (int)inptr[1];
            cur2 += (int)inptr[2];
            cur0 = (int)range_limit[cur0];
            cur1 = (int)range_limit[cur1];
            cur2 = (int)range_limit[cur2];
            cachep = &histogram[cur0 >> C0_SHIFT][cur1 >> C1_SHIFT][cur2 >> C2_SHIFT];
            if (*cachep == 0)
                fill_inverse_cmap(cinfo, cur0 >> C0_SHIFT, cur1 >> C1_SHIFT, cur2 >> C2_SHIFT);
            {
                register int pixcode = *cachep - 1;
                *outptr = (JSAMPLE)pixcode;
                cur0 -= (int)colormap0[pixcode];
                cur1 -= (int)colormap1[pixcode];
                cur2 -= (int)colormap2[pixcode];
            }
            {
                register LOCFSERROR bnexterr, delta;

                bnexterr = cur0;
                delta = cur0 * 2;
                cur0 += delta;
                errorptr[0] = (FSERROR)(bpreverr0 + cur0);
                cur0 += delta;
                bpreverr0 = belowerr0 + cur0;
                belowerr0 = bnexterr;
                cur0 += delta;
                bnexterr = cur1;
                delta = cur1 * 2;
                cur1 += delta;
                errorptr[1] = (FSERROR)(bpreverr1 + cur1);
                cur1 += delta;
                bpreverr1 = belowerr1 + cur1;
                belowerr1 = bnexterr;
                cur1 += delta;
                bnexterr = cur2;
                delta = cur2 * 2;
                cur2 += delta;
                errorptr[2] = (FSERROR)(bpreverr2 + cur2);
                cur2 += delta;
                bpreverr2 = belowerr2 + cur2;
                belowerr2 = bnexterr;
                cur2 += delta;
            }
            inptr += dir3;
            outptr += dir;
            errorptr += dir3;
        }
        errorptr[0] = (FSERROR)bpreverr0;
        errorptr[1] = (FSERROR)bpreverr1;
        errorptr[2] = (FSERROR)bpreverr2;
    }
}

static inline boxptr find_biggest_color_pop(boxptr boxlist, int numboxes)
{
    register boxptr boxp;
    register int i;
    register long maxc = 0;
    boxptr which = NULL;

    for (i = 0, boxp = boxlist; i < numboxes; i++, boxp++) {
        if (boxp->colorcount > maxc && boxp->volume > 0) {
            which = boxp;
            maxc = boxp->colorcount;
        }
    }
    return which;
}

static inline boxptr find_biggest_volume(boxptr boxlist, int numboxes)
{
    register boxptr boxp;
    register int i;
    register INT32 maxv = 0;
    boxptr which = NULL;

    for (i = 0, boxp = boxlist; i < numboxes; i++, boxp++) {
        if (boxp->volume > maxv) {
            which = boxp;
            maxv = boxp->volume;
        }
    }
    return which;
}

static inline int median_cut(j_decompress_ptr cinfo, boxptr boxlist, int numboxes, int desired_colors)
{
    int n, lb;
    int c0, c1, c2, cmax;
    register boxptr b1, b2;

    while (numboxes < desired_colors) {
        if (numboxes * 2 <= desired_colors) {
            b1 = find_biggest_color_pop(boxlist, numboxes);
        } else {
            b1 = find_biggest_volume(boxlist, numboxes);
        }
        if (b1 == NULL)
            break;
        b2 = &boxlist[numboxes];
        b2->c0max = b1->c0max;
        b2->c1max = b1->c1max;
        b2->c2max = b1->c2max;
        b2->c0min = b1->c0min;
        b2->c1min = b1->c1min;
        b2->c2min = b1->c2min;
        c0 = ((b1->c0max - b1->c0min) << C0_SHIFT) * C0_SCALE;
        c1 = ((b1->c1max - b1->c1min) << C1_SHIFT) * C1_SCALE;
        c2 = ((b1->c2max - b1->c2min) << C2_SHIFT) * C2_SCALE;
        cmax = c1;
        n = 1;
        if (c0 > cmax) {
            cmax = c0;
            n = 0;
        }
        if (c2 > cmax) {
            n = 2;
        }
        switch (n) {
        case 0:
            lb = (b1->c0max + b1->c0min) / 2;
            b1->c0max = lb;
            b2->c0min = lb + 1;
            break;
        case 1:
            lb = (b1->c1max + b1->c1min) / 2;
            b1->c1max = lb;
            b2->c1min = lb + 1;
            break;
        case 2:
            lb = (b1->c2max + b1->c2min) / 2;
            b1->c2max = lb;
            b2->c2min = lb + 1;
            break;
        }
        update_box(cinfo, b1);
        update_box(cinfo, b2);
        numboxes++;
    }
    return numboxes;
}

static inline void select_colors(j_decompress_ptr cinfo, int desired_colors)
{
    boxptr boxlist;
    int numboxes;
    int i;

    boxlist = (boxptr)(*cinfo->mem->alloc_small)(cinfo, JPOOL_IMAGE, desired_colors * sizeof(box));
    numboxes = 1;
    boxlist[0].c0min = 0;
    boxlist[0].c0max = MAXJSAMPLE >> C0_SHIFT;
    boxlist[0].c1min = 0;
    boxlist[0].c1max = MAXJSAMPLE >> C1_SHIFT;
    boxlist[0].c2min = 0;
    boxlist[0].c2max = MAXJSAMPLE >> C2_SHIFT;
    update_box(cinfo, &boxlist[0]);
    numboxes = median_cut(cinfo, boxlist, numboxes, desired_colors);
    for (i = 0; i < numboxes; i++)
        compute_color(cinfo, &boxlist[i], i);
    cinfo->actual_number_of_colors = numboxes;
    TRACEMS1(cinfo, 1, JTRC_QUANT_SELECTED, numboxes);
}

// FUNCTION: LOGS 0x10066e10
void finish_pass1(j_decompress_ptr cinfo)
{
    my_cquantize2_ptr cquantize = (my_cquantize2_ptr)cinfo->cquantize;

    cinfo->colormap = cquantize->sv_colormap;
    select_colors(cinfo, cquantize->desired);
    cquantize->needs_zeroed = TRUE;
}

// FUNCTION: LOGS 0x10067030
void update_box(j_decompress_ptr cinfo, boxptr boxp)
{
    my_cquantize2_ptr cquantize = (my_cquantize2_ptr)cinfo->cquantize;
    hist3d histogram = cquantize->histogram;
    histptr histp;
    int c0, c1, c2;
    int c0min, c0max, c1min, c1max, c2min, c2max;
    INT32 dist0, dist1, dist2;
    long ccount;

    c0min = boxp->c0min;
    c0max = boxp->c0max;
    c1min = boxp->c1min;
    c1max = boxp->c1max;
    c2min = boxp->c2min;
    c2max = boxp->c2max;

    if (c0max > c0min)
        for (c0 = c0min; c0 <= c0max; c0++)
            for (c1 = c1min; c1 <= c1max; c1++) {
                histp = &histogram[c0][c1][c2min];
                for (c2 = c2min; c2 <= c2max; c2++)
                    if (*histp++ != 0) {
                        boxp->c0min = c0min = c0;
                        goto have_c0min;
                    }
            }
have_c0min:
    if (c0max > c0min)
        for (c0 = c0max; c0 >= c0min; c0--)
            for (c1 = c1min; c1 <= c1max; c1++) {
                histp = &histogram[c0][c1][c2min];
                for (c2 = c2min; c2 <= c2max; c2++)
                    if (*histp++ != 0) {
                        boxp->c0max = c0max = c0;
                        goto have_c0max;
                    }
            }
have_c0max:
    if (c1max > c1min)
        for (c1 = c1min; c1 <= c1max; c1++)
            for (c0 = c0min; c0 <= c0max; c0++) {
                histp = &histogram[c0][c1][c2min];
                for (c2 = c2min; c2 <= c2max; c2++)
                    if (*histp++ != 0) {
                        boxp->c1min = c1min = c1;
                        goto have_c1min;
                    }
            }
have_c1min:
    if (c1max > c1min)
        for (c1 = c1max; c1 >= c1min; c1--)
            for (c0 = c0min; c0 <= c0max; c0++) {
                histp = &histogram[c0][c1][c2min];
                for (c2 = c2min; c2 <= c2max; c2++)
                    if (*histp++ != 0) {
                        boxp->c1max = c1max = c1;
                        goto have_c1max;
                    }
            }
have_c1max:
    if (c2max > c2min)
        for (c2 = c2min; c2 <= c2max; c2++)
            for (c0 = c0min; c0 <= c0max; c0++) {
                histp = &histogram[c0][c1min][c2];
                for (c1 = c1min; c1 <= c1max; c1++, histp += HIST_C2_ELEMS)
                    if (*histp != 0) {
                        boxp->c2min = c2min = c2;
                        goto have_c2min;
                    }
            }
have_c2min:
    if (c2max > c2min)
        for (c2 = c2max; c2 >= c2min; c2--)
            for (c0 = c0min; c0 <= c0max; c0++) {
                histp = &histogram[c0][c1min][c2];
                for (c1 = c1min; c1 <= c1max; c1++, histp += HIST_C2_ELEMS)
                    if (*histp != 0) {
                        boxp->c2max = c2max = c2;
                        goto have_c2max;
                    }
            }
have_c2max:

    dist0 = ((c0max - c0min) << C0_SHIFT) * C0_SCALE;
    dist1 = ((c1max - c1min) << C1_SHIFT) * C1_SCALE;
    dist2 = ((c2max - c2min) << C2_SHIFT) * C2_SCALE;
    boxp->volume = dist0 * dist0 + dist1 * dist1 + dist2 * dist2;

    ccount = 0;
    for (c0 = c0min; c0 <= c0max; c0++)
        for (c1 = c1min; c1 <= c1max; c1++) {
            histp = &histogram[c0][c1][c2min];
            for (c2 = c2min; c2 <= c2max; c2++, histp++)
                if (*histp != 0) {
                    ccount++;
                }
        }
    boxp->colorcount = ccount;
}

// FUNCTION: LOGS 0x10067470
void compute_color(j_decompress_ptr cinfo, boxptr boxp, int icolor)
{
    my_cquantize2_ptr cquantize = (my_cquantize2_ptr)cinfo->cquantize;
    hist3d histogram = cquantize->histogram;
    histptr histp;
    int c0, c1, c2;
    int c0min, c0max, c1min, c1max, c2min, c2max;
    long count;
    long total = 0;
    long c0total = 0;
    long c1total = 0;
    long c2total = 0;

    c0min = boxp->c0min;
    c0max = boxp->c0max;
    c1min = boxp->c1min;
    c1max = boxp->c1max;
    c2min = boxp->c2min;
    c2max = boxp->c2max;

    for (c0 = c0min; c0 <= c0max; c0++)
        for (c1 = c1min; c1 <= c1max; c1++) {
            histp = &histogram[c0][c1][c2min];
            for (c2 = c2min; c2 <= c2max; c2++) {
                if ((count = *histp++) != 0) {
                    total += count;
                    c0total += ((c0 << C0_SHIFT) + ((1 << C0_SHIFT) >> 1)) * count;
                    c1total += ((c1 << C1_SHIFT) + ((1 << C1_SHIFT) >> 1)) * count;
                    c2total += ((c2 << C2_SHIFT) + ((1 << C2_SHIFT) >> 1)) * count;
                }
            }
        }

    cinfo->colormap[0][icolor] = (JSAMPLE)((c0total + (total >> 1)) / total);
    cinfo->colormap[1][icolor] = (JSAMPLE)((c1total + (total >> 1)) / total);
    cinfo->colormap[2][icolor] = (JSAMPLE)((c2total + (total >> 1)) / total);
}

// FUNCTION: LOGS 0x10067610
void new_color_map_2_quant(j_decompress_ptr cinfo)
{
    my_cquantize2_ptr cquantize = (my_cquantize2_ptr)cinfo->cquantize;

    cquantize->needs_zeroed = TRUE;
}
