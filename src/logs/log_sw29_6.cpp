// logs.dll: IJG jpeg 6a decompression front end (jdatasrc, jdapimin, jdapistd, jdinput, jdmarker, jdmaster, jdcoefct).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned char JSAMPLE;
typedef unsigned char JOCTET;
typedef unsigned char UINT8;
typedef unsigned int UINT16;
typedef unsigned int JDIMENSION;
typedef long INT32;
typedef int boolean;
typedef short JCOEF;
typedef JCOEF JBLOCK[64];
typedef JBLOCK *JBLOCKROW;
typedef JBLOCKROW *JBLOCKARRAY;
typedef JCOEF *JCOEFPTR;
typedef JSAMPLE *JSAMPROW;
typedef JSAMPROW *JSAMPARRAY;
typedef JSAMPARRAY *JSAMPIMAGE;

#define TRUE 1
#define FALSE 0
#define DCTSIZE 8
#define DCTSIZE2 64
#define MAXJSAMPLE 255
#define CENTERJSAMPLE 128
#define NUM_QUANT_TBLS 4
#define NUM_HUFF_TBLS 4
#define NUM_ARITH_TBLS 16
#define MAX_COMPS_IN_SCAN 4
#define MAX_SAMP_FACTOR 4
#define D_MAX_BLOCKS_IN_MCU 10
#define MAX_COMPONENTS 10
#define JPEG_MAX_DIMENSION 65500L
#define JPOOL_PERMANENT 0
#define JPOOL_IMAGE 1
#define JPEG_RST0 0xD0
#define JPEG_EOI 0xD9
#define INPUT_BUF_SIZE 0x8000
#define SIZEOF(x) ((unsigned int)sizeof(x))
#define MEMZERO(p, n) memset((void *)(p), 0, (unsigned int)(n))
#define MEMCOPY(d, s, n) memcpy((void *)(d), (const void *)(s), (unsigned int)(n))

#define JPEG_SUSPENDED 0
#define JPEG_HEADER_OK 1
#define JPEG_REACHED_SOS 1
#define JPEG_REACHED_EOI 2
#define JPEG_ROW_COMPLETED 3
#define JPEG_SCAN_COMPLETED 4

#define DSTATE_START 200
#define DSTATE_INHEADER 201
#define DSTATE_READY 202
#define DSTATE_PRELOAD 203
#define DSTATE_PRESCAN 204
#define DSTATE_SCANNING 205
#define DSTATE_RAW_OK 206
#define DSTATE_BUFIMAGE 207
#define DSTATE_BUFPOST 208
#define DSTATE_RDCOEFS 209
#define DSTATE_STOPPING 210

enum { JCS_UNKNOWN, JCS_GRAYSCALE, JCS_RGB, JCS_YCbCr, JCS_CMYK, JCS_YCCK };

enum {
    JERR_ARITH_NOTIMPL = 0, JERR_BAD_COMPONENT_ID = 4, JERR_BAD_LENGTH = 8, JERR_BAD_MCU_SIZE = 10,
    JERR_BAD_PRECISION = 12, JERR_BAD_SAMPLING = 15, JERR_BAD_STATE = 17, JERR_COMPONENT_COUNT = 23,
    JERR_DAC_INDEX = 25, JERR_DAC_VALUE = 26, JERR_DHT_COUNTS = 27, JERR_DHT_INDEX = 28, JERR_DQT_INDEX = 29,
    JERR_EMPTY_IMAGE = 30, JERR_EOI_EXPECTED = 33, JERR_IMAGE_TOO_BIG = 39, JERR_INPUT_EMPTY = 40,
    JERR_NOTIMPL = 45, JERR_NO_QUANT_TABLE = 50, JERR_NO_SOI = 51, JERR_OUT_OF_MEMORY = 52,
    JERR_SOF_DUPLICATE = 56, JERR_SOF_NO_SOS = 57, JERR_SOF_UNSUPPORTED = 58, JERR_SOI_DUPLICATE = 59,
    JERR_SOS_NO_SOF = 60, JERR_TOO_LITTLE_DATA = 65, JERR_UNKNOWN_MARKER = 66,
    JTRC_ADOBE = 72, JTRC_APP0 = 73, JTRC_APP14 = 74, JTRC_DAC = 75, JTRC_DHT = 76, JTRC_DQT = 77, JTRC_DRI = 78,
    JTRC_EOI = 81, JTRC_HUFFBITS = 82, JTRC_JFIF = 83, JTRC_JFIF_BADTHUMBNAILSIZE = 84, JTRC_JFIF_MINOR = 85,
    JTRC_JFIF_THUMBNAIL = 86, JTRC_MISC_MARKER = 87, JTRC_PARMLESS_MARKER = 88, JTRC_QUANTVALS = 89,
    JTRC_RECOVERY_ACTION = 93, JTRC_RST = 94, JTRC_SOF = 96, JTRC_SOF_COMPONENT = 97, JTRC_SOI = 98,
    JTRC_SOS = 99, JTRC_SOS_COMPONENT = 100, JTRC_SOS_PARAMS = 101, JTRC_UNKNOWN_IDS = 104,
    JWRN_ADOBE_XFORM = 107, JWRN_EXTRANEOUS_DATA = 109, JWRN_JFIF_MAJOR = 112, JWRN_JPEG_EOF = 113,
    JWRN_MUST_RESYNC = 114, JWRN_TOO_MUCH_DATA = 116
};

struct jpeg_decompress_struct;
typedef jpeg_decompress_struct *j_decompress_ptr;
struct jvirt_barray_control;
typedef jvirt_barray_control *jvirt_barray_ptr;

struct jpeg_error_mgr {
    void (*error_exit)(j_decompress_ptr cinfo);             // +0x00
    void (*emit_message)(j_decompress_ptr cinfo, int l);    // +0x04
    void (*output_message)(j_decompress_ptr cinfo);         // +0x08
    void (*format_message)(j_decompress_ptr cinfo, char *b); // +0x0c
    void (*reset_error_mgr)(j_decompress_ptr cinfo);        // +0x10
    int msg_code;                                           // +0x14
    union {
        int i[8];
        char s[80];
    } msg_parm;                                             // +0x18
    int trace_level;                                        // +0x68
    long num_warnings;                                      // +0x6c
    const char *const *jpeg_message_table;                  // +0x70
    int last_jpeg_message;                                  // +0x74
    const char *const *addon_message_table;                 // +0x78
    int first_addon_message;                                // +0x7c
    int last_addon_message;                                 // +0x80
};

struct jpeg_progress_mgr {
    void (*progress_monitor)(j_decompress_ptr cinfo);
    long pass_counter;
    long pass_limit;
    int completed_passes;
    int total_passes;
};

struct jpeg_source_mgr {
    const JOCTET *next_input_byte;                          // +0x00
    unsigned int bytes_in_buffer;                           // +0x04
    void (*init_source)(j_decompress_ptr cinfo);
    boolean (*fill_input_buffer)(j_decompress_ptr cinfo);
    void (*skip_input_data)(j_decompress_ptr cinfo, long num_bytes);
    boolean (*resync_to_restart)(j_decompress_ptr cinfo, int desired);
    void (*term_source)(j_decompress_ptr cinfo);
};

struct jpeg_memory_mgr {
    void *(*alloc_small)(j_decompress_ptr cinfo, int pool_id, unsigned int size);
    void *(*alloc_large)(j_decompress_ptr cinfo, int pool_id, unsigned int size);
    JSAMPARRAY (*alloc_sarray)(j_decompress_ptr cinfo, int pool_id, JDIMENSION w, JDIMENSION n);
    JBLOCKARRAY (*alloc_barray)(j_decompress_ptr cinfo, int pool_id, JDIMENSION w, JDIMENSION n);
    void *(*request_virt_sarray)(j_decompress_ptr cinfo, int pool_id, boolean z, JDIMENSION w, JDIMENSION n, JDIMENSION m);
    jvirt_barray_ptr (*request_virt_barray)(j_decompress_ptr cinfo, int pool_id, boolean z, JDIMENSION w, JDIMENSION n, JDIMENSION m);
    void (*realize_virt_arrays)(j_decompress_ptr cinfo);
    JSAMPARRAY (*access_virt_sarray)(j_decompress_ptr cinfo, void *p, JDIMENSION s, JDIMENSION n, boolean w);
    JBLOCKARRAY (*access_virt_barray)(j_decompress_ptr cinfo, jvirt_barray_ptr p, JDIMENSION s, JDIMENSION n, boolean w);
    void (*free_pool)(j_decompress_ptr cinfo, int pool_id);
    void (*self_destruct)(j_decompress_ptr cinfo);
    long max_memory_to_use;                                 // +0x2c
};

struct my_memory_mgr {
    jpeg_memory_mgr pub;                                    // +0x00
    void *small_list[2];                                    // +0x30
    void *large_list[2];                                    // +0x38
    void *virt_sarray_list;                                 // +0x40
    void *virt_barray_list;                                 // +0x44
    unsigned int total_space_allocated;                     // +0x48
    JDIMENSION last_rowsperchunk;                           // +0x4c
};

struct JQUANT_TBL {
    UINT16 quantval[DCTSIZE2];                              // +0x000
    boolean sent_table;                                     // +0x100
};

struct JHUFF_TBL {
    UINT8 bits[17];                                         // +0x000
    UINT8 huffval[256];                                     // +0x011
    boolean sent_table;                                     // +0x114
};

struct jpeg_component_info {
    int component_id;                                       // +0x00
    int component_index;                                    // +0x04
    int h_samp_factor;                                      // +0x08
    int v_samp_factor;                                      // +0x0c
    int quant_tbl_no;                                       // +0x10
    int dc_tbl_no;                                          // +0x14
    int ac_tbl_no;                                          // +0x18
    JDIMENSION width_in_blocks;                             // +0x1c
    JDIMENSION height_in_blocks;                            // +0x20
    int DCT_scaled_size;                                    // +0x24
    JDIMENSION downsampled_width;                           // +0x28
    JDIMENSION downsampled_height;                          // +0x2c
    boolean component_needed;                               // +0x30
    int MCU_width;                                          // +0x34
    int MCU_height;                                         // +0x38
    int MCU_blocks;                                         // +0x3c
    int MCU_sample_width;                                   // +0x40
    int last_col_width;                                     // +0x44
    int last_row_height;                                    // +0x48
    JQUANT_TBL *quant_table;                                // +0x4c
    void *dct_table;                                        // +0x50
};

struct jpeg_decomp_master {
    void (*prepare_for_output_pass)(j_decompress_ptr cinfo);
    void (*finish_output_pass)(j_decompress_ptr cinfo);
    boolean is_dummy_pass;                                  // +0x08
};

struct my_decomp_master {
    jpeg_decomp_master pub;
    int pass_number;                                        // +0x0c
    boolean using_merged_upsample;                          // +0x10
    void *quantizer_1pass;                                  // +0x14
    void *quantizer_2pass;                                  // +0x18
};

struct jpeg_d_main_controller {
    void (*start_pass)(j_decompress_ptr cinfo, int mode);
    void (*process_data)(j_decompress_ptr cinfo, JSAMPARRAY buf, JDIMENSION *ctr, JDIMENSION avail);
};

struct jpeg_d_coef_controller {
    void (*start_input_pass)(j_decompress_ptr cinfo);
    int (*consume_data)(j_decompress_ptr cinfo);
    void (*start_output_pass)(j_decompress_ptr cinfo);
    int (*decompress_data)(j_decompress_ptr cinfo, JSAMPIMAGE output_buf);
    jvirt_barray_ptr *coef_arrays;                          // +0x10
};

struct my_coef_controller {
    jpeg_d_coef_controller pub;
    JDIMENSION MCU_ctr;                                     // +0x14
    int MCU_vert_offset;                                    // +0x18
    int MCU_rows_per_iMCU_row;                              // +0x1c
    JBLOCKROW MCU_buffer[D_MAX_BLOCKS_IN_MCU];              // +0x20
    jvirt_barray_ptr whole_image[MAX_COMPONENTS];           // +0x48
    int *coef_bits_latch;                                   // +0x70
};
typedef my_coef_controller *my_coef_ptr;

struct jpeg_input_controller {
    int (*consume_input)(j_decompress_ptr cinfo);
    void (*reset_input_controller)(j_decompress_ptr cinfo);
    void (*start_input_pass)(j_decompress_ptr cinfo);
    void (*finish_input_pass)(j_decompress_ptr cinfo);
    boolean has_multiple_scans;                             // +0x10
    boolean eoi_reached;                                    // +0x14
};

struct my_input_controller {
    jpeg_input_controller pub;
    boolean inheaders;                                      // +0x18
};

struct jpeg_marker_reader {
    void (*reset_marker_reader)(j_decompress_ptr cinfo);
    int (*read_markers)(j_decompress_ptr cinfo);
    boolean (*read_restart_marker)(j_decompress_ptr cinfo);
    boolean (*process_COM)(j_decompress_ptr cinfo);
    boolean (*process_APPn[16])(j_decompress_ptr cinfo);
    boolean saw_SOI;                                        // +0x50
    boolean saw_SOF;                                        // +0x54
    int next_restart_num;                                   // +0x58
    unsigned int discarded_bytes;                           // +0x5c
};

struct jpeg_entropy_decoder {
    void (*start_pass)(j_decompress_ptr cinfo);
    boolean (*decode_mcu)(j_decompress_ptr cinfo, JBLOCKROW *MCU_data);
};

typedef void (*inverse_DCT_method_ptr)(j_decompress_ptr cinfo, jpeg_component_info *compptr, JCOEFPTR coef_block,
    JSAMPARRAY output_buf, JDIMENSION output_col);

