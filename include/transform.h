#ifndef TRANSFORM_H
#define TRANSFORM_H

#include "pgm.h"

int pgm_flip_horizontal(PGMImage *img);
int pgm_flip_vertical(PGMImage *img);
int pgm_rotate_90_cw(PGMImage *img);
int pgm_rotate_90_ccw(PGMImage *img);

int pgm_invert(PGMImage *img);
int pgm_adjust_brightness(PGMImage *img, int delta);
int pgm_adjust_contrast(PGMImage *img, double factor);

int pgm_box_blur(PGMImage *img);
int pgm_sobel_edge(PGMImage *img);

#endif 
