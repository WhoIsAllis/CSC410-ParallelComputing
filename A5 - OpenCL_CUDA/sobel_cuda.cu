#include <cuda_runtime.h>

#include "sobel_image.h"

__constant__ int gx[9] = {-1, 0, 1, -2, 0, 2, -1, 0, 1};
__constant__ int gy[9] = {-1, -2, -1, 0, 0, 0, 1, 2, 1};

__global__ void sobel(const unsigned char *input, unsigned char *output, int width, int height, size_t pixels)
{
    const size_t index = static_cast<size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (index >= pixels) {
        return;
    }

    const int x = static_cast<int>(index % width);
    const int y = static_cast<int>(index / width);
    const size_t pixel = index * 3;
    const bool border = x == 0 || y == 0 || x == width - 1 || y == height - 1;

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
                const size_t neighbor = (static_cast<size_t>(y + dy) * width + (x + dx)) * 3;
                const int value = input[neighbor + channel];
                sumX += value * gx[weight];
                sumY += value * gy[weight];
            }
        }

        const float magnitude = 2.0f * sqrtf(static_cast<float>(sumX * sumX + sumY * sumY));
        output[pixel + channel] = static_cast<unsigned char>(fminf(magnitude, 255.0f));
    }
}

static void run_cuda(const unsigned char *input, unsigned char *output, int width, int height)
{
    const size_t pixels = static_cast<size_t>(width) * height;
    const size_t bytes = pixels * 3;
    unsigned char *dInput, *dOutput;
    cudaMalloc(&dInput, bytes);
    cudaMalloc(&dOutput, bytes);
    cudaMemcpy(dInput, input, bytes, cudaMemcpyHostToDevice);

    constexpr unsigned int threads = 256;
    const unsigned int blocks = static_cast<unsigned int>((pixels + threads - 1) / threads);
    sobel<<<blocks, threads>>>(dInput, dOutput, width, height, pixels);
    cudaMemcpy(output, dOutput, bytes, cudaMemcpyDeviceToHost);
    cudaFree(dInput);
    cudaFree(dOutput);
}

int main(int argc, char **argv)
{
    return run_sobel(argc, argv, "output_sobel_cuda.bmp", run_cuda);
}