struct jpeg_inverse_dct {
    void (*start_pass)(j_decompress_ptr cinfo);
    inverse_DCT_method_ptr inverse_DCT[MAX_COMPONENTS];
};

struct jpeg_decompress_struct {
    jpeg_error_mgr *err;                                    // +0x000
    jpeg_memory_mgr *mem;                                   // +0x004
    jpeg_progress_mgr *progress;                            // +0x008
    boolean is_decompressor;                                // +0x00c
    int global_state;                                       // +0x010
    jpeg_source_mgr *src;                                   // +0x014
    JDIMENSION image_width;                                 // +0x018
    JDIMENSION image_height;                                // +0x01c
    int num_components;                                     // +0x020
    int jpeg_color_space;                                   // +0x024
    int out_color_space;                                    // +0x028
    unsigned int scale_num, scale_denom;                    // +0x02c
    double output_gamma;                                    // +0x038
    boolean buffered_image;                                 // +0x040
    boolean raw_data_out;                                   // +0x044
    int dct_method;                                         // +0x048
    boolean do_fancy_upsampling;                            // +0x04c
    boolean do_block_smoothing;                             // +0x050
    boolean quantize_colors;                                // +0x054
    int dither_mode;                                        // +0x058
    boolean two_pass_quantize;                              // +0x05c
    int desired_number_of_colors;                           // +0x060
    boolean enable_1pass_quant;                             // +0x064
    boolean enable_external_quant;                          // +0x068
    boolean enable_2pass_quant;                             // +0x06c
    JDIMENSION output_width;                                // +0x070
    JDIMENSION output_height;                               // +0x074
    int out_color_components;                               // +0x078
    int output_components;                                  // +0x07c
    int rec_outbuf_height;                                  // +0x080
    int actual_number_of_colors;                            // +0x084
    JSAMPARRAY colormap;                                    // +0x088
    JDIMENSION output_scanline;                             // +0x08c
    int input_scan_number;                                  // +0x090
    JDIMENSION input_iMCU_row;                              // +0x094
    int output_scan_number;                                 // +0x098
    JDIMENSION output_iMCU_row;                             // +0x09c
    int (*coef_bits)[DCTSIZE2];                             // +0x0a0
    JQUANT_TBL *quant_tbl_ptrs[NUM_QUANT_TBLS];             // +0x0a4
    JHUFF_TBL *dc_huff_tbl_ptrs[NUM_HUFF_TBLS];             // +0x0b4
    JHUFF_TBL *ac_huff_tbl_ptrs[NUM_HUFF_TBLS];             // +0x0c4
    int data_precision;                                     // +0x0d4
    jpeg_component_info *comp_info;                         // +0x0d8
    boolean progressive_mode;                               // +0x0dc
    boolean arith_code;                                     // +0x0e0
    UINT8 arith_dc_L[NUM_ARITH_TBLS];                       // +0x0e4
    UINT8 arith_dc_U[NUM_ARITH_TBLS];                       // +0x0f4
    UINT8 arith_ac_K[NUM_ARITH_TBLS];                       // +0x104
    unsigned int restart_interval;                          // +0x114
    boolean saw_JFIF_marker;                                // +0x118
    UINT8 density_unit;                                     // +0x11c
    UINT16 X_density;                                       // +0x120
    UINT16 Y_density;                                       // +0x124
    boolean saw_Adobe_marker;                               // +0x128
    UINT8 Adobe_transform;                                  // +0x12c
    boolean CCIR601_sampling;                               // +0x130
    int max_h_samp_factor;                                  // +0x134
    int max_v_samp_factor;                                  // +0x138
    int min_DCT_scaled_size;                                // +0x13c
    JDIMENSION total_iMCU_rows;                             // +0x140
    JSAMPLE *sample_range_limit;                            // +0x144
    int comps_in_scan;                                      // +0x148
    jpeg_component_info *cur_comp_info[MAX_COMPS_IN_SCAN];  // +0x14c
    JDIMENSION MCUs_per_row;                                // +0x15c
    JDIMENSION MCU_rows_in_scan;                            // +0x160
    int blocks_in_MCU;                                      // +0x164
    int MCU_membership[D_MAX_BLOCKS_IN_MCU];                // +0x168
    int Ss, Se, Ah, Al;                                     // +0x190
    int unread_marker;                                      // +0x1a0
    jpeg_decomp_master *master;                             // +0x1a4
    jpeg_d_main_controller *main;                           // +0x1a8
    jpeg_d_coef_controller *coef;                           // +0x1ac
    void *post;                                             // +0x1b0
    jpeg_input_controller *inputctl;                        // +0x1b4
    jpeg_marker_reader *marker;                             // +0x1b8
    jpeg_entropy_decoder *entropy;                          // +0x1bc
    jpeg_inverse_dct *idct;                                 // +0x1c0
    void *upsample;                                         // +0x1c4
    struct my_color_deconverter *cconvert;                  // +0x1c8
    void *cquantize;                                        // +0x1cc
};

#define MAKESTMT(stuff) do { stuff } while (0)
#define ERREXIT(cinfo, code) \
    ((cinfo)->err->msg_code = (code), (*(cinfo)->err->error_exit)(cinfo))
#define ERREXIT1(cinfo, code, p1) \
    ((cinfo)->err->msg_code = (code), (cinfo)->err->msg_parm.i[0] = (p1), (*(cinfo)->err->error_exit)(cinfo))
#define ERREXIT2(cinfo, code, p1, p2) \
    ((cinfo)->err->msg_code = (code), (cinfo)->err->msg_parm.i[0] = (p1), (cinfo)->err->msg_parm.i[1] = (p2), \
     (*(cinfo)->err->error_exit)(cinfo))
#define WARNMS(cinfo, code) \
    ((cinfo)->err->msg_code = (code), (*(cinfo)->err->emit_message)((cinfo), -1))
#define WARNMS1(cinfo, code, p1) \
    ((cinfo)->err->msg_code = (code), (cinfo)->err->msg_parm.i[0] = (p1), (*(cinfo)->err->emit_message)((cinfo), -1))
#define WARNMS2(cinfo, code, p1, p2) \
    ((cinfo)->err->msg_code = (code), (cinfo)->err->msg_parm.i[0] = (p1), (cinfo)->err->msg_parm.i[1] = (p2), \
     (*(cinfo)->err->emit_message)((cinfo), -1))
#define TRACEMS(cinfo, lvl, code) \
    ((cinfo)->err->msg_code = (code), (*(cinfo)->err->emit_message)((cinfo), (lvl)))
#define TRACEMS1(cinfo, lvl, code, p1) \
    ((cinfo)->err->msg_code = (code), (cinfo)->err->msg_parm.i[0] = (p1), (*(cinfo)->err->emit_message)((cinfo), (lvl)))
#define TRACEMS2(cinfo, lvl, code, p1, p2) \
    ((cinfo)->err->msg_code = (code), (cinfo)->err->msg_parm.i[0] = (p1), (cinfo)->err->msg_parm.i[1] = (p2), \
     (*(cinfo)->err->emit_message)((cinfo), (lvl)))
#define TRACEMS3(cinfo, lvl, code, p1, p2, p3) \
    MAKESTMT(int *_mp = (cinfo)->err->msg_parm.i; _mp[0] = (p1); _mp[1] = (p2); _mp[2] = (p3); \
             (cinfo)->err->msg_code = (code); (*(cinfo)->err->emit_message)((cinfo), (lvl)); )
#define TRACEMS4(cinfo, lvl, code, p1, p2, p3, p4) \
    MAKESTMT(int *_mp = (cinfo)->err->msg_parm.i; _mp[0] = (p1); _mp[1] = (p2); _mp[2] = (p3); _mp[3] = (p4); \
             (cinfo)->err->msg_code = (code); (*(cinfo)->err->emit_message)((cinfo), (lvl)); )
#define TRACEMS8(cinfo, lvl, code, p1, p2, p3, p4, p5, p6, p7, p8) \
    MAKESTMT(int *_mp = (cinfo)->err->msg_parm.i; _mp[0] = (p1); _mp[1] = (p2); _mp[2] = (p3); _mp[3] = (p4); \
             _mp[4] = (p5); _mp[5] = (p6); _mp[6] = (p7); _mp[7] = (p8); \
             (cinfo)->err->msg_code = (code); (*(cinfo)->err->emit_message)((cinfo), (lvl)); )

extern long g_103728b4;
extern const int g_10160840[DCTSIZE2 + 16];                 // jpeg_natural_order
extern const char *const g_10160720[];                      // jpeg_std_message_table

void *BF_FileOpen(char *name, unsigned long mode); // 0x1001a0f0
void BF_FileClose(void *f); // 0x1001a2c0
unsigned long BF_FileRead(void *f, void *buf, unsigned long n); // 0x1001a7a0

void term_source(j_decompress_ptr cinfo); // 0x1005cda0
void JPG_ErrorExit(j_decompress_ptr cinfo); // 0x1005cda0
void emit_message(j_decompress_ptr cinfo, int msg_level); // 0x10063ef0
void output_message(j_decompress_ptr cinfo); // 0x10063eb0
void reset_error_mgr(j_decompress_ptr cinfo); // 0x10063f10
void format_message(j_decompress_ptr cinfo, char *buffer); // 0x1005cda0
void *JPG_Alloc(unsigned int size); // 0x10067630

void *alloc_small(j_decompress_ptr cinfo, int pool_id, unsigned int size); // 0x10064b70
void *alloc_large(j_decompress_ptr cinfo, int pool_id, unsigned int size); // 0x10064cc0
JSAMPARRAY alloc_sarray(j_decompress_ptr cinfo, int pool_id, JDIMENSION w, JDIMENSION n); // 0x10064d80
JBLOCKARRAY alloc_barray(j_decompress_ptr cinfo, int pool_id, JDIMENSION w, JDIMENSION n); // 0x10064e30
void *request_virt_sarray(j_decompress_ptr cinfo, int pool_id, boolean z, JDIMENSION w, JDIMENSION n, JDIMENSION m); // 0x10064ee0
jvirt_barray_ptr request_virt_barray(j_decompress_ptr cinfo, int pool_id, boolean z, JDIMENSION w, JDIMENSION n, JDIMENSION m); // 0x10064f50
void realize_virt_arrays(j_decompress_ptr cinfo); // 0x10064fc0
JSAMPARRAY access_virt_sarray(j_decompress_ptr cinfo, void *p, JDIMENSION s, JDIMENSION n, boolean w); // 0x10065110
JBLOCKARRAY access_virt_barray(j_decompress_ptr cinfo, jvirt_barray_ptr p, JDIMENSION s, JDIMENSION n, boolean w); // 0x10065310
void free_pool(j_decompress_ptr cinfo, int pool_id); // 0x10065510
void self_destruct(j_decompress_ptr cinfo); // 0x10065600

void jpeg_calc_output_dimensions(j_decompress_ptr cinfo); // 0x10061c10
boolean use_merged_upsample(j_decompress_ptr cinfo); // 0x10061b80
void prepare_for_output_pass(j_decompress_ptr cinfo); // 0x10061e40
void finish_output_pass(j_decompress_ptr cinfo); // 0x10061fa0
void jinit_1pass_quantizer(j_decompress_ptr cinfo); // 0x10065630
void jinit_2pass_quantizer(j_decompress_ptr cinfo); // 0x10066270
void jinit_merged_upsampler(j_decompress_ptr cinfo); // 0x10061fd0
void jinit_color_deconverter(j_decompress_ptr cinfo); // 0x100603c0
void jinit_upsampler(j_decompress_ptr cinfo); // 0x10063730
void jinit_d_post_controller(j_decompress_ptr cinfo, boolean need_full_buffer); // 0x100633e0
void jinit_inverse_dct(j_decompress_ptr cinfo); // 0x10060900
void jinit_phuff_decoder(j_decompress_ptr cinfo); // 0x100624f0
void jinit_huff_decoder(j_decompress_ptr cinfo); // 0x10060a90
void jinit_d_main_controller(j_decompress_ptr cinfo, boolean need_full_buffer); // 0x100614a0
int dummy_consume_data(j_decompress_ptr cinfo); // 0x1008d730

boolean output_pass_setup(j_decompress_ptr cinfo);
boolean jpeg_finish_decompress(j_decompress_ptr cinfo);
int jpeg_consume_input(j_decompress_ptr cinfo);
void jpeg_create_decompress(j_decompress_ptr cinfo, int version, unsigned int structsize);
void jpeg_destroy(j_decompress_ptr cinfo);
void init_source(j_decompress_ptr cinfo);
boolean fill_input_buffer(j_decompress_ptr cinfo);
void skip_input_data(j_decompress_ptr cinfo, long num_bytes);
boolean jpeg_resync_to_restart(j_decompress_ptr cinfo, int desired);
void jinit_master_decompress(j_decompress_ptr cinfo);
int consume_markers(j_decompress_ptr cinfo);
void reset_input_controller(j_decompress_ptr cinfo);
void start_input_pass(j_decompress_ptr cinfo);
void finish_input_pass(j_decompress_ptr cinfo);
void per_scan_setup(j_decompress_ptr cinfo);
void reset_marker_reader(j_decompress_ptr cinfo);
int read_markers(j_decompress_ptr cinfo);
boolean read_restart_marker(j_decompress_ptr cinfo);
boolean skip_variable(j_decompress_ptr cinfo);
boolean get_app0(j_decompress_ptr cinfo);
boolean get_app14(j_decompress_ptr cinfo);
boolean get_sof(j_decompress_ptr cinfo, boolean is_prog, boolean is_arith);
boolean get_sos(j_decompress_ptr cinfo);
boolean get_dht(j_decompress_ptr cinfo);
boolean get_dqt(j_decompress_ptr cinfo);
boolean get_dri(j_decompress_ptr cinfo);
boolean next_marker(j_decompress_ptr cinfo);
void jinit_d_coef_controller(j_decompress_ptr cinfo, boolean need_full_buffer);
void coef_start_input_pass(j_decompress_ptr cinfo);
void coef_start_output_pass(j_decompress_ptr cinfo);
int decompress_onepass(j_decompress_ptr cinfo, JSAMPIMAGE output_buf);
int consume_data(j_decompress_ptr cinfo);
int decompress_data(j_decompress_ptr cinfo, JSAMPIMAGE output_buf);
int decompress_smooth_data(j_decompress_ptr cinfo, JSAMPIMAGE output_buf);

