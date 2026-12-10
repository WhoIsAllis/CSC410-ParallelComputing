#ifndef A5_SOBEL_IMAGE_H
#define A5_SOBEL_IMAGE_H

using SobelFilter = void (*)(const unsigned char *input, unsigned char *output, int width, int height);

int run_sobel(int argc, char **argv, const char *defaultOutput, SobelFilter filter);

#endif
