#include <common/xf_common.hpp>
#include <common/xf_infra.hpp>

#include "resize.hpp"
#include "config.hpp"

static inline ap_uint<8> bilinear_ch(ap_uint<8> p00, ap_uint<8> p01, ap_uint<8> p10, ap_uint<8> p11, ap_uint<8> wx,  ap_uint<8> wy) {
    #pragma HLS INLINE
    ap_uint<9> inv_wx = 256 - ap_uint<9>(wx);
    ap_uint<9> inv_wy = 256 - ap_uint<9>(wy);

    ap_uint<17> top = (ap_uint<17>(p00) * inv_wx) + (ap_uint<17>(p01) * ap_uint<17>(wx));
    ap_uint<17> bot = (ap_uint<17>(p10) * inv_wx) + (ap_uint<17>(p11) * ap_uint<17>(wx));

    ap_uint<26> sum = (ap_uint<26>(top >> 8) * inv_wy) + (ap_uint<26>(bot >> 8) * ap_uint<26>(wy));
    return ap_uint<8>(sum >> 8);
}

void resize(axi_stream& s_tdata, pipe_stream& m_tdata) {
    ap_uint<DATA_WIDTH> line_buf[MAX_WIDTH];
    #pragma HLS BIND_STORAGE variable=line_buf type=ram_2p impl=bram

    ap_uint<DATA_WIDTH> win00 = 0, win01 = 0;
    ap_uint<DATA_WIDTH> win10 = 0, win11 = 0;

    constexpr uint32_t X_SCALE_Q8 = (uint32_t(MAX_WIDTH)  << 8) / OUT_WIDTH;
    constexpr uint32_t Y_SCALE_Q8 = (uint32_t(MAX_HEIGHT) << 8) / OUT_HEIGHT;

    uint16_t out_r = 0;
    uint32_t next_src_y_q8 = 0;

    for (uint16_t r = 0; r < MAX_HEIGHT; r++) {
        #pragma HLS LOOP_FLATTEN off
        uint16_t src_y_int = next_src_y_q8 >> 8;
        ap_uint<8> wy = next_src_y_q8 & 0xFF;
        bool emit_row = (r == src_y_int) && (out_r < OUT_HEIGHT);

        uint16_t out_c = 0;
        uint32_t next_src_x_q8 = 0;

        for (uint16_t c = 0; c < MAX_WIDTH; c++) {
            #pragma HLS PIPELINE II=1

            axi_pixel pkt_in = s_tdata.read();
            ap_uint<DATA_WIDTH> cur_px = pkt_in.data;

            ap_uint<DATA_WIDTH> prev_row_px = (r > 0) ? line_buf[c] : cur_px;
            line_buf[c] = cur_px;

            win00 = win01;
            win10 = win11;
            win01 = prev_row_px;
            win11 = cur_px;

            uint16_t src_x_int = next_src_x_q8 >> 8;
            ap_uint<8> wx = next_src_x_q8 & 0xFF;

            if (c == src_x_int && out_c < OUT_WIDTH) {
                if (emit_row) {
                    ap_uint<DATA_WIDTH> p00 = (c > 0) ? win00 : win01;
                    ap_uint<DATA_WIDTH> p01 = win01;
                    ap_uint<DATA_WIDTH> p10 = (c > 0) ? win10 : win11;
                    ap_uint<DATA_WIDTH> p11 = win11;

                    ap_uint<8> ch0 = bilinear_ch(p00 & 0xFF, (p01) & 0xFF, p10 & 0xFF, p11 & 0xFF, wx, wy);
                    ap_uint<8> ch1 = bilinear_ch((p00 >> 8) & 0xFF, (p01 >> 8) & 0xFF, (p10 >> 8) & 0xFF, (p11 >> 8) & 0xFF, wx, wy);
                    ap_uint<8> ch2 = bilinear_ch((p00 >> 16) & 0xFF, (p01 >> 16) & 0xFF, (p10 >> 16) & 0xFF, (p11 >> 16) & 0xFF, wx, wy);

                    pipe_pixel pkt_out;
                    pkt_out.data = (ap_uint<24>(ch2) << 16) | (ap_uint<24>(ch1) << 8) | ap_uint<24>(ch0);
                    pkt_out.keep = 0x7;
                    pkt_out.strb = 0x7;
                    pkt_out.user = (out_r == 0 && out_c == 0) ? 1 : 0;
                    pkt_out.last = (out_c == OUT_WIDTH - 1) ? 1 : 0;
                    pkt_out.id = 0;
                    pkt_out.dest = 0;

                    m_tdata.write(pkt_out);
                }
                out_c++;
                next_src_x_q8 += X_SCALE_Q8;
            }
        }

        if (emit_row) {
            out_r++;
            next_src_y_q8 += Y_SCALE_Q8;
        }
    }
}