static __forceinline long jdiv_round_up(long a, long b)
{
    return (a + b - 1L) / b;
}

static __forceinline long jround_up(long a, long b)
{
    a += b - 1L;
    return a - (a % b);
}

// ---- jdcolor

struct my_color_deconverter {
    void *start_pass;
    void *color_convert;
    int *Cr_r_tab;                                          // +0x08
    int *Cb_b_tab;                                          // +0x0c
    INT32 *Cr_g_tab;                                        // +0x10
    INT32 *Cb_g_tab;                                        // +0x14
};

#define SCALEBITS 16
#define ONE_HALF ((INT32)1 << (SCALEBITS - 1))
#define FIX(x) ((INT32)((x) * (1L << SCALEBITS) + 0.5))

// FUNCTION: LOGS 0x1005c180
void build_ycc_rgb_table(j_decompress_ptr cinfo)
{
    my_color_deconverter *cconvert = cinfo->cconvert;
    int i;
    INT32 x;

    cconvert->Cr_r_tab = (int *)(*cinfo->mem->alloc_small)(cinfo, JPOOL_IMAGE, (MAXJSAMPLE + 1) * SIZEOF(int));
    cconvert->Cb_b_tab = (int *)(*cinfo->mem->alloc_small)(cinfo, JPOOL_IMAGE, (MAXJSAMPLE + 1) * SIZEOF(int));
    cconvert->Cr_g_tab = (INT32 *)(*cinfo->mem->alloc_small)(cinfo, JPOOL_IMAGE, (MAXJSAMPLE + 1) * SIZEOF(INT32));
    cconvert->Cb_g_tab = (INT32 *)(*cinfo->mem->alloc_small)(cinfo, JPOOL_IMAGE, (MAXJSAMPLE + 1) * SIZEOF(INT32));

    for (i = 0, x = -CENTERJSAMPLE; i <= MAXJSAMPLE; i++, x++) {
        cconvert->Cr_r_tab[i] = (int)((FIX(1.40200) * x + ONE_HALF) >> SCALEBITS);
        cconvert->Cb_b_tab[i] = (int)((FIX(1.77200) * x + ONE_HALF) >> SCALEBITS);
        cconvert->Cr_g_tab[i] = (-FIX(0.71414)) * x;
        cconvert->Cb_g_tab[i] = (-FIX(0.34414)) * x + ONE_HALF;
    }
}

// ---- application reader

struct my_source_mgr {
    jpeg_source_mgr pub;                                    // +0x00
    void *infile;                                           // +0x1c
    JOCTET *buffer;                                         // +0x20
    boolean start_of_file;                                  // +0x24
};

static __forceinline jpeg_error_mgr *jpeg_std_error(jpeg_error_mgr *err)
{
    err->error_exit = JPG_ErrorExit;
    err->emit_message = emit_message;
    err->output_message = output_message;
    err->format_message = format_message;
    err->reset_error_mgr = reset_error_mgr;
    err->trace_level = 0;
    err->num_warnings = 0;
    err->msg_code = 0;
    err->jpeg_message_table = g_10160720;
    err->last_jpeg_message = 116;
    err->addon_message_table = 0;
    err->first_addon_message = 0;
    err->last_addon_message = 0;
    return err;
}

static __forceinline void jpeg_stdio_src(j_decompress_ptr cinfo, void *infile)
{
    my_source_mgr *src;

    if (cinfo->src == NULL) {
        cinfo->src = (jpeg_source_mgr *)(*cinfo->mem->alloc_small)(cinfo, JPOOL_PERMANENT, SIZEOF(my_source_mgr));
        src = (my_source_mgr *)cinfo->src;
        src->buffer = (JOCTET *)(*cinfo->mem->alloc_small)(cinfo, JPOOL_PERMANENT, INPUT_BUF_SIZE * SIZEOF(JOCTET));
    }
    src = (my_source_mgr *)cinfo->src;
    src->pub.init_source = init_source;
    src->pub.fill_input_buffer = fill_input_buffer;
    src->pub.skip_input_data = skip_input_data;
    src->pub.resync_to_restart = jpeg_resync_to_restart;
    src->pub.term_source = term_source;
    src->infile = infile;
    src->pub.bytes_in_buffer = 0;
    src->pub.next_input_byte = NULL;
}

static __forceinline void jpeg_abort(j_decompress_ptr cinfo)
{
    (*cinfo->mem->free_pool)(cinfo, JPOOL_IMAGE);
    cinfo->global_state = cinfo->is_decompressor ? DSTATE_START : 100;
}

static __forceinline int jpeg_read_header(j_decompress_ptr cinfo, boolean require_image)
{
    int retcode = jpeg_consume_input(cinfo);

    switch (retcode) {
    case JPEG_REACHED_SOS:
        retcode = JPEG_HEADER_OK;
        break;
    case JPEG_REACHED_EOI:
        jpeg_abort(cinfo);
        retcode = 2;
        break;
    case JPEG_SUSPENDED:
        break;
    }
    return retcode;
}

static __forceinline boolean jpeg_start_decompress(j_decompress_ptr cinfo)
{
    if (cinfo->global_state == DSTATE_READY) {
        jinit_master_decompress(cinfo);
        if (cinfo->buffered_image) {
            cinfo->global_state = DSTATE_BUFIMAGE;
            return TRUE;
        }
        cinfo->global_state = DSTATE_PRELOAD;
    }
    if (cinfo->global_state == DSTATE_PRELOAD) {
        if (cinfo->inputctl->has_multiple_scans) {
            for (;;) {
                int retcode;
                if (cinfo->progress != NULL)
                    (*cinfo->progress->progress_monitor)(cinfo);
                retcode = (*cinfo->inputctl->consume_input)(cinfo);
                if (retcode == JPEG_SUSPENDED)
                    return FALSE;
                if (retcode == JPEG_REACHED_EOI)
                    break;
                if (cinfo->progress != NULL && (retcode == JPEG_ROW_COMPLETED || retcode == JPEG_REACHED_SOS)) {
                    if (++cinfo->progress->pass_counter >= cinfo->progress->pass_limit)
                        cinfo->progress->pass_limit += (long)cinfo->total_iMCU_rows;
                }
            }
        }
        cinfo->output_scan_number = cinfo->input_scan_number;
    } else if (cinfo->global_state != DSTATE_PRESCAN)
        ERREXIT1(cinfo, JERR_BAD_STATE, cinfo->global_state);
    return output_pass_setup(cinfo);
}

static __forceinline JDIMENSION jpeg_read_scanlines(j_decompress_ptr cinfo, JSAMPARRAY scanlines, JDIMENSION max_lines)
{
    JDIMENSION row_ctr;

    if (cinfo->global_state != DSTATE_SCANNING)
        ERREXIT1(cinfo, JERR_BAD_STATE, cinfo->global_state);
    if (cinfo->output_scanline >= cinfo->output_height) {
        WARNMS(cinfo, JWRN_TOO_MUCH_DATA);
        return 0;
    }
    if (cinfo->progress != NULL) {
        cinfo->progress->pass_counter = (long)cinfo->output_scanline;
        cinfo->progress->pass_limit = (long)cinfo->output_height;
        (*cinfo->progress->progress_monitor)(cinfo);
    }
    row_ctr = 0;
    (*cinfo->main->process_data)(cinfo, scanlines, &row_ctr, max_lines);
    cinfo->output_scanline += row_ctr;
    return row_ctr;
}

static __forceinline bool BadFile(void *f)
{
    return f == 0 || f == (void *)-1;
}

// FUNCTION: LOGS 0x1005c240
bool JPG_Load(char *name, int *width, int *height, unsigned char **data, int *res, unsigned char *bpp)
{
    jpeg_decompress_struct cinfo;
    jpeg_error_mgr jerr;
    void *f;
    JSAMPROW row;

    *res = 0;
    *data = 0;
    memset(&cinfo, 0, sizeof(cinfo));
    cinfo.err = jpeg_std_error(&jerr);
    jpeg_create_decompress(&cinfo, 61, sizeof(cinfo));
    f = BF_FileOpen(name, 0x80000000);
    if (BadFile(f))
        return false;
    jpeg_stdio_src(&cinfo, f);
    jpeg_read_header(&cinfo, TRUE);
    *width = cinfo.image_width;
    *height = cinfo.image_height;
    *bpp = (unsigned char)cinfo.num_components;
    *data = (unsigned char *)JPG_Alloc(*width * *height * 3);
    jpeg_start_decompress(&cinfo);
    row = *data;
    while (cinfo.output_scanline < cinfo.output_height) {
        jpeg_read_scanlines(&cinfo, &row, 1);
        row += *width * *bpp;
    }
    jpeg_finish_decompress(&cinfo);
    jpeg_destroy(&cinfo);
    BF_FileClose(f);
    return true;
}

// ---- jdapimin

static __forceinline void jinit_memory_mgr(j_decompress_ptr cinfo)
{
    my_memory_mgr *mem;
    long max_to_use;
    int pool;

    cinfo->mem = NULL;
    g_103728b4 = 0;
    max_to_use = 1000000L;
    mem = (my_memory_mgr *)malloc(SIZEOF(my_memory_mgr));
    if (mem == NULL)
        ERREXIT1(cinfo, JERR_OUT_OF_MEMORY, 0);
    mem->pub.alloc_small = alloc_small;
    mem->pub.alloc_large = alloc_large;
    mem->pub.alloc_sarray = alloc_sarray;
    mem->pub.alloc_barray = alloc_barray;
    mem->pub.request_virt_sarray = request_virt_sarray;
    mem->pub.request_virt_barray = request_virt_barray;
    mem->pub.realize_virt_arrays = realize_virt_arrays;
    mem->pub.access_virt_sarray = access_virt_sarray;
    mem->pub.access_virt_barray = access_virt_barray;
    mem->pub.free_pool = free_pool;
    mem->pub.self_destruct = self_destruct;
    mem->pub.max_memory_to_use = max_to_use;
    for (pool = 1; pool >= JPOOL_PERMANENT; pool--) {
        mem->small_list[pool] = NULL;
        mem->large_list[pool] = NULL;
    }
    mem->virt_sarray_list = NULL;
    mem->virt_barray_list = NULL;
    mem->total_space_allocated = SIZEOF(my_memory_mgr);
    cinfo->mem = &mem->pub;
    {
        char *memenv;
        if ((memenv = getenv("JPEGMEM")) != NULL) {
            char ch = 'x';
            if (sscanf(memenv, "%ld%c", &max_to_use, &ch) > 0) {
                if (ch == 'm' || ch == 'M')
                    max_to_use *= 1000L;
                mem->pub.max_memory_to_use = max_to_use * 1000L;
            }
        }
    }
}

static __forceinline void reset_marker_reader_i(j_decompress_ptr cinfo)
{
    cinfo->comp_info = NULL;
    cinfo->input_scan_number = 0;
    cinfo->unread_marker = 0;
    cinfo->marker->saw_SOI = FALSE;
    cinfo->marker->saw_SOF = FALSE;
    cinfo->marker->discarded_bytes = 0;
}

static __forceinline void jinit_marker_reader(j_decompress_ptr cinfo)
{
    int i;

    cinfo->marker = (jpeg_marker_reader *)(*cinfo->mem->alloc_small)(cinfo, JPOOL_PERMANENT, SIZEOF(jpeg_marker_reader));
    cinfo->marker->reset_marker_reader = reset_marker_reader;
    cinfo->marker->read_markers = read_markers;
    cinfo->marker->read_restart_marker = read_restart_marker;
    cinfo->marker->process_COM = skip_variable;
    for (i = 0; i < 16; i++)
        cinfo->marker->process_APPn[i] = skip_variable;
    cinfo->marker->process_APPn[0] = get_app0;
    cinfo->marker->process_APPn[14] = get_app14;
    reset_marker_reader_i(cinfo);
}

static __forceinline void jinit_input_controller(j_decompress_ptr cinfo)
{
    my_input_controller *inputctl;

    inputctl = (my_input_controller *)(*cinfo->mem->alloc_small)(cinfo, JPOOL_PERMANENT, SIZEOF(my_input_controller));
    cinfo->inputctl = (jpeg_input_controller *)inputctl;
    inputctl->pub.consume_input = consume_markers;
    inputctl->pub.reset_input_controller = reset_input_controller;
    inputctl->pub.start_input_pass = start_input_pass;
    inputctl->pub.finish_input_pass = finish_input_pass;
    inputctl->pub.has_multiple_scans = FALSE;
    inputctl->pub.eoi_reached = FALSE;
    inputctl->inheaders = TRUE;
}

