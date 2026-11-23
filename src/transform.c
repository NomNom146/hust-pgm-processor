#include <stdlib.h>
#include "transform.h"

int pgm_flip_horizontal(PGMImage *img) {
    (void)img;
    // TODO (TV3): Lật ảnh theo trục ngang
    return 0;
}

int pgm_flip_vertical(PGMImage *img) {
    (void)img;
    // TODO (TV3): Lật ảnh theo trục dọc
    return 0;
}

int pgm_rotate_90_cw(PGMImage *img) {
    (void)img;
    // TODO (TV3): Xoay 90 độ cùng chiều kim đồng hồ (cấp phát ma trận mới height x width)
    return 0;
}

int pgm_rotate_90_ccw(PGMImage *img) {
    (void)img;
    // TODO (TV3): Xoay 90 độ ngược chiều kim đồng hồ (cấp phát ma trận mới height x width)
    return 0;
}

int pgm_invert(PGMImage *img) {
    (void)img;
    // TODO (TV3): Đảo màu 255 - pixel
    return 0;
}

int pgm_adjust_brightness(PGMImage *img, int delta) {
    (void)img; (void)delta;
    // TODO (TV3): Cộng delta và ép giá trị về đoạn [0, 255]
    return 0;
}

int pgm_adjust_contrast(PGMImage *img, double factor) {
    (void)img; (void)factor;
    // TODO (TV3): Nhân hệ số tương phản quanh mức 128 và ép về [0, 255]
    return 0;
}

int pgm_box_blur(PGMImage *img) {
    (void)img;
    // TODO (Nâng cao): Làm mờ bằng nhân chập ma trận 3x3
    return 0;
}

int pgm_sobel_edge(PGMImage *img) {
    (void)img;
    // TODO (Nâng cao): Phát hiện biên cạnh Sobel
    return 0;
}