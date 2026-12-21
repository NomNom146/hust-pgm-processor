#ifndef PGM_H
#define PGM_H

#include <stdio.h>

typedef struct {
    char magic[3];          
    int width;            
    int height;             
    int max_val;           
    unsigned char **pixels;
} PGMImage;

PGMImage* pgm_create(int width, int height, int max_val, const char *magic);
unsigned char** pgm_alloc_pixels(int width, int height);
void pgm_free_pixels(unsigned char **pixels, int height);
void pgm_free(PGMImage *img);

PGMImage* pgm_load(const char *filename);
int pgm_save(const char *filename, const PGMImage *img);

#endif 