// FUNCTION: LOGS 0x1005c620
void jpeg_create_decompress(j_decompress_ptr cinfo, int version, unsigned int structsize)
{
    int i;
    {
        jpeg_error_mgr *err = cinfo->err;
        MEMZERO(cinfo, SIZEOF(jpeg_decompress_struct));
        cinfo->err = err;
    }
    cinfo->is_decompressor = TRUE;
    jinit_memory_mgr(cinfo);
    cinfo->progress = NULL;
    cinfo->src = NULL;
    for (i = 0; i < NUM_QUANT_TBLS; i++)
        cinfo->quant_tbl_ptrs[i] = NULL;
    for (i = 0; i < NUM_HUFF_TBLS; i++) {
        cinfo->dc_huff_tbl_ptrs[i] = NULL;
        cinfo->ac_huff_tbl_ptrs[i] = NULL;
    }
    jinit_marker_reader(cinfo);
    jinit_input_controller(cinfo);
    cinfo->global_state = DSTATE_START;
}

// FUNCTION: LOGS 0x1005c870
boolean jpeg_finish_decompress(j_decompress_ptr cinfo)
{
    if ((cinfo->global_state == DSTATE_SCANNING || cinfo->global_state == DSTATE_RAW_OK) && !cinfo->buffered_image) {
        if (cinfo->output_scanline < cinfo->output_height)
            ERREXIT(cinfo, JERR_TOO_LITTLE_DATA);
        (*cinfo->master->finish_output_pass)(cinfo);
        cinfo->global_state = DSTATE_STOPPING;
    } else if (cinfo->global_state == DSTATE_BUFIMAGE) {
        cinfo->global_state = DSTATE_STOPPING;
    } else if (cinfo->global_state != DSTATE_STOPPING) {
        ERREXIT1(cinfo, JERR_BAD_STATE, cinfo->global_state);
    }
    while (!cinfo->inputctl->eoi_reached) {
        if ((*cinfo->inputctl->consume_input)(cinfo) == JPEG_SUSPENDED)
            return FALSE;
    }
    (*cinfo->src->term_source)(cinfo);
    jpeg_abort(cinfo);
    return TRUE;
}

static __forceinline void default_decompress_parms(j_decompress_ptr cinfo)
{
    switch (cinfo->num_components) {
    case 1:
        cinfo->jpeg_color_space = JCS_GRAYSCALE;
        cinfo->out_color_space = JCS_GRAYSCALE;
        break;
    case 3:
        if (cinfo->saw_JFIF_marker) {
            cinfo->jpeg_color_space = JCS_YCbCr;
        } else if (cinfo->saw_Adobe_marker) {
            switch (cinfo->Adobe_transform) {
            case 0:
                cinfo->jpeg_color_space = JCS_RGB;
                break;
            case 1:
                cinfo->jpeg_color_space = JCS_YCbCr;
                break;
            default:
                WARNMS1(cinfo, JWRN_ADOBE_XFORM, cinfo->Adobe_transform);
                cinfo->jpeg_color_space = JCS_YCbCr;
                break;
            }
        } else {
            int cid0 = cinfo->comp_info[0].component_id;
            int cid1 = cinfo->comp_info[1].component_id;
            int cid2 = cinfo->comp_info[2].component_id;

            if (cid0 == 1 && cid1 == 2 && cid2 == 3)
                cinfo->jpeg_color_space = JCS_YCbCr;
            else if (cid0 == 82 && cid1 == 71 && cid2 == 66)
                cinfo->jpeg_color_space = JCS_RGB;
            else {
                TRACEMS3(cinfo, 1, JTRC_UNKNOWN_IDS, cid0, cid1, cid2);
                cinfo->jpeg_color_space = JCS_YCbCr;
            }
        }
        cinfo->out_color_space = JCS_RGB;
        break;
    case 4:
        if (cinfo->saw_Adobe_marker) {
            switch (cinfo->Adobe_transform) {
            case 0:
                cinfo->jpeg_color_space = JCS_CMYK;
                break;
            case 2:
                cinfo->jpeg_color_space = JCS_YCCK;
                break;
            default:
                WARNMS1(cinfo, JWRN_ADOBE_XFORM, cinfo->Adobe_transform);
                cinfo->jpeg_color_space = JCS_YCCK;
                break;
            }
        } else {
            cinfo->jpeg_color_space = JCS_CMYK;
        }
        cinfo->out_color_space = JCS_CMYK;
        break;
    default:
        cinfo->jpeg_color_space = JCS_UNKNOWN;
        cinfo->out_color_space = JCS_UNKNOWN;
        break;
    }
    cinfo->scale_num = 1;
    cinfo->scale_denom = 1;
    cinfo->output_gamma = 1.0;
    cinfo->buffered_image = FALSE;
    cinfo->raw_data_out = FALSE;
    cinfo->dct_method = 0;
    cinfo->do_fancy_upsampling = TRUE;
    cinfo->do_block_smoothing = TRUE;
    cinfo->quantize_colors = FALSE;
    cinfo->dither_mode = 2;
    cinfo->two_pass_quantize = TRUE;
    cinfo->desired_number_of_colors = 256;
    cinfo->colormap = NULL;
    cinfo->enable_1pass_quant = FALSE;
    cinfo->enable_external_quant = FALSE;
    cinfo->enable_2pass_quant = FALSE;
}

// FUNCTION: LOGS 0x1005c950
int jpeg_consume_input(j_decompress_ptr cinfo)
{
    int retcode = JPEG_SUSPENDED;

    switch (cinfo->global_state) {
    case DSTATE_START:
        (*cinfo->inputctl->reset_input_controller)(cinfo);
        (*cinfo->src->init_source)(cinfo);
        cinfo->global_state = DSTATE_INHEADER;
    case DSTATE_INHEADER:
        retcode = (*cinfo->inputctl->consume_input)(cinfo);
        if (retcode == JPEG_REACHED_SOS) {
            default_decompress_parms(cinfo);
            cinfo->global_state = DSTATE_READY;
        }
        break;
    case DSTATE_READY:
        retcode = JPEG_REACHED_SOS;
        break;
    case DSTATE_PRELOAD:
    case DSTATE_PRESCAN:
    case DSTATE_SCANNING:
    case DSTATE_RAW_OK:
    case DSTATE_BUFIMAGE:
    case DSTATE_BUFPOST:
    case DSTATE_STOPPING:
        retcode = (*cinfo->inputctl->consume_input)(cinfo);
        break;
    default:
        ERREXIT1(cinfo, JERR_BAD_STATE, cinfo->global_state);
    }
    return retcode;
}

// FUNCTION: LOGS 0x1005cbe0
void jpeg_destroy(j_decompress_ptr cinfo)
{
    if (cinfo->mem != NULL)
        (*cinfo->mem->self_destruct)(cinfo);
    cinfo->mem = NULL;
    cinfo->global_state = 0;
}

// ---- jdapistd

// FUNCTION: LOGS 0x1005cc00
boolean output_pass_setup(j_decompress_ptr cinfo)
{
    if (cinfo->global_state != DSTATE_PRESCAN) {
        (*cinfo->master->prepare_for_output_pass)(cinfo);
        cinfo->output_scanline = 0;
        cinfo->global_state = DSTATE_PRESCAN;
    }
    while (cinfo->master->is_dummy_pass) {
        while (cinfo->output_scanline < cinfo->output_height) {
            JDIMENSION last_scanline;
            if (cinfo->progress != NULL) {
                cinfo->progress->pass_counter = (long)cinfo->output_scanline;
                cinfo->progress->pass_limit = (long)cinfo->output_height;
                (*cinfo->progress->progress_monitor)(cinfo);
            }
            last_scanline = cinfo->output_scanline;
            (*cinfo->main->process_data)(cinfo, (JSAMPARRAY)NULL, &cinfo->output_scanline, (JDIMENSION)0);
            if (cinfo->output_scanline == last_scanline)
                return FALSE;
        }
        (*cinfo->master->finish_output_pass)(cinfo);
        (*cinfo->master->prepare_for_output_pass)(cinfo);
        cinfo->output_scanline = 0;
    }
    cinfo->global_state = cinfo->raw_data_out ? DSTATE_RAW_OK : DSTATE_SCANNING;
    return TRUE;
}

// ---- jdatasrc

// FUNCTION: LOGS 0x1005ccd0
void init_source(j_decompress_ptr cinfo)
{
    my_source_mgr *src = (my_source_mgr *)cinfo->src;
    src->start_of_file = TRUE;
}

// STUB: LOGS 0x1005cce0 eax/ecx/edx rotation in the end-of-file branch
boolean fill_input_buffer(j_decompress_ptr cinfo)
{
    my_source_mgr *src = (my_source_mgr *)cinfo->src;
    unsigned int nbytes;

    nbytes = BF_FileRead(src->infile, src->buffer, INPUT_BUF_SIZE);
    if (nbytes <= 0) {
        if (src->start_of_file)
            ERREXIT(cinfo, JERR_INPUT_EMPTY);
        WARNMS(cinfo, JWRN_JPEG_EOF);
        src->buffer[0] = (JOCTET)0xFF;
        src->buffer[1] = (JOCTET)JPEG_EOI;
        nbytes = 2;
    }
    src->pub.next_input_byte = src->buffer;
    src->pub.bytes_in_buffer = nbytes;
    src->start_of_file = FALSE;
    return TRUE;
}

// FUNCTION: LOGS 0x1005cd60
void skip_input_data(j_decompress_ptr cinfo, long num_bytes)
{
    my_source_mgr *src = (my_source_mgr *)cinfo->src;

    if (num_bytes > 0) {
        while (num_bytes > (long)src->pub.bytes_in_buffer) {
            num_bytes -= (long)src->pub.bytes_in_buffer;
            (void)fill_input_buffer(cinfo);
        }
        src->pub.next_input_byte += (unsigned int)num_bytes;
        src->pub.bytes_in_buffer -= (unsigned int)num_bytes;
    }
}

// ---- jdinput

static __forceinline void per_scan_setup_i(j_decompress_ptr cinfo)
{
    int ci, mcublks, tmp;
    jpeg_component_info *compptr;

    if (cinfo->comps_in_scan == 1) {
        compptr = cinfo->cur_comp_info[0];
        cinfo->MCUs_per_row = compptr->width_in_blocks;
        cinfo->MCU_rows_in_scan = compptr->height_in_blocks;
        compptr->MCU_width = 1;
        compptr->MCU_height = 1;
        compptr->MCU_blocks = 1;
        compptr->MCU_sample_width = compptr->DCT_scaled_size;
        compptr->last_col_width = 1;
        tmp = (int)(compptr->height_in_blocks % compptr->v_samp_factor);
        if (tmp == 0)
            tmp = compptr->v_samp_factor;
        compptr->last_row_height = tmp;
        cinfo->blocks_in_MCU = 1;
        cinfo->MCU_membership[0] = 0;
    } else {
        if (cinfo->comps_in_scan <= 0 || cinfo->comps_in_scan > MAX_COMPS_IN_SCAN)
            ERREXIT2(cinfo, JERR_COMPONENT_COUNT, cinfo->comps_in_scan, MAX_COMPS_IN_SCAN);
        cinfo->MCUs_per_row = (JDIMENSION)jdiv_round_up((long)cinfo->image_width, (long)(cinfo->max_h_samp_factor * DCTSIZE));
        cinfo->MCU_rows_in_scan = (JDIMENSION)jdiv_round_up((long)cinfo->image_height, (long)(cinfo->max_v_samp_factor * DCTSIZE));
        cinfo->blocks_in_MCU = 0;
        for (ci = 0; ci < cinfo->comps_in_scan; ci++) {
            compptr = cinfo->cur_comp_info[ci];
            compptr->MCU_width = compptr->h_samp_factor;
            compptr->MCU_height = compptr->v_samp_factor;
            compptr->MCU_blocks = compptr->MCU_width * compptr->MCU_height;
            compptr->MCU_sample_width = compptr->MCU_width * compptr->DCT_scaled_size;
            tmp = (int)(compptr->width_in_blocks % compptr->MCU_width);
            if (tmp == 0)
                tmp = compptr->MCU_width;
            compptr->last_col_width = tmp;
            tmp = (int)(compptr->height_in_blocks % compptr->MCU_height);
            if (tmp == 0)
                tmp = compptr->MCU_height;
            compptr->last_row_height = tmp;
            mcublks = compptr->MCU_blocks;
            if (cinfo->blocks_in_MCU + mcublks > D_MAX_BLOCKS_IN_MCU)
                ERREXIT(cinfo, JERR_BAD_MCU_SIZE);
            while (mcublks-- > 0)
                cinfo->MCU_membership[cinfo->blocks_in_MCU++] = ci;
        }
    }
}

static __forceinline void latch_quant_tables(j_decompress_ptr cinfo)
{
    int ci, qtblno;
    jpeg_component_info *compptr;
    JQUANT_TBL *qtbl;

    for (ci = 0; ci < cinfo->comps_in_scan; ci++) {
        compptr = cinfo->cur_comp_info[ci];
        if (compptr->quant_table != NULL)
            continue;
        qtblno = compptr->quant_tbl_no;
        if (qtblno < 0 || qtblno >= NUM_QUANT_TBLS || cinfo->quant_tbl_ptrs[qtblno] == NULL)
            ERREXIT1(cinfo, JERR_NO_QUANT_TABLE, qtblno);
        qtbl = (JQUANT_TBL *)(*cinfo->mem->alloc_small)(cinfo, JPOOL_IMAGE, SIZEOF(JQUANT_TBL));
        MEMCOPY(qtbl, cinfo->quant_tbl_ptrs[qtblno], SIZEOF(JQUANT_TBL));
        compptr->quant_table = qtbl;
    }
}

// FUNCTION: LOGS 0x1005cdb0
void start_input_pass(j_decompress_ptr cinfo)
{
    per_scan_setup_i(cinfo);
    latch_quant_tables(cinfo);
    (*cinfo->entropy->start_pass)(cinfo);
    (*cinfo->coef->start_input_pass)(cinfo);
    cinfo->inputctl->consume_input = cinfo->coef->consume_data;
}

