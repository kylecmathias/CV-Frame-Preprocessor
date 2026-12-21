#pragma once

#include <hls_stream.h>
#include <ap_axi_sdata.h>
#include <common/xf_common.hpp>

#include <cstdint>


//MODIFIABLE CONFIGURATION CONSTANTS


//Preprocessing steps: true=synthesize, false=strip
inline constexpr bool SYNTH_GREYSCALE  = true;
inline constexpr bool SYNTH_NORMALIZE  = true;
inline constexpr bool SYNTH_BLUR       = true;
inline constexpr bool SYNTH_SOBEL      = true;
inline constexpr bool SYNTH_THRESHOLD  = true;
inline constexpr bool SYNTH_MORPHOLOGY = true;

//RESIZE
inline constexpr uint16_t MAX_WIDTH = 1920; //input image width
inline constexpr uint16_t MAX_HEIGHT = 1080; //input image height
inline constexpr uint16_t OUT_WIDTH = 640; //resize width
inline constexpr uint16_t OUT_HEIGHT = 640; //resize height

//NORMALIZATION
inline constexpr uint16_t DEFAULT_NORM_GAIN   = 320; //320 / 256 = 1.25x contrast boost
inline constexpr int16_t  DEFAULT_NORM_OFFSET = 20; //subtract black-level pedestal of 20

//GAUSSIAN BLUR
inline constexpr uint8_t BLUR_K_SIZE = 3; //either 3 or 5 sliding window for gaussian blur n x n matrix

//SOBEL
inline constexpr uint8_t SOBEL_K_SIZE = 3;

//THRESHOLD
inline constexpr uint8_t DEFAULT_THRESH_VAL = 100;
inline constexpr bool INVERT_THRESHOLD = false;

//MORPHOLOGY
inline constexpr uint8_t MORPH_K_SIZE = 3;
inline constexpr bool DILATE = true;


//END MODIFIABLE CONFIGURATION CONSTANTS





//OTHER CONSTANTS

inline constexpr uint8_t DATA_WIDTH = 24; 
inline constexpr uint8_t USER_WIDTH = 1;
inline constexpr uint8_t ID_WIDTH = 1;
inline constexpr uint8_t DEST_WIDTH = 1;

inline constexpr uint8_t BLUR_SHIFT  = (BLUR_K_SIZE == 3) ? 4 : 8; // /16 for 3x3, /256 for 5x5
inline constexpr uint8_t BLUR_RADIUS = BLUR_K_SIZE / 2;            //1 for 3x3, 2 for 5x5

inline constexpr uint8_t GAUSS_KERNEL_3x3[3][3] = {
    {1, 2, 1},
    {2, 4, 2},
    {1, 2, 1}
};

inline constexpr uint8_t GAUSS_KERNEL_5x5[5][5] = {
    {1,  4,  6,  4, 1},
    {4, 16, 24, 16, 4},
    {6, 24, 36, 24, 6},
    {4, 16, 24, 16, 4},
    {1,  4,  6,  4, 1}
};

inline constexpr uint8_t SOBEL_RADIUS = SOBEL_K_SIZE / 2;

inline constexpr uint8_t MORPH_RADIUS = MORPH_K_SIZE / 2;


//DATA STRUCTURES

using axi_pixel = ap_axiu<DATA_WIDTH, USER_WIDTH, ID_WIDTH, DEST_WIDTH>;
using axi_stream = hls::stream<axi_pixel>;

struct pipe_pixel {
    ap_uint<DATA_WIDTH> data;
    ap_uint<DATA_WIDTH / 8> keep;
    ap_uint<DATA_WIDTH / 8> strb;
    ap_uint<USER_WIDTH> user;
    ap_uint<1> last;
    ap_uint<ID_WIDTH> id;
    ap_uint<DEST_WIDTH> dest;
};
using pipe_stream = hls::stream<pipe_pixel>;

using mat_in = xf::cv::Mat<XF_8UC3, MAX_HEIGHT, MAX_WIDTH, XF_NPPC1>;
using mat_out = xf::cv::Mat<XF_8UC3, OUT_HEIGHT, OUT_WIDTH, XF_NPPC1>;

struct PreprocessorEnables {
    bool gray = SYNTH_GREYSCALE;
    bool norm = SYNTH_NORMALIZE;
    bool blur = SYNTH_BLUR;
    bool sobel = SYNTH_SOBEL;
    bool thresh = SYNTH_THRESHOLD;
    bool morph = SYNTH_MORPHOLOGY;
};

struct PreprocessorParams {
    ap_uint<16> norm_gain = DEFAULT_NORM_GAIN;
    ap_int<9> norm_offset = DEFAULT_NORM_OFFSET;
    ap_uint<8> thresh_val = DEFAULT_THRESH_VAL;
    bool invert_thresh = INVERT_THRESHOLD;
    bool is_dilate = DILATE;
};