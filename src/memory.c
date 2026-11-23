#include <stdlib.h>
#include <string.h>
#include "pgm.h"

unsigned char** pgm_alloc_pixels(int width, int height) {
    (void)width; (void)height;
    // TODO (TV1): Cấp phát mảng height con trỏ hàng, sau đó cấp phát width byte cho từng hàng
    return NULL;
}

void pgm_free_pixels(unsigned char **pixels, int height) {
    (void)pixels; (void)height;
    // TODO (TV1): Giải phóng từng hàng trước rồi mới giải phóng mảng con trỏ chính
}

PGMImage* pgm_create(int width, int height, int max_val, const char *magic) {
    (void)width; (void)height; (void)max_val; (void)magic;
    // TODO (TV1): Cấp phát struct PGMImage và gọi pgm_alloc_pixels
    return NULL;
}

void pgm_free(PGMImage *img) {
    (void)img;
    // TODO (TV1): Gọi pgm_free_pixels và giải phóng img
}