// FUNCTION: LOGS 0x1005d020
void finish_input_pass(j_decompress_ptr cinfo)
{
    cinfo->inputctl->consume_input = consume_markers;
}

#define MAX(a, b) ((a) > (b) ? (a) : (b))

static __forceinline void initial_setup(j_decompress_ptr cinfo)
{
    int ci;
    jpeg_component_info *compptr;

    if ((long)cinfo->image_height > JPEG_MAX_DIMENSION || (long)cinfo->image_width > JPEG_MAX_DIMENSION)
        ERREXIT1(cinfo, JERR_IMAGE_TOO_BIG, (unsigned int)JPEG_MAX_DIMENSION);
    if (cinfo->data_precision != 8)
        ERREXIT1(cinfo, JERR_BAD_PRECISION, cinfo->data_precision);
    if (cinfo->num_components > MAX_COMPONENTS)
        ERREXIT2(cinfo, JERR_COMPONENT_COUNT, cinfo->num_components, MAX_COMPONENTS);
    cinfo->max_h_samp_factor = 1;
    cinfo->max_v_samp_factor = 1;
    for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components; ci++, compptr++) {
        if (compptr->h_samp_factor <= 0 || compptr->h_samp_factor > MAX_SAMP_FACTOR ||
            compptr->v_samp_factor <= 0 || compptr->v_samp_factor > MAX_SAMP_FACTOR)
            ERREXIT(cinfo, JERR_BAD_SAMPLING);
        cinfo->max_h_samp_factor = MAX(cinfo->max_h_samp_factor, compptr->h_samp_factor);
        cinfo->max_v_samp_factor = MAX(cinfo->max_v_samp_factor, compptr->v_samp_factor);
    }
    cinfo->min_DCT_scaled_size = DCTSIZE;
    for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components; ci++, compptr++) {
        compptr->DCT_scaled_size = DCTSIZE;
        compptr->width_in_blocks = (JDIMENSION)jdiv_round_up(
            (long)cinfo->image_width * (long)compptr->h_samp_factor, (long)(cinfo->max_h_samp_factor * DCTSIZE));
        compptr->height_in_blocks = (JDIMENSION)jdiv_round_up(
            (long)cinfo->image_height * (long)compptr->v_samp_factor, (long)(cinfo->max_v_samp_factor * DCTSIZE));
        compptr->downsampled_width = (JDIMENSION)jdiv_round_up(
            (long)cinfo->image_width * (long)compptr->h_samp_factor, (long)cinfo->max_h_samp_factor);
        compptr->downsampled_height = (JDIMENSION)jdiv_round_up(
            (long)cinfo->image_height * (long)compptr->v_samp_factor, (long)cinfo->max_v_samp_factor);
        compptr->component_needed = TRUE;
        compptr->quant_table = NULL;
    }
    cinfo->total_iMCU_rows = (JDIMENSION)jdiv_round_up((long)cinfo->image_height, (long)(cinfo->max_v_samp_factor * DCTSIZE));
    if (cinfo->comps_in_scan < cinfo->num_components || cinfo->progressive_mode)
        cinfo->inputctl->has_multiple_scans = TRUE;
    else
        cinfo->inputctl->has_multiple_scans = FALSE;
}

static __forceinline void start_input_pass_i(j_decompress_ptr cinfo)
{
    per_scan_setup(cinfo);
    latch_quant_tables(cinfo);
    (*cinfo->entropy->start_pass)(cinfo);
    (*cinfo->coef->start_input_pass)(cinfo);
    cinfo->inputctl->consume_input = cinfo->coef->consume_data;
}

// FUNCTION: LOGS 0x1005d040
int consume_markers(j_decompress_ptr cinfo)
{
    my_input_controller *inputctl = (my_input_controller *)cinfo->inputctl;
    int val;

    if (inputctl->pub.eoi_reached)
        return JPEG_REACHED_EOI;
    val = (*cinfo->marker->read_markers)(cinfo);
    switch (val) {
    case JPEG_REACHED_SOS:
        if (inputctl->inheaders) {
            initial_setup(cinfo);
            inputctl->inheaders = FALSE;
        } else {
            if (!inputctl->pub.has_multiple_scans)
                ERREXIT(cinfo, JERR_EOI_EXPECTED);
            start_input_pass_i(cinfo);
        }
        break;
    case JPEG_REACHED_EOI:
        inputctl->pub.eoi_reached = TRUE;
        if (inputctl->inheaders) {
            if (cinfo->marker->saw_SOF)
                ERREXIT(cinfo, JERR_SOF_NO_SOS);
        } else {
            if (cinfo->output_scan_number > cinfo->input_scan_number)
                cinfo->output_scan_number = cinfo->input_scan_number;
        }
        break;
    case JPEG_SUSPENDED:
        break;
    }
    return val;
}

// FUNCTION: LOGS 0x1005d400
void per_scan_setup(j_decompress_ptr cinfo)
{
    per_scan_setup_i(cinfo);
}

// FUNCTION: LOGS 0x1005d5a0
void reset_input_controller(j_decompress_ptr cinfo)
{
    my_input_controller *inputctl = (my_input_controller *)cinfo->inputctl;

    inputctl->pub.consume_input = consume_markers;
    inputctl->pub.has_multiple_scans = FALSE;
    inputctl->pub.eoi_reached = FALSE;
    inputctl->inheaders = TRUE;
    (*cinfo->err->reset_error_mgr)(cinfo);
    (*cinfo->marker->reset_marker_reader)(cinfo);
    cinfo->coef_bits = NULL;
}

// ---- jdmarker

#define INPUT_VARS(cinfo) \
    jpeg_source_mgr *datasrc = (cinfo)->src; \
    const JOCTET *next_input_byte = datasrc->next_input_byte; \
    unsigned int bytes_in_buffer = datasrc->bytes_in_buffer
#define INPUT_SYNC(cinfo) \
    (datasrc->next_input_byte = next_input_byte, datasrc->bytes_in_buffer = bytes_in_buffer)
#define INPUT_RELOAD(cinfo) \
    (next_input_byte = datasrc->next_input_byte, bytes_in_buffer = datasrc->bytes_in_buffer)
#define MAKE_BYTE_AVAIL(cinfo, action) \
    if (bytes_in_buffer == 0) { \
        if (!(*datasrc->fill_input_buffer)(cinfo)) \
            { action; } \
        INPUT_RELOAD(cinfo); \
    } \
    bytes_in_buffer--
#define INPUT_BYTE(cinfo, V, action) \
    MAKESTMT(MAKE_BYTE_AVAIL(cinfo, action); \
             V = *next_input_byte++; )
#define INPUT_2BYTES(cinfo, V, action) \
    MAKESTMT(MAKE_BYTE_AVAIL(cinfo, action); \
             V = ((unsigned int)*next_input_byte++) << 8; \
             MAKE_BYTE_AVAIL(cinfo, action); \
             V += *next_input_byte++; )

// FUNCTION: LOGS 0x1005d5f0
boolean get_app0(j_decompress_ptr cinfo)
{
#define JFIF_LEN 14
    INT32 length;
    UINT8 b[JFIF_LEN];
    int buffi;
    INPUT_VARS(cinfo);

    INPUT_2BYTES(cinfo, length, return FALSE);
    length -= 2;
    if (length >= JFIF_LEN) {
        for (buffi = 0; buffi < JFIF_LEN; buffi++)
            INPUT_BYTE(cinfo, b[buffi], return FALSE);
        length -= JFIF_LEN;
        if (b[0] == 0x4A && b[1] == 0x46 && b[2] == 0x49 && b[3] == 0x46 && b[4] == 0) {
            if (b[5] != 1)
                WARNMS2(cinfo, JWRN_JFIF_MAJOR, b[5], b[6]);
            else if (b[6] > 2)
                TRACEMS2(cinfo, 1, JTRC_JFIF_MINOR, b[5], b[6]);
            cinfo->saw_JFIF_marker = TRUE;
            cinfo->density_unit = b[7];
            cinfo->X_density = (b[8] << 8) + b[9];
            cinfo->Y_density = (b[10] << 8) + b[11];
            TRACEMS3(cinfo, 1, JTRC_JFIF, cinfo->X_density, cinfo->Y_density, cinfo->density_unit);
            if (b[12] | b[13])
                TRACEMS2(cinfo, 1, JTRC_JFIF_THUMBNAIL, b[12], b[13]);
            if (length != ((INT32)b[12] * (INT32)b[13] * (INT32)3))
                TRACEMS1(cinfo, 1, JTRC_JFIF_BADTHUMBNAILSIZE, (int)length);
        } else {
            TRACEMS1(cinfo, 1, JTRC_APP0, (int)length + JFIF_LEN);
        }
    } else {
        TRACEMS1(cinfo, 1, JTRC_APP0, (int)length);
    }
    INPUT_SYNC(cinfo);
    if (length > 0)
        (*cinfo->src->skip_input_data)(cinfo, (long)length);
    return TRUE;
}

// FUNCTION: LOGS 0x1005d890
boolean get_app14(j_decompress_ptr cinfo)
{
#define ADOBE_LEN 12
    INT32 length;
    UINT8 b[ADOBE_LEN];
    int buffi;
    unsigned int version, flags0, flags1, transform;
    INPUT_VARS(cinfo);

    INPUT_2BYTES(cinfo, length, return FALSE);
    length -= 2;
    if (length >= ADOBE_LEN) {
        for (buffi = 0; buffi < ADOBE_LEN; buffi++)
            INPUT_BYTE(cinfo, b[buffi], return FALSE);
        length -= ADOBE_LEN;
        if (b[0] == 0x41 && b[1] == 0x64 && b[2] == 0x6F && b[3] == 0x62 && b[4] == 0x65) {
            version = (b[5] << 8) + b[6];
            flags0 = (b[7] << 8) + b[8];
            flags1 = (b[9] << 8) + b[10];
            transform = b[11];
            TRACEMS4(cinfo, 1, JTRC_ADOBE, version, flags0, flags1, transform);
            cinfo->saw_Adobe_marker = TRUE;
            cinfo->Adobe_transform = (UINT8)transform;
        } else {
            TRACEMS1(cinfo, 1, JTRC_APP14, (int)length + ADOBE_LEN);
        }
    } else {
        TRACEMS1(cinfo, 1, JTRC_APP14, (int)length);
    }
    INPUT_SYNC(cinfo);
    if (length > 0)
        (*cinfo->src->skip_input_data)(cinfo, (long)length);
    return TRUE;
}

static __forceinline boolean skip_variable_i(j_decompress_ptr cinfo)
{
    INT32 length;
    INPUT_VARS(cinfo);

    INPUT_2BYTES(cinfo, length, return FALSE);
    TRACEMS2(cinfo, 1, JTRC_MISC_MARKER, cinfo->unread_marker, (int)length);
    INPUT_SYNC(cinfo);
    (*cinfo->src->skip_input_data)(cinfo, (long)length - 2L);
    return TRUE;
}

// FUNCTION: LOGS 0x1005da60
boolean skip_variable(j_decompress_ptr cinfo)
{
    return skip_variable_i(cinfo);
}

static __forceinline boolean get_soi(j_decompress_ptr cinfo)
{
    int i;

    TRACEMS(cinfo, 1, JTRC_SOI);
    if (cinfo->marker->saw_SOI)
        ERREXIT(cinfo, JERR_SOI_DUPLICATE);
    for (i = 0; i < NUM_ARITH_TBLS; i++) {
        cinfo->arith_dc_L[i] = 0;
        cinfo->arith_dc_U[i] = 1;
        cinfo->arith_ac_K[i] = 5;
    }
    cinfo->restart_interval = 0;
    cinfo->jpeg_color_space = JCS_UNKNOWN;
    cinfo->CCIR601_sampling = FALSE;
    cinfo->saw_JFIF_marker = FALSE;
    cinfo->density_unit = 0;
    cinfo->X_density = 1;
    cinfo->Y_density = 1;
    cinfo->saw_Adobe_marker = FALSE;
    cinfo->Adobe_transform = 0;
    cinfo->marker->saw_SOI = TRUE;
    return TRUE;
}

static __forceinline boolean get_dac(j_decompress_ptr cinfo)
{
    INT32 length;
    int index, val;
    INPUT_VARS(cinfo);

    INPUT_2BYTES(cinfo, length, return FALSE);
    length -= 2;
    while (length > 0) {
        INPUT_BYTE(cinfo, index, return FALSE);
        INPUT_BYTE(cinfo, val, return FALSE);
        length -= 2;
        TRACEMS2(cinfo, 1, JTRC_DAC, index, val);
        if (index < 0 || index >= (2 * NUM_ARITH_TBLS))
            ERREXIT1(cinfo, JERR_DAC_INDEX, index);
        if (index >= NUM_ARITH_TBLS) {
            cinfo->arith_ac_K[index - NUM_ARITH_TBLS] = (UINT8)val;
        } else {
            cinfo->arith_dc_L[index] = (UINT8)(val & 0x0F);
            cinfo->arith_dc_U[index] = (UINT8)(val >> 4);
            if (cinfo->arith_dc_L[index] > cinfo->arith_dc_U[index])
                ERREXIT1(cinfo, JERR_DAC_VALUE, val);
        }
    }
    INPUT_SYNC(cinfo);
    return TRUE;
}

