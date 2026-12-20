#include <math.h>
#include <stdlib.h>
#include "transform.h"

/* Các hàm phụ trợ nội bộ (static để tránh xung đột tên với module khác) */
static int is_valid_image(const PGMImage *img) {
    if (img == NULL || img->pixels == NULL || img->width <= 0 || img->height <= 0) {
        return 0;
    }
    for (int r = 0; r < img->height; r++) {
        if (img->pixels[r] == NULL) {
            return 0;
        }
    }
    return 1;
}

static unsigned char clamp_byte(int value) {
    if (value < 0) {
        return 0;
    }
    if (value > 255) {
        return 255;
    }
    return (unsigned char)value;
}

int pgm_flip_horizontal(PGMImage *img) {
    if (!is_valid_image(img)) {
        return -1;
    }

    for (int r = 0; r < img->height; r++) {
        for (int c = 0; c < img->width / 2; c++) {
            int opp = img->width - 1 - c;
            unsigned char tmp = img->pixels[r][c];
            img->pixels[r][c] = img->pixels[r][opp];
            img->pixels[r][opp] = tmp;
        }
    }

    return 0;
}

int pgm_flip_vertical(PGMImage *img) {
    if (!is_valid_image(img)) {
        return -1;
    }

    /* Hoán đổi từng pixel để an toàn dù Module 1 cấp phát rời từng hàng hay liền khối */
    for (int r = 0; r < img->height / 2; r++) {
        int opp = img->height - 1 - r;
        for (int c = 0; c < img->width; c++) {
            unsigned char tmp = img->pixels[r][c];
            img->pixels[r][c] = img->pixels[opp][c];
            img->pixels[opp][c] = tmp;
        }
    }

    return 0;
}

int pgm_rotate_90_cw(PGMImage *img) {
    if (!is_valid_image(img)) {
        return -1;
    }

    int old_w = img->width;
    int old_h = img->height;
    int new_w = old_h;
    int new_h = old_w;

    unsigned char **dst = pgm_alloc_pixels(new_w, new_h);
    if (dst == NULL) {
        return -1;
    }

    for (int r = 0; r < old_h; r++) {
        for (int c = 0; c < old_w; c++) {
            dst[c][old_h - 1 - r] = img->pixels[r][c];
        }
    }

    pgm_free_pixels(img->pixels, old_h);
    img->pixels = dst;
    img->width = new_w;
    img->height = new_h;

    return 0;
}

int pgm_rotate_90_ccw(PGMImage *img) {
    if (!is_valid_image(img)) {
        return -1;
    }

    int old_w = img->width;
    int old_h = img->height;
    int new_w = old_h;
    int new_h = old_w;

    unsigned char **dst = pgm_alloc_pixels(new_w, new_h);
    if (dst == NULL) {
        return -1;
    }

    for (int r = 0; r < old_h; r++) {
        for (int c = 0; c < old_w; c++) {
            dst[old_w - 1 - c][r] = img->pixels[r][c];
        }
    }

    pgm_free_pixels(img->pixels, old_h);
    img->pixels = dst;
    img->width = new_w;
    img->height = new_h;

    return 0;
}

int pgm_invert(PGMImage *img) {
    if (!is_valid_image(img)) {
        return -1;
    }

    for (int r = 0; r < img->height; r++) {
        for (int c = 0; c < img->width; c++) {
            img->pixels[r][c] = (unsigned char)(255 - img->pixels[r][c]);
        }
    }

    return 0;
}

int pgm_adjust_brightness(PGMImage *img, int delta) {
    if (!is_valid_image(img)) {
        return -1;
    }

    /* Chặn delta về [-255, 255] để tránh tràn số int nếu truyền giá trị quá lớn */
    if (delta > 255) {
        delta = 255;
    } else if (delta < -255) {
        delta = -255;
    }

    for (int r = 0; r < img->height; r++) {
        for (int c = 0; c < img->width; c++) {
            img->pixels[r][c] = clamp_byte((int)img->pixels[r][c] + delta);
        }
    }

    return 0;
}

int pgm_adjust_contrast(PGMImage *img, double factor) {
    if (!is_valid_image(img) || !isfinite(factor)) {
        return -1;
    }

    for (int r = 0; r < img->height; r++) {
        for (int c = 0; c < img->width; c++) {
            double val = 128.0 + factor * ((double)img->pixels[r][c] - 128.0);
            if (val < 0.0) {
                val = 0.0;
            } else if (val > 255.0) {
                val = 255.0;
            }
            img->pixels[r][c] = (unsigned char)(val + 0.5);
        }
    }

    return 0;
}

int pgm_box_blur(PGMImage *img) {
    if (!is_valid_image(img)) {
        return -1;
    }

    unsigned char **dst = pgm_alloc_pixels(img->width, img->height);
    if (dst == NULL) {
        return -1;
    }

    for (int r = 0; r < img->height; r++) {
        for (int c = 0; c < img->width; c++) {
            int sum = 0;
            int count = 0;

            for (int dr = -1; dr <= 1; dr++) {
                int nr = r + dr;
                if (nr < 0 || nr >= img->height) {
                    continue;
                }
                for (int dc = -1; dc <= 1; dc++) {
                    int nc = c + dc;
                    if (nc < 0 || nc >= img->width) {
                        continue;
                    }
                    sum += img->pixels[nr][nc];
                    count++;
                }
            }

            /* Chia làm tròn theo số pixel lân cận hợp lệ (9 ở giữa, 6 ở cạnh, 4 ở góc) */
            dst[r][c] = (unsigned char)((sum + count / 2) / count);
        }
    }

    pgm_free_pixels(img->pixels, img->height);
    img->pixels = dst;

    return 0;
}

int pgm_sobel_edge(PGMImage *img) {
    if (!is_valid_image(img)) {
        return -1;
    }

    static const int kx[3][3] = {
        {-1, 0, 1},
        {-2, 0, 2},
        {-1, 0, 1}
    };
    static const int ky[3][3] = {
        {-1, -2, -1},
        { 0,  0,  0},
        { 1,  2,  1}
    };

    unsigned char **dst = pgm_alloc_pixels(img->width, img->height);
    if (dst == NULL) {
        return -1;
    }

    for (int r = 0; r < img->height; r++) {
        for (int c = 0; c < img->width; c++) {
            if (r == 0 || r == img->height - 1 || c == 0 || c == img->width - 1) {
                dst[r][c] = 0;
                continue;
            }

            int gx = 0;
            int gy = 0;
            for (int dr = -1; dr <= 1; dr++) {
                for (int dc = -1; dc <= 1; dc++) {
                    int pixel = img->pixels[r + dr][c + dc];
                    gx += pixel * kx[dr + 1][dc + 1];
                    gy += pixel * ky[dr + 1][dc + 1];
                }
            }

            int mag = (int)(sqrt((double)(gx * gx + gy * gy)) + 0.5);
            dst[r][c] = clamp_byte(mag);
        }
    }

    pgm_free_pixels(img->pixels, img->height);
    img->pixels = dst;

    return 0;
}