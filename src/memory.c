#include <stdlib.h>
#include <string.h>
#include "pgm.h"

unsigned char** pgm_alloc_pixels(int width, int height) {
    if (width <= 0 || height <= 0) {
        return NULL;
    }

    // Cấp phát mảng con trỏ quản lý từng hàng
    unsigned char **pixels = (unsigned char **)malloc(height * sizeof(unsigned char *));
    if (pixels == NULL) {
        return NULL;
    }

    // Cấp phát từng hàng (dùng calloc để khởi tạo mọi pixel bằng 0)
    for (int i = 0; i < height; i++) {
        pixels[i] = (unsigned char *)calloc(width, sizeof(unsigned char));
        if (pixels[i] == NULL) {
            // Rollback: giải phóng các hàng đã cấp phát trước đó nếu thiếu RAM
            for (int j = 0; j < i; j++) {
                free(pixels[j]);
            }
            free(pixels);
            return NULL;
        }
    }

    return pixels;
}

void pgm_free_pixels(unsigned char **pixels, int height) {
    if (pixels == NULL) {
        return;
    }

    for (int i = 0; i < height; i++) {
        free(pixels[i]);
    }
    free(pixels);
}

PGMImage* pgm_create(int width, int height, int max_val, const char *magic) {
    if (width <= 0 || height <= 0 || max_val <= 0 || max_val > 255 || magic == NULL) {
        return NULL;
    }

    PGMImage *img = (PGMImage *)malloc(sizeof(PGMImage));
    if (img == NULL) {
        return NULL;
    }

    img->pixels = pgm_alloc_pixels(width, height);
    if (img->pixels == NULL) {
        free(img);
        return NULL;
    }

    img->width = width;
    img->height = height;
    img->max_val = max_val;
    strncpy(img->magic, magic, 2);
    img->magic[2] = '\0';

    return img;
}

void pgm_free(PGMImage *img) {
    if (img == NULL) {
        return;
    }

    pgm_free_pixels(img->pixels, img->height);
    free(img);
}