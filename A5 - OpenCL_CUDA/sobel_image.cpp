#include "sobel_image.h"

#include <cstdio>
#include <cstdlib>
#include <vector>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

int run_sobel(int argc, char **argv, const char *defaultOutput, SobelFilter filter)
{
    if (argc < 2) {
        std::fprintf(stderr, "Usage: %s <input_image_path> [output_bmp_path]\n", argv[0]);
        return EXIT_FAILURE;
    }

    int width, height, sourceChannels;
    unsigned char *input = stbi_load(argv[1], &width, &height, &sourceChannels, 3);
    if (!input) {
        std::fprintf(stderr, "Could not load image '%s'\n", argv[1]);
        return EXIT_FAILURE;
    }

    std::vector<unsigned char> output(static_cast<size_t>(width) * height * 3);
    filter(input, output.data(), width, height);
    stbi_image_free(input);

    const char *path = argc >= 3 ? argv[2] : defaultOutput;
    if (!stbi_write_bmp(path, width, height, 3, output.data())) {
        std::fprintf(stderr, "Could not write output!");
        return EXIT_FAILURE;
    }
    std::printf("Saved %d x %d to '%s'\n", width, height, path);
    return EXIT_SUCCESS;
}
