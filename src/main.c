#include <stdio.h>
#include "pgm.h"
#include "transform.h"

int main(int argc, char *argv[]) {
    (void)argc; (void)argv;
    printf("=== HUST PGM Image Processor ===\n");
    printf("Khoi tao khung du an thanh cong!\n");
    return 0;
}
#include <stdlib.h>
#include <string.h>
#if defined(USE_TEAM_HEADERS)
#include "pgm.h"
#else
typedef struct {
    int width;
    int height;
    int max_val;
    int format;          /* 2 = P2 (ASCII), 5 = P5 (Binary) */
    unsigned char **data;
} PGMImage;
int pgm_load(const char *path, PGMImage *img);
int pgm_save(const char *path, const PGMImage *img, int format);
void pgm_free(PGMImage *img);
int pgm_flip_horizontal(PGMImage *img);
int pgm_flip_vertical(PGMImage *img);
int pgm_rotate_cw(PGMImage *img);
int pgm_invert(PGMImage *img);
int pgm_adjust_brightness(PGMImage *img, int delta);
__attribute__((weak)) int pgm_load(const char *path, PGMImage *img) {
    (void)path; (void)img;
    fprintf(stderr, "[STUB] Chua lien ket pgm_load (src/io.c).\n");
    return -1;
}
__attribute__((weak)) int pgm_save(const char *path, const PGMImage *img, int format) {
    (void)path; (void)img; (void)format;
    fprintf(stderr, "[STUB] Chua lien ket pgm_save (src/io.c).\n");
    return -1;
}
__attribute__((weak)) void pgm_free(PGMImage *img) {
    if (!img) return;
    if (img->data) {
        for (int r = 0; r < img->height; ++r) {
            free(img->data[r]);
        }
        free(img->data);
        img->data = NULL;
    }
    img->width = 0;
    img->height = 0;
}
__attribute__((weak)) int pgm_flip_horizontal(PGMImage *img) { (void)img; return -1; }
__attribute__((weak)) int pgm_flip_vertical(PGMImage *img)   { (void)img; return -1; }
__attribute__((weak)) int pgm_rotate_cw(PGMImage *img)       { (void)img; return -1; }
__attribute__((weak)) int pgm_invert(PGMImage *img)          { (void)img; return -1; }
__attribute__((weak)) int pgm_adjust_brightness(PGMImage *img, int delta) {
    (void)img; (void)delta; return -1;
}
#endif

static void trim_newline(char *s) {
    if (!s) return;
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
        s[--len] = '\0';
    }
}

static int read_line(const char *prompt, char *buf, size_t size) {
    printf("%s", prompt);
    fflush(stdout);
    if (!fgets(buf, (int)size, stdin)) {
        return 0;
    }
    trim_newline(buf);
    return 1;
}

static int read_int(const char *prompt, int *out) {
    char line[128];
    char *endptr = NULL;
    if (!read_line(prompt, line, sizeof(line))) {
        return 0;
    }
    if (line[0] == '\0') {
        return 0;
    }
    long val = strtol(line, &endptr, 10);
    if (*endptr != '\0' || val < -1000000L || val > 1000000L) {
        return 0;
    }
    *out = (int)val;
    return 1;
}

static void print_menu(const PGMImage *img, int loaded) {
    printf("\n================ HUST PGM PROCESSOR ================\n");
    if (loaded) {
        printf("Anh hien tai: %dx%d | max_val=%d | format=P%d\n",
               img->width, img->height, img->max_val, img->format);
    } else {
        printf("Anh hien tai: (Chua tai anh)\n");
    }
    printf("1. Tai anh PGM (.pgm)\n");
    printf("2. Lat ngang (Flip Horizontal)\n");
    printf("3. Lat doc (Flip Vertical)\n");
    printf("4. Xoay 90 do cung chieu kim dong ho\n");
    printf("5. Dao mau am ban (255 - pixel)\n");
    printf("6. Dieu chinh do sang (delta)\n");
    printf("7. Luu anh ra file (P2 / P5)\n");
    printf("0. Thoat\n");
    printf("====================================================\n");
}

