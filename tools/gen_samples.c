/* tools/gen_samples.c - chay 1 lan de tao thu muc samples/ */
#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
#include <direct.h>
#define MKDIR(d) _mkdir(d)
#else
#include <sys/stat.h>
#define MKDIR(d) mkdir(d, 0755)
#endif

int main(void) {
    MKDIR("samples");

    /* 1. Chu H (P2 + comment) */
    FILE *f = fopen("samples/letter_h_p2.pgm", "w");
    if (f) {
        fprintf(f, "P2\n# Mau chu H 5x5\n5 5\n255\n");
        int h[5][5] = {
            {0,255,255,255,0}, {0,255,255,255,0}, {0,0,0,0,0},
            {0,255,255,255,0}, {0,255,255,255,0}
        };
        for (int r = 0; r < 5; ++r) {
            for (int c = 0; c < 5; ++c) fprintf(f, "%d%c", h[r][c], c == 4 ? '\n' : ' ');
        }
        fclose(f);
    }

    /* 2. Gradient 16x16 (P2) */
    f = fopen("samples/gradient_p2.pgm", "w");
    if (f) {
        fprintf(f, "P2\n16 16\n255\n");
        for (int r = 0; r < 16; ++r) {
            for (int c = 0; c < 16; ++c) {
                int v = (c * 255) / 15;
                fprintf(f, "%d%c", v, c == 15 ? '\n' : ' ');
            }
        }
        fclose(f);
    }

    /* 3. Ban co 8x8 (P5 Binary) */
    f = fopen("samples/checker_p5.pgm", "wb");
    if (f) {
        fprintf(f, "P5\n8 8\n255\n");
        for (int r = 0; r < 8; ++r) {
            for (int c = 0; c < 8; ++c) {
                unsigned char px = (unsigned char)(((r + c) % 2 == 0) ? 255 : 0);
                fwrite(&px, 1, 1, f);
            }
        }
        fclose(f);
    }

    /* 4. File loi header de test CLI */
    f = fopen("samples/invalid_header.pgm", "w");
    if (f) {
        fprintf(f, "P9\n-1 0\n99999\n");
        fclose(f);
    }

    printf("Da tao xong 4 file trong samples/\n");
    return 0;
}