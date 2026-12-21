# CV-Frame-Preprocessor

## Project Scope

**CV-Frame-Preprocessor** is a hardware-accelerated, streaming computer vision preprocessing pipeline written in C++ for Vitis HLS, targeting the Digilent Arty Z7-20 (`xc7z020-clg400-1`).

### Objective
Bypass the CPU and DDR memory bottleneck in embedded computer vision by executing common frame preprocessing operations inline on live AXI4-Stream video with zero intermediate frame buffers.

### Target Pipeline
The accelerator ingests 1080p (`1920×1080`) 24-bit RGB AXI4-Stream video, downscales frames to `640×640`, and streams pixels through a configurable, pipelined dataflow chain:

1. **Bilinear Resize** — Streaming `1920×1080` → `640×640` downscaling using a line buffer and fixed-point scaling.
2. **Grayscale** — Fixed-point ITU-R BT.601 luminance conversion.
3. **Normalize** — Fixed-point contrast gain and black-level offset adjustment with clamping.
4. **Gaussian Blur** — Configurable `3×3` or `5×5` sliding-window spatial smoothing.
5. **Sobel Edge Detection** — `3×3` L1 gradient magnitude edge detector (`|Gx| + |Gy|`).
6. **Threshold** — Configurable binarization with optional inversion.
7. **Morphology** — `3×3` sliding-window erosion and dilation.

### Design Goals
- **Vendor-IP-Free & Portable:** Pure C++ HLS kernels using standard `hls_stream` and `ap_int` primitives, portable across Zynq-7000, UltraScale+, Versal, and Alveo targets.
- **Line-Rate Streaming:** Fully pipelined (`II = 1`) dataflow stages connected via lightweight internal FIFOs with no external frame-buffer round trips.
- **Dual-Level Configurability:** Compile-time stage stripping (`if constexpr`) to minimize LUT/BRAM/DSP footprint, paired with runtime stage bypass and parameter control for multi-profile CV workloads (deep learning RGB, visual odometry, edge/contour extraction, and binary blob/fiducial segmentation).
