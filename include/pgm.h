#ifndef PGM_H
#define PGM_H

#include <stdio.h>

typedef struct {
    char magic[3];          // "P2" (ASCII) hoặc "P5" (Binary)
    int width;              // Chiều rộng (số cột)
    int height;             // Chiều cao (số hàng)
    int max_val;            // Giá trị mức xám tối đa (thường là 255)
    unsigned char **pixels; // Ma trận điểm ảnh 2 chiều cấp phát động
} PGMImage;

// --- Module 1: Quản lý bộ nhớ (src/memory.c) ---
PGMImage* pgm_create(int width, int height, int max_val, const char *magic);
unsigned char** pgm_alloc_pixels(int width, int height);
void pgm_free_pixels(unsigned char **pixels, int height);
void pgm_free(PGMImage *img);

// --- Module 2: Đọc/Ghi file PGM (src/io.c) ---
PGMImage* pgm_load(const char *filename);
int pgm_save(const char *filename, const PGMImage *img);

#endif // PGM_H