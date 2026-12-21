#include <iostream>
#include <opencv2/opencv.hpp>

#include "resize.hpp"

#include "config.hpp" 
#include "tb_config.hpp"

int main() {
    cv::Mat img_in = cv::imread("test/data/in/test_image_1080p.jpg", cv::IMREAD_COLOR);
    if (img_in.empty()) {
        std::cerr << "Error: Could not load image!" << std::endl;
        return -1;
    }

    axi_stream src_stream("src_stream");
    pipe_stream dst_stream("dst_stream");

    for (int row = 0; row < img_in.rows; row++) {
        for (int col = 0; col < img_in.cols; col++) {
            axi_pixel current_pixel;
            cv::Vec3b bgr_pixel = img_in.at<cv::Vec3b>(row, col);
            
            //Blue(16-23) | Green(8-15) | Red(0-7)
            current_pixel.data = (bgr_pixel[ColorOrder::R] << 16) | (bgr_pixel[ColorOrder::G] << 8) | bgr_pixel[ColorOrder::B];
            
            current_pixel.user = (row == 0 && col == 0) ? 1 : 0;
            current_pixel.last = (col == img_in.cols - 1) ? 1 : 0;
            current_pixel.keep = -1; 
            current_pixel.strb = -1;

            src_stream.write(current_pixel);
        }
    }

    resize(src_stream, dst_stream);

    cv::Mat img_out(OUT_HEIGHT, OUT_WIDTH, CV_8UC3);
    for (int row = 0; row < OUT_HEIGHT; row++) {
        for (int col = 0; col < OUT_WIDTH; col++) {
            pipe_pixel output_pixel = dst_stream.read();
            cv::Vec3b bgr_pixel;
            
            //Blue | Green | Red
            bgr_pixel[ColorOrder::B] = output_pixel.data & 0xFF;        
            bgr_pixel[ColorOrder::G] = (output_pixel.data >> 8) & 0xFF;  
            bgr_pixel[ColorOrder::R] = (output_pixel.data >> 16) & 0xFF; 
            
            img_out.at<cv::Vec3b>(row, col) = bgr_pixel;
        }
    }

    cv::imwrite("test/data/out/hardware_resized_output.jpg", img_out);
    std::cout << "Hardware simulation complete. Output saved." << std::endl;

    return 0;
}