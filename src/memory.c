#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "pgm.h"

unsigned char** pgm_alloc_pixels(int width, int height) {
    if (width <= 0 || height <= 0) return NULL;
    if ((size_t)height > SIZE_MAX / sizeof(unsigned char *)) return NULL;

    unsigned char **pixels = malloc((size_t)height * sizeof(unsigned char *));
    if (!pixels) return NULL;

    for (int i = 0; i < height; i++) {
        pixels[i] = calloc((size_t)width, sizeof(unsigned char));
        if (!pixels[i]) {
            for (int j = 0; j < i; j++) free(pixels[j]);
            free(pixels);
            return NULL;
        }
    }
    return pixels;
}

void pgm_free_pixels(unsigned char **pixels, int height) {
    if (!pixels) return;
    for (int i = 0; i < height; i++) free(pixels[i]);
    free(pixels);
}

PGMImage* pgm_create(int width, int height, int max_val, const char *magic) {
    if (width <= 0 || height <= 0 || max_val <= 0 || max_val > 255 || !magic) {
        return NULL;
    }
    if (strcmp(magic, "P2") != 0 && strcmp(magic, "P5") != 0) {
        return NULL;
    }

    PGMImage *img = malloc(sizeof(PGMImage));
    if (!img) return NULL;

    img->pixels = pgm_alloc_pixels(width, height);
    if (!img->pixels) {
        free(img);
        return NULL;
    }

    img->width = width;
    img->height = height;
    img->max_val = max_val;
    memcpy(img->magic, magic, 3);
    return img;
}

void pgm_free(PGMImage *img) {
    if (!img) return;
    pgm_free_pixels(img->pixels, img->height);
    free(img);
}
