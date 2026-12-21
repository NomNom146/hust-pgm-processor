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
        "  %s                                        (mo giao dien menu)\n"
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
        prog, prog);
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

static int read_line(const char *prompt, char *buf, size_t size) {
    if (!buf || size < 2) return 0;
    printf("%s", prompt);
    fflush(stdout);
    if (!fgets(buf, (int)size, stdin)) return 0;

    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[--len] = '\0';
    } else if (len == size - 1) {
        int ch;
        while ((ch = fgetc(stdin)) != '\n' && ch != EOF) {}
    }
    if (len > 0 && buf[len - 1] == '\r') {
        buf[--len] = '\0';
    }
    return 1;
}

/* Tra ve: 1 = hop le, 0 = sai dinh dang, -1 = EOF */
static int read_int(const char *prompt, int *out) {
    char line[128];
    if (!read_line(prompt, line, sizeof(line))) return -1;
    return parse_int(line, out);
}

static int read_double(const char *prompt, double *out) {
    char line[128];
    if (!read_line(prompt, line, sizeof(line))) return -1;
    return parse_double(line, out);
}

static void print_menu(const PGMImage *img) {
    printf("\n================ HUST PGM PROCESSOR ================\n");
    if (img) {
        printf("Anh hien tai: %dx%d | max_val=%d | format=%s\n",
               img->width, img->height, img->max_val, img->magic);
    } else {
        printf("Anh hien tai: (Chua tai anh)\n");
    }
    printf("1.  Tai anh PGM (.pgm)\n");
    printf("2.  Lat ngang (Flip Horizontal)\n");
    printf("3.  Lat doc (Flip Vertical)\n");
    printf("4.  Xoay 90 do cung chieu kim dong ho\n");
    printf("5.  Xoay 90 do nguoc chieu kim dong ho\n");
    printf("6.  Dao mau am ban (Invert)\n");
    printf("7.  Dieu chinh do sang (delta)\n");
    printf("8.  Dieu chinh do tuong phan (factor)\n");
    printf("9.  Lam mo trung binh 3x3 (Box Blur)\n");
    printf("10. Phat hien bien (Sobel)\n");
    printf("11. Luu anh ra file (chon P2 / P5)\n");
    printf("0.  Thoat\n");
    printf("====================================================\n");
}

static int run_menu(void) {
    PGMImage *img = NULL;

    for (;;) {
        print_menu(img);

        int choice = -1;
        int status = read_int("Chon chuc nang: ", &choice);
        if (status < 0) break;
        if (status == 0) {
            fprintf(stderr, "Loi: Vui long nhap so nguyen hop le.\n");
            continue;
        }
        if (choice == 0) break;

        if (choice >= 2 && choice <= 11 && !img) {
            fprintf(stderr, "Loi: Hay tai anh truoc (chon 1).\n");
            continue;
        }

        switch (choice) {
            case 1: {
                char path[512];
                if (!read_line("Nhap duong dan file PGM: ", path, sizeof(path))) {
                    goto done;
                }
                if (path[0] == '\0') {
                    fprintf(stderr, "Loi: Duong dan khong duoc de trong.\n");
                    break;
                }
                PGMImage *next = pgm_load(path);
                if (!next) {
                    fprintf(stderr, "Loi: Khong doc duoc file '%s'.\n", path);
                } else {
                    pgm_free(img);
                    img = next;
                    printf("Tai anh thanh cong (%dx%d, max=%d, %s).\n",
                           img->width, img->height, img->max_val, img->magic);
                }
                break;
            }
            case 2:
                if (pgm_flip_horizontal(img) == 0) printf("Da lat ngang.\n");
                else fprintf(stderr, "Loi: Lat ngang that bai.\n");
                break;
            case 3:
                if (pgm_flip_vertical(img) == 0) printf("Da lat doc.\n");
                else fprintf(stderr, "Loi: Lat doc that bai.\n");
                break;
            case 4:
                if (pgm_rotate_90_cw(img) == 0) printf("Da xoay 90 do cung chieu.\n");
                else fprintf(stderr, "Loi: Xoay anh that bai.\n");
                break;
            case 5:
                if (pgm_rotate_90_ccw(img) == 0) printf("Da xoay 90 do nguoc chieu.\n");
                else fprintf(stderr, "Loi: Xoay anh that bai.\n");
                break;
            case 6:
                if (pgm_invert(img) == 0) printf("Da dao mau am ban.\n");
                else fprintf(stderr, "Loi: Dao mau that bai.\n");
                break;
            case 7: {
                char prompt[64];
                snprintf(prompt, sizeof(prompt),
                         "Nhap delta (-%d..%d): ", img->max_val, img->max_val);
                int delta = 0;
                int st = read_int(prompt, &delta);
                if (st < 0) goto done;
                if (st == 0 || delta < -img->max_val || delta > img->max_val) {
                    fprintf(stderr, "Loi: Gia tri delta khong hop le.\n");
                    break;
                }
                if (pgm_adjust_brightness(img, delta) == 0) printf("Da cap nhat do sang.\n");
                else fprintf(stderr, "Loi: Chinh do sang that bai.\n");
                break;
            }
            case 8: {
                double factor = 0.0;
                int st = read_double("Nhap factor (so thuc, vd 1.2): ", &factor);
                if (st < 0) goto done;
                if (st == 0) {
                    fprintf(stderr, "Loi: Gia tri factor khong hop le.\n");
                    break;
                }
                if (pgm_adjust_contrast(img, factor) == 0) printf("Da cap nhat do tuong phan.\n");
                else fprintf(stderr, "Loi: Chinh do tuong phan that bai.\n");
                break;
            }
            case 9:
                if (pgm_box_blur(img) == 0) printf("Da lam mo 3x3.\n");
                else fprintf(stderr, "Loi: Lam mo that bai.\n");
                break;
            case 10:
                if (pgm_sobel_edge(img) == 0) printf("Da phat hien bien Sobel.\n");
                else fprintf(stderr, "Loi: Phat hien bien that bai.\n");
                break;
            case 11: {
                char out_path[512];
                if (!read_line("Nhap duong dan file luu: ", out_path, sizeof(out_path))) {
                    goto done;
                }
                if (out_path[0] == '\0') {
                    fprintf(stderr, "Loi: Duong dan luu khong hop le.\n");
                    break;
                }
                int fmt = 2;
                int st = read_int("Chon dinh dang (2 = P2 ASCII, 5 = P5 Binary): ", &fmt);
                if (st < 0) goto done;
                if (st == 0 || (fmt != 2 && fmt != 5)) {
                    fprintf(stderr, "Loi: Dinh dang chi ho tro 2 hoac 5.\n");
                    break;
                }
                PGMImage tmp = *img;
                memcpy(tmp.magic, (fmt == 5) ? "P5" : "P2", 3);
                if (pgm_save(out_path, &tmp) == 0) {
                    printf("Da luu anh '%s' (%s).\n", out_path, tmp.magic);
                } else {
                    fprintf(stderr, "Loi: Luu anh that bai.\n");
                }
                break;
            }
            default:
                fprintf(stderr, "Loi: Lua chon khong ton tai.\n");
                break;
        }
    }

done:
    pgm_free(img);
    return 0;
}

static int run_cli(int argc, char *argv[]) {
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

int main(int argc, char *argv[]) {
    if (argc == 1) return run_menu();
    return run_cli(argc, argv);
}