static __forceinline boolean first_marker(j_decompress_ptr cinfo)
{
    int c, c2;
    INPUT_VARS(cinfo);

    INPUT_BYTE(cinfo, c, return FALSE);
    INPUT_BYTE(cinfo, c2, return FALSE);
    if (c != 0xFF || c2 != 0xD8)
        ERREXIT2(cinfo, JERR_NO_SOI, c, c2);
    cinfo->unread_marker = c2;
    INPUT_SYNC(cinfo);
    return TRUE;
}

// FUNCTION: LOGS 0x1005db10
int read_markers(j_decompress_ptr cinfo)
{
    for (;;) {
        if (cinfo->unread_marker == 0) {
            if (!cinfo->marker->saw_SOI) {
                if (!first_marker(cinfo))
                    return JPEG_SUSPENDED;
            } else {
                if (!next_marker(cinfo))
                    return JPEG_SUSPENDED;
            }
        }
        switch (cinfo->unread_marker) {
        case 0xd8:
            if (!get_soi(cinfo))
                return JPEG_SUSPENDED;
            break;
        case 0xc0:
        case 0xc1:
            if (!get_sof(cinfo, FALSE, FALSE))
                return JPEG_SUSPENDED;
            break;
        case 0xc2:
            if (!get_sof(cinfo, TRUE, FALSE))
                return JPEG_SUSPENDED;
            break;
        case 0xc9:
            if (!get_sof(cinfo, FALSE, TRUE))
                return JPEG_SUSPENDED;
            break;
        case 0xca:
            if (!get_sof(cinfo, TRUE, TRUE))
                return JPEG_SUSPENDED;
            break;
        case 0xc3:
        case 0xc5:
        case 0xc6:
        case 0xc7:
        case 0xc8:
        case 0xcb:
        case 0xcd:
        case 0xce:
        case 0xcf:
            ERREXIT1(cinfo, JERR_SOF_UNSUPPORTED, cinfo->unread_marker);
            break;
        case 0xda:
            if (!get_sos(cinfo))
                return JPEG_SUSPENDED;
            cinfo->unread_marker = 0;
            return JPEG_REACHED_SOS;
        case 0xd9:
            TRACEMS(cinfo, 1, JTRC_EOI);
            cinfo->unread_marker = 0;
            return JPEG_REACHED_EOI;
        case 0xcc:
            if (!get_dac(cinfo))
                return JPEG_SUSPENDED;
            break;
        case 0xc4:
            if (!get_dht(cinfo))
                return JPEG_SUSPENDED;
            break;
        case 0xdb:
            if (!get_dqt(cinfo))
                return JPEG_SUSPENDED;
            break;
        case 0xdd:
            if (!get_dri(cinfo))
                return JPEG_SUSPENDED;
            break;
        case 0xe0: case 0xe1: case 0xe2: case 0xe3: case 0xe4: case 0xe5: case 0xe6: case 0xe7:
        case 0xe8: case 0xe9: case 0xea: case 0xeb: case 0xec: case 0xed: case 0xee: case 0xef:
            if (!(*cinfo->marker->process_APPn[cinfo->unread_marker - 0xe0])(cinfo))
                return JPEG_SUSPENDED;
            break;
        case 0xfe:
            if (!(*cinfo->marker->process_COM)(cinfo))
                return JPEG_SUSPENDED;
            break;
        case 0xd0: case 0xd1: case 0xd2: case 0xd3: case 0xd4: case 0xd5: case 0xd6: case 0xd7:
        case 0x01:
            TRACEMS1(cinfo, 1, JTRC_PARMLESS_MARKER, cinfo->unread_marker);
            break;
        case 0xdc:
            if (!skip_variable(cinfo))
                return JPEG_SUSPENDED;
            break;
        default:
            ERREXIT1(cinfo, JERR_UNKNOWN_MARKER, cinfo->unread_marker);
            break;
        }
        cinfo->unread_marker = 0;
    }
}

// FUNCTION: LOGS 0x1005e100
boolean get_sof(j_decompress_ptr cinfo, boolean is_prog, boolean is_arith)
{
    INT32 length;
    int c, ci;
    jpeg_component_info *compptr;
    INPUT_VARS(cinfo);

    cinfo->progressive_mode = is_prog;
    cinfo->arith_code = is_arith;
    INPUT_2BYTES(cinfo, length, return FALSE);
    INPUT_BYTE(cinfo, cinfo->data_precision, return FALSE);
    INPUT_2BYTES(cinfo, cinfo->image_height, return FALSE);
    INPUT_2BYTES(cinfo, cinfo->image_width, return FALSE);
    INPUT_BYTE(cinfo, cinfo->num_components, return FALSE);
    length -= 8;
    TRACEMS4(cinfo, 1, JTRC_SOF, cinfo->unread_marker, (int)cinfo->image_width, (int)cinfo->image_height, cinfo->num_components);
    if (cinfo->marker->saw_SOF)
        ERREXIT(cinfo, JERR_SOF_DUPLICATE);
    if (cinfo->image_height <= 0 || cinfo->image_width <= 0 || cinfo->num_components <= 0)
        ERREXIT(cinfo, JERR_EMPTY_IMAGE);
    if (length != (cinfo->num_components * 3))
        ERREXIT(cinfo, JERR_BAD_LENGTH);
    if (cinfo->comp_info == NULL)
        cinfo->comp_info = (jpeg_component_info *)(*cinfo->mem->alloc_small)(cinfo, JPOOL_IMAGE,
            cinfo->num_components * SIZEOF(jpeg_component_info));
    for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components; ci++, compptr++) {
        compptr->component_index = ci;
        INPUT_BYTE(cinfo, compptr->component_id, return FALSE);
        INPUT_BYTE(cinfo, c, return FALSE);
        compptr->h_samp_factor = (c >> 4) & 15;
        compptr->v_samp_factor = (c) & 15;
        INPUT_BYTE(cinfo, compptr->quant_tbl_no, return FALSE);
        TRACEMS4(cinfo, 1, JTRC_SOF_COMPONENT, compptr->component_id, compptr->h_samp_factor, compptr->v_samp_factor,
            compptr->quant_tbl_no);
    }
    cinfo->marker->saw_SOF = TRUE;
    INPUT_SYNC(cinfo);
    return TRUE;
}

// FUNCTION: LOGS 0x1005e430
boolean get_sos(j_decompress_ptr cinfo)
{
    INT32 length;
    int i, ci, n, c, cc;
    jpeg_component_info *compptr;
    INPUT_VARS(cinfo);

    if (!cinfo->marker->saw_SOF)
        ERREXIT(cinfo, JERR_SOS_NO_SOF);
    INPUT_2BYTES(cinfo, length, return FALSE);
    INPUT_BYTE(cinfo, n, return FALSE);
    if (length != (n * 2 + 6) || n < 1 || n > MAX_COMPS_IN_SCAN)
        ERREXIT(cinfo, JERR_BAD_LENGTH);
    TRACEMS1(cinfo, 1, JTRC_SOS, n);
    cinfo->comps_in_scan = n;
    for (i = 0; i < n; i++) {
        INPUT_BYTE(cinfo, cc, return FALSE);
        INPUT_BYTE(cinfo, c, return FALSE);
        for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components; ci++, compptr++) {
            if (cc == compptr->component_id)
                goto id_found;
        }
        ERREXIT1(cinfo, JERR_BAD_COMPONENT_ID, cc);
    id_found:
        cinfo->cur_comp_info[i] = compptr;
        compptr->dc_tbl_no = (c >> 4) & 15;
        compptr->ac_tbl_no = (c) & 15;
        TRACEMS3(cinfo, 1, JTRC_SOS_COMPONENT, cc, compptr->dc_tbl_no, compptr->ac_tbl_no);
    }
    INPUT_BYTE(cinfo, c, return FALSE);
    cinfo->Ss = c;
    INPUT_BYTE(cinfo, c, return FALSE);
    cinfo->Se = c;
    INPUT_BYTE(cinfo, c, return FALSE);
    cinfo->Ah = (c >> 4) & 15;
    cinfo->Al = (c) & 15;
    TRACEMS4(cinfo, 1, JTRC_SOS_PARAMS, cinfo->Ss, cinfo->Se, cinfo->Ah, cinfo->Al);
    cinfo->marker->next_restart_num = 0;
    cinfo->input_scan_number++;
    INPUT_SYNC(cinfo);
    return TRUE;
}

static __forceinline JQUANT_TBL *jpeg_alloc_quant_table(j_decompress_ptr cinfo)
{
    JQUANT_TBL *tbl;

    tbl = (JQUANT_TBL *)(*cinfo->mem->alloc_small)(cinfo, JPOOL_PERMANENT, SIZEOF(JQUANT_TBL));
    tbl->sent_table = FALSE;
    return tbl;
}

static __forceinline JHUFF_TBL *jpeg_alloc_huff_table(j_decompress_ptr cinfo)
{
    JHUFF_TBL *tbl;

    tbl = (JHUFF_TBL *)(*cinfo->mem->alloc_small)(cinfo, JPOOL_PERMANENT, SIZEOF(JHUFF_TBL));
    tbl->sent_table = FALSE;
    return tbl;
}

// FUNCTION: LOGS 0x1005e750
boolean get_dht(j_decompress_ptr cinfo)
{
    INT32 length;
    UINT8 bits[17];
    UINT8 huffval[256];
    int i, index, count;
    JHUFF_TBL **htblptr;
    INPUT_VARS(cinfo);

    INPUT_2BYTES(cinfo, length, return FALSE);
    length -= 2;
    while (length > 0) {
        INPUT_BYTE(cinfo, index, return FALSE);
        TRACEMS1(cinfo, 1, JTRC_DHT, index);
        bits[0] = 0;
        count = 0;
        for (i = 1; i <= 16; i++) {
            INPUT_BYTE(cinfo, bits[i], return FALSE);
            count += bits[i];
        }
        length -= 1 + 16;
        TRACEMS8(cinfo, 2, JTRC_HUFFBITS, bits[1], bits[2], bits[3], bits[4], bits[5], bits[6], bits[7], bits[8]);
        TRACEMS8(cinfo, 2, JTRC_HUFFBITS, bits[9], bits[10], bits[11], bits[12], bits[13], bits[14], bits[15], bits[16]);
        if (count > 256 || ((INT32)count) > length)
            ERREXIT(cinfo, JERR_DHT_COUNTS);
        for (i = 0; i < count; i++)
            INPUT_BYTE(cinfo, huffval[i], return FALSE);
        length -= count;
        if (index & 0x10) {
            index -= 0x10;
            htblptr = &cinfo->ac_huff_tbl_ptrs[index];
        } else {
            htblptr = &cinfo->dc_huff_tbl_ptrs[index];
        }
        if (index < 0 || index >= NUM_HUFF_TBLS)
            ERREXIT1(cinfo, JERR_DHT_INDEX, index);
        if (*htblptr == NULL)
            *htblptr = jpeg_alloc_huff_table(cinfo);
        MEMCOPY((*htblptr)->bits, bits, SIZEOF((*htblptr)->bits));
        MEMCOPY((*htblptr)->huffval, huffval, SIZEOF((*htblptr)->huffval));
    }
    INPUT_SYNC(cinfo);
    return TRUE;
}

// FUNCTION: LOGS 0x1005eab0
boolean get_dqt(j_decompress_ptr cinfo)
{
    INT32 length;
    int n, i, prec;
    unsigned int tmp;
    JQUANT_TBL *quant_ptr;
    INPUT_VARS(cinfo);

    INPUT_2BYTES(cinfo, length, return FALSE);
    length -= 2;
    while (length > 0) {
        INPUT_BYTE(cinfo, n, return FALSE);
        prec = n >> 4;
        n &= 0x0F;
        TRACEMS2(cinfo, 1, JTRC_DQT, n, prec);
        if (n >= NUM_QUANT_TBLS)
            ERREXIT1(cinfo, JERR_DQT_INDEX, n);
        if (cinfo->quant_tbl_ptrs[n] == NULL)
            cinfo->quant_tbl_ptrs[n] = jpeg_alloc_quant_table(cinfo);
        quant_ptr = cinfo->quant_tbl_ptrs[n];
        for (i = 0; i < DCTSIZE2; i++) {
            if (prec)
                INPUT_2BYTES(cinfo, tmp, return FALSE);
            else
                INPUT_BYTE(cinfo, tmp, return FALSE);
            quant_ptr->quantval[g_10160840[i]] = (UINT16)tmp;
        }
        if (cinfo->err->trace_level >= 2) {
            for (i = 0; i < DCTSIZE2; i += 8) {
                TRACEMS8(cinfo, 2, JTRC_QUANTVALS, quant_ptr->quantval[i], quant_ptr->quantval[i + 1],
                    quant_ptr->quantval[i + 2], quant_ptr->quantval[i + 3], quant_ptr->quantval[i + 4],
                    quant_ptr->quantval[i + 5], quant_ptr->quantval[i + 6], quant_ptr->quantval[i + 7]);
            }
        }
        length -= DCTSIZE2 + 1;
        if (prec)
            length -= DCTSIZE2;
    }
    INPUT_SYNC(cinfo);
    return TRUE;
}

// FUNCTION: LOGS 0x1005ed20
boolean get_dri(j_decompress_ptr cinfo)
{
    INT32 length;
    unsigned int tmp;
    INPUT_VARS(cinfo);

    INPUT_2BYTES(cinfo, length, return FALSE);
    if (length != 4)
        ERREXIT(cinfo, JERR_BAD_LENGTH);
    INPUT_2BYTES(cinfo, tmp, return FALSE);
    TRACEMS1(cinfo, 1, JTRC_DRI, tmp);
    cinfo->restart_interval = tmp;
    INPUT_SYNC(cinfo);
    return TRUE;
}

