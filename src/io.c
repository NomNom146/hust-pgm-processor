#include "pgm.h"
#include <ctype.h>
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

/* Doc 1 tu/so o phan header: P2/P5, width, height, max_val */
static int read_word(FILE *fp, char *out, size_t size) {
    skip_space_and_comments(fp);
    int c, i = 0;
    while ((c = fgetc(fp)) != EOF && !isspace(c) && c != '#') {
        if ((size_t)(i + 1) < size) out[i++] = (char)c;
    }
    if (c == '#') ungetc(c, fp);
    out[i] = '\0';
    return i > 0;
}

static int read_p2_pixels(FILE *fp, PGMImage *img) {
    for (int r = 0; r < img->height; r++) {
        for (int c = 0; c < img->width; c++) {
            int v;
            if (fscanf(fp, "%d", &v) != 1 || v < 0 || v > img->max_val) return 0;
            img->pixels[r][c] = (unsigned char)v;
        }
    }
    return 1;
}

static int read_p5_pixels(FILE *fp, PGMImage *img) {
    int sep = fgetc(fp); /* an dung 1 ky tu phan cach sau max_val */
    if (sep == EOF || !isspace(sep)) return 0;
    for (int r = 0; r < img->height; r++) {
        if (fread(img->pixels[r], 1, (size_t)img->width, fp) != (size_t)img->width) return 0;
    }
    return 1;
}

PGMImage* pgm_load(const char *filename) {
    if (!filename) return NULL;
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

    int w = atoi(w_s), h = atoi(h_s), max_val = atoi(max_s);
    int is_p2 = strcmp(magic, "P2") == 0;
    int is_p5 = strcmp(magic, "P5") == 0;
    if ((!is_p2 && !is_p5) || w <= 0 || h <= 0 || max_val <= 0 || max_val > 255) {
        fclose(fp);
        return NULL;
    }

    PGMImage *img = pgm_create(w, h, max_val, magic);
    if (!img) { fclose(fp); return NULL; }

    int ok = is_p5 ? read_p5_pixels(fp, img) : read_p2_pixels(fp, img);
    fclose(fp);
    if (!ok) { pgm_free(img); return NULL; }
    return img;
}

int pgm_save(const char *filename, const PGMImage *img) {
    if (!filename || !img || !img->pixels) return 0;
    int is_p5 = strcmp(img->magic, "P5") == 0;
    FILE *fp = fopen(filename, is_p5 ? "wb" : "w");
    if (!fp) return 0;

    fprintf(fp, "%s\n%d %d\n%d\n", is_p5 ? "P5" : "P2", img->width, img->height, img->max_val);
    for (int r = 0; r < img->height; r++) {
        if (is_p5) {
            if (fwrite(img->pixels[r], 1, (size_t)img->width, fp) != (size_t)img->width) {
                fclose(fp); return 0;
            }
        } else {
            for (int c = 0; c < img->width; c++) {
                fprintf(fp, "%u%c", img->pixels[r][c], (c + 1 == img->width) ? '\n' : ' ');
            }
        }
    }
    fclose(fp);
    return 1;
}