int main(void) {
    PGMImage img;
    memset(&img, 0, sizeof(img));
    int loaded = 0;
    int exit_code = 0;

    for (;;) {
        print_menu(&img, loaded);

        int choice = -1;
        if (!read_int("Chon chuc nang: ", &choice)) {
            fprintf(stderr, "Loi: Vui long nhap so nguyen hop le.\n");
            continue;
        }

        if (choice == 0) {
            break;
        }

        switch (choice) {
            case 1: {
                char path[512];
                if (!read_line("Nhap duong dan file PGM: ", path, sizeof(path)) || path[0] == '\0') {
                    fprintf(stderr, "Loi: Duong dan khong duoc de trong.\n");
                    break;
                }
                if (loaded) {
                    pgm_free(&img);
                    memset(&img, 0, sizeof(img));
                    loaded = 0;
                }
                if (pgm_load(path, &img) != 0) {
                    fprintf(stderr, "Loi: Khong doc duoc file '%s'.\n", path);
                    pgm_free(&img);
                    memset(&img, 0, sizeof(img));
                    exit_code = 1;
                } else {
                    loaded = 1;
                    printf("Tai anh thanh cong (%dx%d).\n", img.width, img.height);
                }
                break;
            }
            case 2:
                if (!loaded) { fprintf(stderr, "Loi: Hay tai anh truoc (chon 1).\n"); break; }
                if (pgm_flip_horizontal(&img) == 0) printf("Da lat ngang.\n");
                else fprintf(stderr, "Loi: Lat ngang that bai.\n");
                break;
            case 3:
                if (!loaded) { fprintf(stderr, "Loi: Hay tai anh truoc (chon 1).\n"); break; }
                if (pgm_flip_vertical(&img) == 0) printf("Da lat doc.\n");
                else fprintf(stderr, "Loi: Lat doc that bai.\n");
                break;
            case 4:
                if (!loaded) { fprintf(stderr, "Loi: Hay tai anh truoc (chon 1).\n"); break; }
                if (pgm_rotate_cw(&img) == 0) printf("Da xoay 90 do cung chieu.\n");
                else fprintf(stderr, "Loi: Xoay anh that bai.\n");
                break;
            case 5:
                if (!loaded) { fprintf(stderr, "Loi: Hay tai anh truoc (chon 1).\n"); break; }
                if (pgm_invert(&img) == 0) printf("Da dao mau am ban.\n");
                else fprintf(stderr, "Loi: Dao mau that bai.\n");
                break;
            case 6: {
                if (!loaded) { fprintf(stderr, "Loi: Hay tai anh truoc (chon 1).\n"); break; }
                int delta = 0;
                if (!read_int("Nhap delta (-255..255): ", &delta) || delta < -255 || delta > 255) {
                    fprintf(stderr, "Loi: Gia tri delta ngoai bien [-255, 255].\n");
                    break;
                }
                if (pgm_adjust_brightness(&img, delta) == 0) printf("Da cap nhat do sang.\n");
                else fprintf(stderr, "Loi: Chinh do sang that bai.\n");
                break;
            }
            case 7: {
                if (!loaded) { fprintf(stderr, "Loi: Hay tai anh truoc (chon 1).\n"); break; }
                char out_path[512];
                int fmt = 2;
                if (!read_line("Nhap duong dan file luu: ", out_path, sizeof(out_path)) || out_path[0] == '\0') {
                    fprintf(stderr, "Loi: Duong dan luu khong hop le.\n");
                    break;
                }
                if (!read_int("Chon dinh dang (2 = P2 ASCII, 5 = P5 Binary): ", &fmt) || (fmt != 2 && fmt != 5)) {
                    fprintf(stderr, "Loi: Dinh dang chi ho tro 2 hoac 5.\n");
                    break;
                }
                if (pgm_save(out_path, &img, fmt) == 0) printf("Da luu anh thanh cong.\n");
                else fprintf(stderr, "Loi: Luu anh that bai.\n");
                break;
            }
            default:
                fprintf(stderr, "Loi: Lua chon khong ton tai.\n");
                break;
        }
    }

    if (loaded) {
        pgm_free(&img);
    }
    return exit_code;
}