// FUNCTION: LOGS 0x1005ee10
boolean next_marker(j_decompress_ptr cinfo)
{
    int c;
    INPUT_VARS(cinfo);

    for (;;) {
        INPUT_BYTE(cinfo, c, return FALSE);
        while (c != 0xFF) {
            cinfo->marker->discarded_bytes++;
            INPUT_SYNC(cinfo);
            INPUT_BYTE(cinfo, c, return FALSE);
        }
        do {
            INPUT_BYTE(cinfo, c, return FALSE);
        } while (c == 0xFF);
        if (c != 0)
            break;
        cinfo->marker->discarded_bytes += 2;
        INPUT_SYNC(cinfo);
    }
    if (cinfo->marker->discarded_bytes != 0) {
        WARNMS2(cinfo, JWRN_EXTRANEOUS_DATA, cinfo->marker->discarded_bytes, c);
        cinfo->marker->discarded_bytes = 0;
    }
    cinfo->unread_marker = c;
    INPUT_SYNC(cinfo);
    return TRUE;
}

// FUNCTION: LOGS 0x1005ef20
boolean read_restart_marker(j_decompress_ptr cinfo)
{
    if (cinfo->unread_marker == 0) {
        if (!next_marker(cinfo))
            return FALSE;
    }
    if (cinfo->unread_marker == ((int)JPEG_RST0 + cinfo->marker->next_restart_num)) {
        TRACEMS1(cinfo, 3, JTRC_RST, cinfo->marker->next_restart_num);
        cinfo->unread_marker = 0;
    } else {
        if (!(*cinfo->src->resync_to_restart)(cinfo, cinfo->marker->next_restart_num))
            return FALSE;
    }
    cinfo->marker->next_restart_num = (cinfo->marker->next_restart_num + 1) & 7;
    return TRUE;
}

// FUNCTION: LOGS 0x1005efb0
boolean jpeg_resync_to_restart(j_decompress_ptr cinfo, int desired)
{
    int marker = cinfo->unread_marker;
    int action = 1;

    WARNMS2(cinfo, JWRN_MUST_RESYNC, marker, desired);
    for (;;) {
        if (marker < 0xc0)
            action = 2;
        else if (marker < 0xd0 || marker > 0xd7)
            action = 3;
        else {
            if (marker == ((int)0xd0 + ((desired + 1) & 7)) || marker == ((int)0xd0 + ((desired + 2) & 7)))
                action = 3;
            else if (marker == ((int)0xd0 + ((desired - 1) & 7)) || marker == ((int)0xd0 + ((desired - 2) & 7)))
                action = 2;
            else
                action = 1;
        }
        TRACEMS2(cinfo, 4, JTRC_RECOVERY_ACTION, marker, action);
        switch (action) {
        case 1:
            cinfo->unread_marker = 0;
            return TRUE;
        case 2:
            if (!next_marker(cinfo))
                return FALSE;
            marker = cinfo->unread_marker;
            break;
        case 3:
            return TRUE;
        }
    }
}

// FUNCTION: LOGS 0x1005f0b0
void reset_marker_reader(j_decompress_ptr cinfo)
{
    reset_marker_reader_i(cinfo);
}

// ---- jdmaster

static __forceinline void prepare_range_limit_table(j_decompress_ptr cinfo)
{
    JSAMPLE *table;
    int i;

    table = (JSAMPLE *)(*cinfo->mem->alloc_small)(cinfo, JPOOL_IMAGE, (5 * (MAXJSAMPLE + 1) + CENTERJSAMPLE) * SIZEOF(JSAMPLE));
    table += (MAXJSAMPLE + 1);
    cinfo->sample_range_limit = table;
    MEMZERO(table - (MAXJSAMPLE + 1), (MAXJSAMPLE + 1) * SIZEOF(JSAMPLE));
    for (i = 0; i <= MAXJSAMPLE; i++)
        table[i] = (JSAMPLE)i;
    table += CENTERJSAMPLE;
    for (i = CENTERJSAMPLE; i < 2 * (MAXJSAMPLE + 1); i++)
        table[i] = MAXJSAMPLE;
    MEMZERO(table + (2 * (MAXJSAMPLE + 1)), (2 * (MAXJSAMPLE + 1) - CENTERJSAMPLE) * SIZEOF(JSAMPLE));
    MEMCOPY(table + (4 * (MAXJSAMPLE + 1) - CENTERJSAMPLE), cinfo->sample_range_limit, CENTERJSAMPLE * SIZEOF(JSAMPLE));
}

static __forceinline void master_selection(j_decompress_ptr cinfo)
{
    my_decomp_master *master = (my_decomp_master *)cinfo->master;
    boolean use_c_buffer;

    jpeg_calc_output_dimensions(cinfo);
    prepare_range_limit_table(cinfo);
    master->pass_number = 0;
    master->using_merged_upsample = use_merged_upsample(cinfo);
    master->quantizer_1pass = NULL;
    master->quantizer_2pass = NULL;
    if (!cinfo->quantize_colors || !cinfo->buffered_image) {
        cinfo->enable_1pass_quant = FALSE;
        cinfo->enable_external_quant = FALSE;
        cinfo->enable_2pass_quant = FALSE;
    }
    if (cinfo->quantize_colors) {
        if (cinfo->raw_data_out)
            ERREXIT(cinfo, JERR_NOTIMPL);
        if (cinfo->out_color_components != 3) {
            cinfo->enable_1pass_quant = TRUE;
            cinfo->enable_external_quant = FALSE;
            cinfo->enable_2pass_quant = FALSE;
            cinfo->colormap = NULL;
        } else if (cinfo->colormap != NULL) {
            cinfo->enable_external_quant = TRUE;
        } else if (cinfo->two_pass_quantize) {
            cinfo->enable_2pass_quant = TRUE;
        } else {
            cinfo->enable_1pass_quant = TRUE;
        }
        if (cinfo->enable_1pass_quant) {
            jinit_1pass_quantizer(cinfo);
            master->quantizer_1pass = cinfo->cquantize;
        }
        if (cinfo->enable_2pass_quant || cinfo->enable_external_quant) {
            jinit_2pass_quantizer(cinfo);
            master->quantizer_2pass = cinfo->cquantize;
        }
    }
    if (!cinfo->raw_data_out) {
        if (master->using_merged_upsample) {
            jinit_merged_upsampler(cinfo);
        } else {
            jinit_color_deconverter(cinfo);
            jinit_upsampler(cinfo);
        }
        jinit_d_post_controller(cinfo, cinfo->enable_2pass_quant);
    }
    jinit_inverse_dct(cinfo);
    if (cinfo->arith_code) {
        ERREXIT(cinfo, JERR_ARITH_NOTIMPL);
    } else {
        if (cinfo->progressive_mode)
            jinit_phuff_decoder(cinfo);
        else
            jinit_huff_decoder(cinfo);
    }
    use_c_buffer = cinfo->inputctl->has_multiple_scans || cinfo->buffered_image;
    jinit_d_coef_controller(cinfo, use_c_buffer);
    if (!cinfo->raw_data_out)
        jinit_d_main_controller(cinfo, FALSE);
    (*cinfo->mem->realize_virt_arrays)(cinfo);
    (*cinfo->inputctl->start_input_pass)(cinfo);
    if (cinfo->progress != NULL && !cinfo->buffered_image && cinfo->inputctl->has_multiple_scans) {
        int nscans;
        if (cinfo->progressive_mode)
            nscans = 2 + 3 * cinfo->num_components;
        else
            nscans = cinfo->num_components;
        cinfo->progress->pass_counter = 0L;
        cinfo->progress->pass_limit = (long)cinfo->total_iMCU_rows * nscans;
        cinfo->progress->completed_passes = 0;
        cinfo->progress->total_passes = (cinfo->enable_2pass_quant ? 3 : 2);
        master->pass_number++;
    }
}

// FUNCTION: LOGS 0x1005f0f0
void jinit_master_decompress(j_decompress_ptr cinfo)
{
    my_decomp_master *master;

    master = (my_decomp_master *)(*cinfo->mem->alloc_small)(cinfo, JPOOL_IMAGE, SIZEOF(my_decomp_master));
    cinfo->master = (jpeg_decomp_master *)master;
    master->pub.prepare_for_output_pass = prepare_for_output_pass;
    master->pub.finish_output_pass = finish_output_pass;
    master->pub.is_dummy_pass = FALSE;
    master_selection(cinfo);
}

// ---- jdcoefct

// FUNCTION: LOGS 0x1005f360
void jinit_d_coef_controller(j_decompress_ptr cinfo, boolean need_full_buffer)
{
    my_coef_ptr coef;

    coef = (my_coef_ptr)(*cinfo->mem->alloc_small)(cinfo, JPOOL_IMAGE, SIZEOF(my_coef_controller));
    cinfo->coef = (jpeg_d_coef_controller *)coef;
    coef->pub.start_input_pass = coef_start_input_pass;
    coef->pub.start_output_pass = coef_start_output_pass;
    coef->coef_bits_latch = NULL;
    if (need_full_buffer) {
        int ci, access_rows;
        jpeg_component_info *compptr;

        for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components; ci++, compptr++) {
            access_rows = compptr->v_samp_factor;
            if (cinfo->progressive_mode)
                access_rows *= 3;
            coef->whole_image[ci] = (*cinfo->mem->request_virt_barray)(cinfo, JPOOL_IMAGE, TRUE,
                (JDIMENSION)jround_up((long)compptr->width_in_blocks, (long)compptr->h_samp_factor),
                (JDIMENSION)jround_up((long)compptr->height_in_blocks, (long)compptr->v_samp_factor),
                (JDIMENSION)access_rows);
        }
        coef->pub.consume_data = consume_data;
        coef->pub.decompress_data = decompress_data;
        coef->pub.coef_arrays = coef->whole_image;
    } else {
        JBLOCKROW buffer;
        int i;

        buffer = (JBLOCKROW)(*cinfo->mem->alloc_large)(cinfo, JPOOL_IMAGE, D_MAX_BLOCKS_IN_MCU * SIZEOF(JBLOCK));
        for (i = 0; i < D_MAX_BLOCKS_IN_MCU; i++)
            coef->MCU_buffer[i] = buffer + i;
        coef->pub.consume_data = dummy_consume_data;
        coef->pub.decompress_data = decompress_onepass;
        coef->pub.coef_arrays = NULL;
    }
}

static __forceinline void start_iMCU_row(j_decompress_ptr cinfo)
{
    my_coef_ptr coef = (my_coef_ptr)cinfo->coef;

    if (cinfo->comps_in_scan > 1) {
        coef->MCU_rows_per_iMCU_row = 1;
    } else {
        if (cinfo->input_iMCU_row < (cinfo->total_iMCU_rows - 1))
            coef->MCU_rows_per_iMCU_row = cinfo->cur_comp_info[0]->v_samp_factor;
        else
            coef->MCU_rows_per_iMCU_row = cinfo->cur_comp_info[0]->last_row_height;
    }
    coef->MCU_ctr = 0;
    coef->MCU_vert_offset = 0;
}

// FUNCTION: LOGS 0x1005f4a0
void coef_start_input_pass(j_decompress_ptr cinfo)
{
    cinfo->input_iMCU_row = 0;
    start_iMCU_row(cinfo);
}

#define SAVED_COEFS 6
#define Q01_POS 1
#define Q10_POS 8
#define Q20_POS 16
#define Q11_POS 9
#define Q02_POS 2

static __forceinline boolean smoothing_ok(j_decompress_ptr cinfo)
{
    my_coef_ptr coef = (my_coef_ptr)cinfo->coef;
    boolean smoothing_useful = FALSE;
    int ci, coefi;
    jpeg_component_info *compptr;
    JQUANT_TBL *qtable;
    int *coef_bits;
    int *coef_bits_latch;

    if (!cinfo->progressive_mode || cinfo->coef_bits == NULL)
        return FALSE;
    if (coef->coef_bits_latch == NULL)
        coef->coef_bits_latch = (int *)(*cinfo->mem->alloc_small)(cinfo, JPOOL_IMAGE,
            cinfo->num_components * (SAVED_COEFS * SIZEOF(int)));
    coef_bits_latch = coef->coef_bits_latch;
    for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components; ci++, compptr++) {
        if ((qtable = compptr->quant_table) == NULL)
            return FALSE;
        if (qtable->quantval[0] == 0 || qtable->quantval[Q01_POS] == 0 || qtable->quantval[Q10_POS] == 0 ||
            qtable->quantval[Q20_POS] == 0 || qtable->quantval[Q11_POS] == 0 || qtable->quantval[Q02_POS] == 0)
            return FALSE;
        coef_bits = cinfo->coef_bits[ci];
        if (coef_bits[0] < 0)
            return FALSE;
        for (coefi = 1; coefi <= 5; coefi++) {
            coef_bits_latch[coefi] = coef_bits[coefi];
            if (coef_bits[coefi] != 0)
                smoothing_useful = TRUE;
        }
        coef_bits_latch += SAVED_COEFS;
    }
    return smoothing_useful;
}

// FUNCTION: LOGS 0x1005f500
void coef_start_output_pass(j_decompress_ptr cinfo)
{
    my_coef_ptr coef = (my_coef_ptr)cinfo->coef;

    if (coef->pub.coef_arrays != NULL) {
        if (cinfo->do_block_smoothing && smoothing_ok(cinfo))
            coef->pub.decompress_data = decompress_smooth_data;
        else
            coef->pub.decompress_data = decompress_data;
    }
    cinfo->output_iMCU_row = 0;
}

