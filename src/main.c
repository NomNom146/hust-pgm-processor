#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pgm.h"
#include "transform.h"

static void print_usage(const char *prog) {
    fprintf(stderr,
        "Cach dung:\n"
        "  %s <input.pgm> <output.pgm> <op> [tham_so]\n"
        "Cac phep bien doi (<op>):\n"
        "  flip-h                  Lat ngang\n"
        "  flip-v                  Lat doc\n"
        "  rot-cw                  Xoay 90 do cung chieu\n"
        "  rot-ccw                 Xoay 90 do nguoc chieu\n"
        "  invert                  Dao am ban\n"
        "  bright <delta>          Tang/giam sang (so nguyen, vd: 30 hoac -30)\n"
        "  contrast <factor>       Tuong phan (so thuc, vd: 1.2)\n"
        "  blur                    Lam mo trung binh 3x3\n"
        "  sobel                   Phat hien bien Sobel\n",
        prog);
}

static int parse_int(const char *s, int *out) {
    if (!s || !out || *s == '\0') return 0;
    errno = 0;
    char *end = NULL;
    long v = strtol(s, &end, 10);
    if (errno != 0 || end == s || *end != '\0' || v < INT_MIN || v > INT_MAX) {
        return 0;
    }
    *out = (int)v;
    return 1;
}

static int parse_double(const char *s, double *out) {
    if (!s || !out || *s == '\0') return 0;
    errno = 0;
    char *end = NULL;
    double v = strtod(s, &end);
    if (errno != 0 || end == s || *end != '\0' || !isfinite(v)) {
        return 0;
    }
    *out = v;
    return 1;
}

int main(int argc, char *argv[]) {
    if (argc < 4) {
        print_usage(argv[0]);
        return 1;
    }

    const char *in_path = argv[1];
    const char *out_path = argv[2];
    const char *op = argv[3];
    int need_param = (strcmp(op, "bright") == 0 || strcmp(op, "contrast") == 0);

    if (argc != (need_param ? 5 : 4)) {
        print_usage(argv[0]);
        return 1;
    }

    PGMImage *img = pgm_load(in_path);
    if (!img) {
        fprintf(stderr, "Loi: khong doc duoc anh '%s'\n", in_path);
        return 1;
    }

    int exit_code = 1;
    int rc = 0;

    if (strcmp(op, "flip-h") == 0) {
        rc = pgm_flip_horizontal(img);
    } else if (strcmp(op, "flip-v") == 0) {
        rc = pgm_flip_vertical(img);
    } else if (strcmp(op, "rot-cw") == 0) {
        rc = pgm_rotate_90_cw(img);
    } else if (strcmp(op, "rot-ccw") == 0) {
        rc = pgm_rotate_90_ccw(img);
    } else if (strcmp(op, "invert") == 0) {
        rc = pgm_invert(img);
    } else if (strcmp(op, "bright") == 0) {
        int delta = 0;
        if (!parse_int(argv[4], &delta)) {
            fprintf(stderr, "Loi: tham so delta khong hop le '%s'\n", argv[4]);
            goto cleanup;
        }
        rc = pgm_adjust_brightness(img, delta);
    } else if (strcmp(op, "contrast") == 0) {
        double factor = 0.0;
        if (!parse_double(argv[4], &factor)) {
            fprintf(stderr, "Loi: tham so factor khong hop le '%s'\n", argv[4]);
            goto cleanup;
        }
        rc = pgm_adjust_contrast(img, factor);
    } else if (strcmp(op, "blur") == 0) {
        rc = pgm_box_blur(img);
    } else if (strcmp(op, "sobel") == 0) {
        rc = pgm_sobel_edge(img);
    } else {
        fprintf(stderr, "Loi: khong ro phep bien doi '%s'\n", op);
        goto cleanup;
    }

    if (rc != 0) {
        fprintf(stderr, "Loi: bien doi anh that bai\n");
        goto cleanup;
    }

    if (pgm_save(out_path, img) != 0) {
        fprintf(stderr, "Loi: khong luu duoc anh '%s'\n", out_path);
        goto cleanup;
    }

    printf("OK: %s -> %s (%s)\n", in_path, out_path, op);
    exit_code = 0;

cleanup:
    pgm_free(img);
    return exit_code;
}
