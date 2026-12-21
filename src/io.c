#include "pgm.h"
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Bo qua khoang trang va dong ghi chu bat dau bang '#' */
static void skip_space_and_comments(FILE *fp) {
    int c;
    while ((c = fgetc(fp)) != EOF) {
        if (isspace(c)) continue;
        if (c == '#') {
            while ((c = fgetc(fp)) != EOF && c != '\n') {}
            continue;
        }
        ungetc(c, fp);
        break;
    }
}

/* Doc 1 token o phan header va tra lai ky tu phan cach (quan trong voi P5) */
static int read_word(FILE *fp, char *out, size_t size) {
    if (size < 2) return 0;
    skip_space_and_comments(fp);
    int c;
    size_t i = 0;
    while ((c = fgetc(fp)) != EOF && !isspace(c) && c != '#') {
        if (i + 1 >= size) return 0;
        out[i++] = (char)c;
    }
    if (c != EOF) ungetc(c, fp);
    out[i] = '\0';
    return i > 0;
}

static int parse_int_strict(const char *s, int *out) {
    if (!s || !out || *s == '\0') return 0;
    errno = 0;
    char *end = NULL;
    long val = strtol(s, &end, 10);
    if (errno != 0 || end == s || *end != '\0' || val < INT_MIN || val > INT_MAX) {
        return 0;
    }
    *out = (int)val;
    return 1;
}

static int read_p2_pixels(FILE *fp, PGMImage *img) {
    for (int r = 0; r < img->height; r++) {
        for (int c = 0; c < img->width; c++) {
            int v;
            skip_space_and_comments(fp);
            if (fscanf(fp, "%d", &v) != 1 || v < 0 || v > img->max_val) {
                return 0;
            }
            img->pixels[r][c] = (unsigned char)v;
        }
    }
    return 1;
}

static int read_p5_pixels(FILE *fp, PGMImage *img) {
    int sep = fgetc(fp); /* an dung 1 ky tu khoang trang sau max_val */
    if (sep == EOF || !isspace(sep)) return 0;
    for (int r = 0; r < img->height; r++) {
        if (fread(img->pixels[r], 1, (size_t)img->width, fp) != (size_t)img->width) {
            return 0;
        }
        if (img->max_val < 255) {
            for (int c = 0; c < img->width; c++) {
                if (img->pixels[r][c] > img->max_val) return 0;
            }
        }
    }
    return 1;
}

PGMImage* pgm_load(const char *filename) {
    if (!filename || filename[0] == '\0') return NULL;
    FILE *fp = fopen(filename, "rb");
    if (!fp) return NULL;

    char magic[8], w_s[32], h_s[32], max_s[32];
    if (!read_word(fp, magic, sizeof(magic)) ||
        !read_word(fp, w_s, sizeof(w_s)) ||
        !read_word(fp, h_s, sizeof(h_s)) ||
        !read_word(fp, max_s, sizeof(max_s))) {
        fclose(fp);
        return NULL;
    }

    int w = 0, h = 0, max_val = 0;
    int is_p2 = strcmp(magic, "P2") == 0;
    int is_p5 = strcmp(magic, "P5") == 0;
    if ((!is_p2 && !is_p5) ||
        !parse_int_strict(w_s, &w) ||
        !parse_int_strict(h_s, &h) ||
        !parse_int_strict(max_s, &max_val) ||
        w <= 0 || h <= 0 || max_val <= 0 || max_val > 255) {
        fclose(fp);
        return NULL;
    }

    PGMImage *img = pgm_create(w, h, max_val, magic);
    if (!img) {
        fclose(fp);
        return NULL;
    }

    int ok = is_p5 ? read_p5_pixels(fp, img) : read_p2_pixels(fp, img);
    fclose(fp);
    if (!ok) {
        pgm_free(img);
        return NULL;
    }
    return img;
}

int pgm_save(const char *filename, const PGMImage *img) {
    if (!filename || filename[0] == '\0' || !img || !img->pixels ||
        img->width <= 0 || img->height <= 0 ||
        img->max_val <= 0 || img->max_val > 255) {
        return -1;
    }

    int is_p2 = strcmp(img->magic, "P2") == 0;
    int is_p5 = strcmp(img->magic, "P5") == 0;
    if (!is_p2 && !is_p5) return -1;

    for (int r = 0; r < img->height; r++) {
        if (!img->pixels[r]) return -1;
    }

    FILE *fp = fopen(filename, is_p5 ? "wb" : "w");
    if (!fp) return -1;

    if (fprintf(fp, "%s\n%d %d\n%d\n",
                is_p5 ? "P5" : "P2",
                img->width, img->height, img->max_val) < 0) {
        fclose(fp);
        return -1;
    }

    for (int r = 0; r < img->height; r++) {
        if (is_p5) {
            if (fwrite(img->pixels[r], 1, (size_t)img->width, fp) != (size_t)img->width) {
                fclose(fp);
                return -1;
            }
        } else {
            for (int c = 0; c < img->width; c++) {
                char sep = (c + 1 == img->width) ? '\n' : ' ';
                if (fprintf(fp, "%u%c", img->pixels[r][c], sep) < 0) {
                    fclose(fp);
                    return -1;
                }
            }
        }
    }

    if (fclose(fp) != 0) return -1;
    return 0;
}