// FUNCTION: LOGS 0x1005f690
int decompress_onepass(j_decompress_ptr cinfo, JSAMPIMAGE output_buf)
{
    my_coef_ptr coef = (my_coef_ptr)cinfo->coef;
    JDIMENSION MCU_col_num;
    JDIMENSION last_MCU_col = cinfo->MCUs_per_row - 1;
    JDIMENSION last_iMCU_row = cinfo->total_iMCU_rows - 1;
    int blkn, ci, xindex, yindex, yoffset, useful_width;
    JSAMPARRAY output_ptr;
    JDIMENSION start_col, output_col;
    jpeg_component_info *compptr;
    inverse_DCT_method_ptr inverse_DCT;

    for (yoffset = coef->MCU_vert_offset; yoffset < coef->MCU_rows_per_iMCU_row; yoffset++) {
        for (MCU_col_num = coef->MCU_ctr; MCU_col_num <= last_MCU_col; MCU_col_num++) {
            MEMZERO(coef->MCU_buffer[0], cinfo->blocks_in_MCU * SIZEOF(JBLOCK));
            if (!(*cinfo->entropy->decode_mcu)(cinfo, coef->MCU_buffer)) {
                coef->MCU_vert_offset = yoffset;
                coef->MCU_ctr = MCU_col_num;
                return JPEG_SUSPENDED;
            }
            blkn = 0;
            for (ci = 0; ci < cinfo->comps_in_scan; ci++) {
                compptr = cinfo->cur_comp_info[ci];
                if (!compptr->component_needed) {
                    blkn += compptr->MCU_blocks;
                    continue;
                }
                inverse_DCT = cinfo->idct->inverse_DCT[compptr->component_index];
                useful_width = (MCU_col_num < last_MCU_col) ? compptr->MCU_width : compptr->last_col_width;
                output_ptr = output_buf[ci] + yoffset * compptr->DCT_scaled_size;
                start_col = MCU_col_num * compptr->MCU_sample_width;
                for (yindex = 0; yindex < compptr->MCU_height; yindex++) {
                    if (cinfo->input_iMCU_row < last_iMCU_row || yoffset + yindex < compptr->last_row_height) {
                        output_col = start_col;
                        for (xindex = 0; xindex < useful_width; xindex++) {
                            (*inverse_DCT)(cinfo, compptr, (JCOEFPTR)coef->MCU_buffer[blkn + xindex], output_ptr, output_col);
                            output_col += compptr->DCT_scaled_size;
                        }
                    }
                    blkn += compptr->MCU_width;
                    output_ptr += compptr->DCT_scaled_size;
                }
            }
        }
        coef->MCU_ctr = 0;
    }
    cinfo->output_iMCU_row++;
    if (++(cinfo->input_iMCU_row) < cinfo->total_iMCU_rows) {
        start_iMCU_row(cinfo);
        return JPEG_ROW_COMPLETED;
    }
    (*cinfo->inputctl->finish_input_pass)(cinfo);
    return JPEG_SCAN_COMPLETED;
}

// FUNCTION: LOGS 0x1005f940
int consume_data(j_decompress_ptr cinfo)
{
    my_coef_ptr coef = (my_coef_ptr)cinfo->coef;
    JDIMENSION MCU_col_num;
    int blkn, ci, xindex, yindex, yoffset;
    JDIMENSION start_col;
    JBLOCKARRAY buffer[MAX_COMPS_IN_SCAN];
    JBLOCKROW buffer_ptr;
    jpeg_component_info *compptr;

    for (ci = 0; ci < cinfo->comps_in_scan; ci++) {
        compptr = cinfo->cur_comp_info[ci];
        buffer[ci] = (*cinfo->mem->access_virt_barray)(cinfo, coef->whole_image[compptr->component_index],
            cinfo->input_iMCU_row * compptr->v_samp_factor, (JDIMENSION)compptr->v_samp_factor, TRUE);
    }
    for (yoffset = coef->MCU_vert_offset; yoffset < coef->MCU_rows_per_iMCU_row; yoffset++) {
        for (MCU_col_num = coef->MCU_ctr; MCU_col_num < cinfo->MCUs_per_row; MCU_col_num++) {
            blkn = 0;
            for (ci = 0; ci < cinfo->comps_in_scan; ci++) {
                compptr = cinfo->cur_comp_info[ci];
                start_col = MCU_col_num * compptr->MCU_width;
                for (yindex = 0; yindex < compptr->MCU_height; yindex++) {
                    buffer_ptr = buffer[ci][yindex + yoffset] + start_col;
                    for (xindex = 0; xindex < compptr->MCU_width; xindex++)
                        coef->MCU_buffer[blkn++] = buffer_ptr++;
                }
            }
            if (!(*cinfo->entropy->decode_mcu)(cinfo, coef->MCU_buffer)) {
                coef->MCU_vert_offset = yoffset;
                coef->MCU_ctr = MCU_col_num;
                return JPEG_SUSPENDED;
            }
        }
        coef->MCU_ctr = 0;
    }
    if (++(cinfo->input_iMCU_row) < cinfo->total_iMCU_rows) {
        start_iMCU_row(cinfo);
        return JPEG_ROW_COMPLETED;
    }
    (*cinfo->inputctl->finish_input_pass)(cinfo);
    return JPEG_SCAN_COMPLETED;
}

// FUNCTION: LOGS 0x1005fbb0
int decompress_data(j_decompress_ptr cinfo, JSAMPIMAGE output_buf)
{
    my_coef_ptr coef = (my_coef_ptr)cinfo->coef;
    JDIMENSION last_iMCU_row = cinfo->total_iMCU_rows - 1;
    JDIMENSION block_num;
    int ci, block_row, block_rows;
    JBLOCKARRAY buffer;
    JBLOCKROW buffer_ptr;
    JSAMPARRAY output_ptr;
    JDIMENSION output_col;
    jpeg_component_info *compptr;
    inverse_DCT_method_ptr inverse_DCT;

    while (cinfo->input_scan_number < cinfo->output_scan_number ||
           (cinfo->input_scan_number == cinfo->output_scan_number && cinfo->input_iMCU_row <= cinfo->output_iMCU_row)) {
        if ((*cinfo->inputctl->consume_input)(cinfo) == JPEG_SUSPENDED)
            return JPEG_SUSPENDED;
    }
    for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components; ci++, compptr++) {
        if (!compptr->component_needed)
            continue;
        buffer = (*cinfo->mem->access_virt_barray)(cinfo, coef->whole_image[ci],
            cinfo->output_iMCU_row * compptr->v_samp_factor, (JDIMENSION)compptr->v_samp_factor, FALSE);
        if (cinfo->output_iMCU_row < last_iMCU_row)
            block_rows = compptr->v_samp_factor;
        else {
            block_rows = (int)(compptr->height_in_blocks % compptr->v_samp_factor);
            if (block_rows == 0)
                block_rows = compptr->v_samp_factor;
        }
        inverse_DCT = cinfo->idct->inverse_DCT[ci];
        output_ptr = output_buf[ci];
        for (block_row = 0; block_row < block_rows; block_row++) {
            buffer_ptr = buffer[block_row];
            output_col = 0;
            for (block_num = 0; block_num < compptr->width_in_blocks; block_num++) {
                (*inverse_DCT)(cinfo, compptr, (JCOEFPTR)buffer_ptr, output_ptr, output_col);
                buffer_ptr++;
                output_col += compptr->DCT_scaled_size;
            }
            output_ptr += compptr->DCT_scaled_size;
        }
    }
    if (++(cinfo->output_iMCU_row) < cinfo->total_iMCU_rows)
        return JPEG_ROW_COMPLETED;
    return JPEG_SCAN_COMPLETED;
}

#define SMOOTH(Al_, Q_, POS_, NUM_, SH_) \
    if ((Al = coef_bits[Al_]) != 0 && workspace[POS_] == 0) { \
        num = NUM_; \
        if (num >= 0) { \
            pred = (int)(((Q_ << 7) + num) / (Q_ << 8)); \
            if (Al > 0 && pred >= (1 << Al)) \
                pred = (1 << Al) - 1; \
        } else { \
            pred = (int)(((Q_ << 7) - num) / (Q_ << 8)); \
            if (Al > 0 && pred >= (1 << Al)) \
                pred = (1 << Al) - 1; \
            pred = -pred; \
        } \
        workspace[POS_] = (JCOEF)pred; \
    }

// FUNCTION: LOGS 0x1005fd60
int decompress_smooth_data(j_decompress_ptr cinfo, JSAMPIMAGE output_buf)
{
    my_coef_ptr coef = (my_coef_ptr)cinfo->coef;
    JDIMENSION last_iMCU_row = cinfo->total_iMCU_rows - 1;
    JDIMENSION block_num, last_block_column;
    int ci, block_row, block_rows, access_rows;
    JBLOCKARRAY buffer;
    JBLOCKROW buffer_ptr, prev_block_row, next_block_row;
    JSAMPARRAY output_ptr;
    JDIMENSION output_col;
    jpeg_component_info *compptr;
    inverse_DCT_method_ptr inverse_DCT;
    boolean first_row, last_row;
    JBLOCK workspace;
    int *coef_bits;
    JQUANT_TBL *quanttbl;
    INT32 Q00, Q01, Q02, Q10, Q11, Q20, num;
    int DC1, DC2, DC3, DC4, DC5, DC6, DC7, DC8, DC9;
    int Al, pred;

    while (cinfo->input_scan_number <= cinfo->output_scan_number && !cinfo->inputctl->eoi_reached) {
        if (cinfo->input_scan_number == cinfo->output_scan_number) {
            JDIMENSION delta = (cinfo->Ss == 0) ? 1 : 0;
            if (cinfo->input_iMCU_row > cinfo->output_iMCU_row + delta)
                break;
        }
        if ((*cinfo->inputctl->consume_input)(cinfo) == JPEG_SUSPENDED)
            return JPEG_SUSPENDED;
    }
    for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components; ci++, compptr++) {
        if (!compptr->component_needed)
            continue;
        if (cinfo->output_iMCU_row < last_iMCU_row) {
            block_rows = compptr->v_samp_factor;
            access_rows = block_rows * 2;
            last_row = FALSE;
        } else {
            block_rows = (int)(compptr->height_in_blocks % compptr->v_samp_factor);
            if (block_rows == 0)
                block_rows = compptr->v_samp_factor;
            access_rows = block_rows;
            last_row = TRUE;
        }
        if (cinfo->output_iMCU_row > 0) {
            access_rows += compptr->v_samp_factor;
            buffer = (*cinfo->mem->access_virt_barray)(cinfo, coef->whole_image[ci],
                (cinfo->output_iMCU_row - 1) * compptr->v_samp_factor, (JDIMENSION)access_rows, FALSE);
            buffer += compptr->v_samp_factor;
            first_row = FALSE;
        } else {
            buffer = (*cinfo->mem->access_virt_barray)(cinfo, coef->whole_image[ci], (JDIMENSION)0,
                (JDIMENSION)access_rows, FALSE);
            first_row = TRUE;
        }
        coef_bits = coef->coef_bits_latch + (ci * SAVED_COEFS);
        quanttbl = compptr->quant_table;
        Q00 = quanttbl->quantval[0];
        Q01 = quanttbl->quantval[Q01_POS];
        Q10 = quanttbl->quantval[Q10_POS];
        Q20 = quanttbl->quantval[Q20_POS];
        Q11 = quanttbl->quantval[Q11_POS];
        Q02 = quanttbl->quantval[Q02_POS];
        inverse_DCT = cinfo->idct->inverse_DCT[ci];
        output_ptr = output_buf[ci];
        for (block_row = 0; block_row < block_rows; block_row++) {
            buffer_ptr = buffer[block_row];
            if (first_row && block_row == 0)
                prev_block_row = buffer_ptr;
            else
                prev_block_row = buffer[block_row - 1];
            if (last_row && block_row == block_rows - 1)
                next_block_row = buffer_ptr;
            else
                next_block_row = buffer[block_row + 1];
            DC1 = DC2 = DC3 = (int)prev_block_row[0][0];
            DC4 = DC5 = DC6 = (int)buffer_ptr[0][0];
            DC7 = DC8 = DC9 = (int)next_block_row[0][0];
            output_col = 0;
            last_block_column = compptr->width_in_blocks - 1;
            for (block_num = 0; block_num <= last_block_column; block_num++) {
                MEMCOPY(workspace, buffer_ptr, SIZEOF(JBLOCK));
                if (block_num < last_block_column) {
                    DC3 = (int)prev_block_row[1][0];
                    DC6 = (int)buffer_ptr[1][0];
                    DC9 = (int)next_block_row[1][0];
                }
                SMOOTH(1, Q01, 1, 36 * Q00 * (DC4 - DC6), 0)
                SMOOTH(2, Q10, 8, 36 * Q00 * (DC2 - DC8), 0)
                SMOOTH(3, Q20, 16, 9 * Q00 * (DC2 + DC8 - 2 * DC5), 0)
                SMOOTH(4, Q11, 9, 5 * Q00 * (DC1 - DC3 - DC7 + DC9), 0)
                SMOOTH(5, Q02, 2, 9 * Q00 * (DC4 + DC6 - 2 * DC5), 0)
                (*inverse_DCT)(cinfo, compptr, (JCOEFPTR)workspace, output_ptr, output_col);
                DC1 = DC2;
                DC2 = DC3;
                DC4 = DC5;
                DC5 = DC6;
                DC7 = DC8;
                DC8 = DC9;
                buffer_ptr++, prev_block_row++, next_block_row++;
                output_col += compptr->DCT_scaled_size;
            }
            output_ptr += compptr->DCT_scaled_size;
        }
    }
    if (++(cinfo->output_iMCU_row) < cinfo->total_iMCU_rows)
        return JPEG_ROW_COMPLETED;
    return JPEG_SCAN_COMPLETED;
}
