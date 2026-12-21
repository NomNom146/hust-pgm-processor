#include <math.h>
#include <stdlib.h>
#include "transform.h"

static int valid(const PGMImage *img) {
    if (!img || !img->pixels || img->width <= 0 || img->height <= 0 ||
        img->max_val <= 0 || img->max_val > 255) {
        return 0;
    }
    for (int r = 0; r < img->height; r++) {
        if (!img->pixels[r]) return 0;
    }
    return 1;
}

static unsigned char clamp(double v, int max_val) {
    if (v <= 0.0) return 0;
    if (v >= (double)max_val) return (unsigned char)max_val;
    return (unsigned char)(v + 0.5);
}

static int rotate_90(PGMImage *img, int cw) {
    if (!valid(img)) return -1;
    int w = img->width, h = img->height;
    unsigned char **dst = pgm_alloc_pixels(h, w);
    if (!dst) return -1;

    for (int r = 0; r < h; r++) {
        for (int c = 0; c < w; c++) {
            if (cw) dst[c][h - 1 - r] = img->pixels[r][c];
            else    dst[w - 1 - c][r] = img->pixels[r][c];
        }
    }

    pgm_free_pixels(img->pixels, h);
    img->pixels = dst;
    img->width = h;
    img->height = w;
    return 0;
}

int pgm_flip_horizontal(PGMImage *img) {
    if (!valid(img)) return -1;
    for (int r = 0; r < img->height; r++) {
        for (int c = 0; c < img->width / 2; c++) {
            int o = img->width - 1 - c;
            unsigned char t = img->pixels[r][c];
            img->pixels[r][c] = img->pixels[r][o];
            img->pixels[r][o] = t;
        }
    }
    return 0;
}

int pgm_flip_vertical(PGMImage *img) {
    if (!valid(img)) return -1;
    for (int r = 0; r < img->height / 2; r++) {
        int o = img->height - 1 - r;
        unsigned char *t = img->pixels[r];
        img->pixels[r] = img->pixels[o];
        img->pixels[o] = t;
    }
    return 0;
}

int pgm_rotate_90_cw(PGMImage *img)  { return rotate_90(img, 1); }
int pgm_rotate_90_ccw(PGMImage *img) { return rotate_90(img, 0); }

int pgm_invert(PGMImage *img) {
    if (!valid(img)) return -1;
    for (int r = 0; r < img->height; r++) {
        for (int c = 0; c < img->width; c++) {
            img->pixels[r][c] = (unsigned char)(img->max_val - img->pixels[r][c]);
        }
    }
    return 0;
}

int pgm_adjust_brightness(PGMImage *img, int delta) {
    if (!valid(img)) return -1;
    for (int r = 0; r < img->height; r++) {
        for (int c = 0; c < img->width; c++) {
            img->pixels[r][c] = clamp(img->pixels[r][c] + (double)delta, img->max_val);
        }
    }
    return 0;
}

int pgm_adjust_contrast(PGMImage *img, double factor) {
    if (!valid(img) || !isfinite(factor)) return -1;
    double mid = (img->max_val + 1) / 2.0;
    for (int r = 0; r < img->height; r++) {
        for (int c = 0; c < img->width; c++) {
            img->pixels[r][c] = clamp(mid + factor * (img->pixels[r][c] - mid), img->max_val);
        }
    }
    return 0;
}

int pgm_box_blur(PGMImage *img) {
    if (!valid(img)) return -1;
    int w = img->width, h = img->height;
    unsigned char **dst = pgm_alloc_pixels(w, h);
    if (!dst) return -1;

    for (int r = 0; r < h; r++) {
        for (int c = 0; c < w; c++) {
            int sum = 0, cnt = 0;
            for (int dr = -1; dr <= 1; dr++) {
                for (int dc = -1; dc <= 1; dc++) {
                    int nr = r + dr, nc = c + dc;
                    if (nr >= 0 && nr < h && nc >= 0 && nc < w) {
                        sum += img->pixels[nr][nc];
                        cnt++;
                    }
                }
            }
            dst[r][c] = (unsigned char)((sum + cnt / 2) / cnt);
        }
    }

    pgm_free_pixels(img->pixels, h);
    img->pixels = dst;
    return 0;
}

int pgm_sobel_edge(PGMImage *img) {
    if (!valid(img)) return -1;
    int w = img->width, h = img->height;
    unsigned char **p = img->pixels;
    unsigned char **dst = pgm_alloc_pixels(w, h);
    if (!dst) return -1;

    for (int r = 0; r < h; r++) {
        for (int c = 0; c < w; c++) {
            if (r == 0 || r == h - 1 || c == 0 || c == w - 1) {
                dst[r][c] = 0;
            } else {
                int gx = (p[r - 1][c + 1] + 2 * p[r][c + 1] + p[r + 1][c + 1])
                       - (p[r - 1][c - 1] + 2 * p[r][c - 1] + p[r + 1][c - 1]);
                int gy = (p[r + 1][c - 1] + 2 * p[r + 1][c] + p[r + 1][c + 1])
                       - (p[r - 1][c - 1] + 2 * p[r - 1][c] + p[r - 1][c + 1]);
                dst[r][c] = clamp(sqrt((double)(gx * gx + gy * gy)), img->max_val);
            }
        }
    }

    pgm_free_pixels(p, h);
    img->pixels = dst;
    return 0;
}
