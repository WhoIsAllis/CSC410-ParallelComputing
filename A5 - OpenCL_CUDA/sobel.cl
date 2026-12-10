__constant int gx[9] = {-1, 0, 1, -2, 0, 2, -1, 0, 1};
__constant int gy[9] = {-1, -2, -1, 0, 0, 0, 1, 2, 1};

__kernel void sobel(__global const uchar *input, __global uchar *output, int width, int height)
{
    // One work-item handles one RGB pixel.
    const int x = (int)get_global_id(0);
    const int y = (int)get_global_id(1);
    const size_t pixel = ((size_t)y * width + x) * 3;
    const int border = x == 0 || y == 0 || x == width - 1 || y == height - 1;

    for (int channel = 0; channel < 3; ++channel) {
        if (border) {
            output[pixel + channel] = 0;
            continue;
        }

        int sumX = 0;
        int sumY = 0;
        for (int dy = -1; dy <= 1; ++dy) {
            for (int dx = -1; dx <= 1; ++dx) {
                const int weight = (dy + 1) * 3 + dx + 1;
                const size_t neighbor = ((size_t)(y + dy) * width + (x + dx)) * 3;
                const int value = input[neighbor + channel];
                sumX += value * gx[weight];
                sumY += value * gy[weight];
            }
        }

        const float magnitude = 2.0f * sqrt((float)(sumX * sumX + sumY * sumY));
        output[pixel + channel] = (uchar)fmin(magnitude, 255.0f);
    }
}
