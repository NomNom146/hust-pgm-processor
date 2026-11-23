#include <stdio.h>
#include <stdlib.h>
#include "pgm.h"

PGMImage* pgm_load(const char *filename) {
    (void)filename;
    // TODO (TV2): Đọc header (bỏ qua comment '#'), kiểm tra hợp lệ, đọc dữ liệu P2 (ASCII) hoặc P5 (Binary)
    return NULL;
}

int pgm_save(const char *filename, const PGMImage *img) {
    (void)filename; (void)img;
    // TODO (TV2): Ghi header và dữ liệu pixel ra file theo định dạng P2 hoặc P5
    return 0;
}