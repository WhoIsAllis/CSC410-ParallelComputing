#include "milling.h"
#include <cuda_runtime.h>

void check(cudaError_t result)
{
    if (result != cudaSuccess) {
        fprintf(stderr, "CUDA Error: %s\n", cudaGetErrorString(result));
        exit(1);
    }
}

__global__ void mill(float *heights, const ToolPosition *path, int count, int size, float cellWidth, float cellLength, float height, float radiusSquared)
{
    int column = blockIdx.x * blockDim.x + threadIdx.x;
    int row = blockIdx.y * blockDim.y + threadIdx.y;
    if (column >= size || row >= size)
        return;

    float x = (column + 0.5f) * cellWidth;
    float y = (row + 0.5f) * cellLength;
    for (int i = 0; i < count; i++) {
        float dx = x - path[i].x;
        float dy = y - path[i].y;
        if (dx * dx + dy * dy <= radiusSquared && path[i].z < height) height = path[i].z;
    }
    heights[row * size + column] = height;
}

int main(int argc, char **argv)
{
    int gridSize = argc > 1 ? atoi(argv[1]) : 1024;
    int trials = argc > 2 ? atoi(argv[2]) : 5;
    int blockSize = argc > 3 ? atoi(argv[3]) : 16;
    int stepover = argc > 4 ? atoi(argv[4]) : 5;

    if (argc > 5 || gridSize < 1 || gridSize > 46340 || trials < 1 || stepover < 1 || blockSize < 1 || blockSize > 32) {
        fprintf(stderr, "Usage: %s [grid size] [trials] [block size 1-32] [stepover]\n", argv[0]);
        return 1;
    }

    std::vector<ToolPosition> path = createToolpath(stepover);
    std::vector<float> heights(gridSize * gridSize);
    double totalTime = 0.0;

    printf("CUDA   Grid: %d x %d   Stepover: %d   Positions: %d\n", gridSize, gridSize, stepover, (int)path.size());
    printf("Block: %d x %d\n", blockSize, blockSize);

    float *dHeights;
    ToolPosition *dPath;
    size_t heightBytes = heights.size() * sizeof(float);
    size_t pathBytes = path.size() * sizeof(ToolPosition);
    check(cudaMalloc(&dHeights, heightBytes));
    check(cudaMalloc(&dPath, pathBytes));
    check(cudaMemcpy(dPath, path.data(), pathBytes, cudaMemcpyHostToDevice));

    int blocks = (gridSize + blockSize - 1) / blockSize;
    dim3 grid(blocks, blocks);
    dim3 block(blockSize, blockSize);
    cudaEvent_t start, stop;
    check(cudaEventCreate(&start));
    check(cudaEventCreate(&stop));

    for (int trial = -1; trial < trials; trial++) {
        check(cudaEventRecord(start));
        mill<<<grid, block>>>(dHeights, dPath, (int)path.size(), gridSize, stockWidth / gridSize, stockLength / gridSize, stockHeight, toolDiameter * toolDiameter / 4.0f);
        check(cudaGetLastError());
        check(cudaEventRecord(stop));
        check(cudaEventSynchronize(stop));
        
        if (trial < 0){
            continue;
        }
            
        float milliseconds;
        check(cudaEventElapsedTime(&milliseconds, start, stop));
        double seconds = milliseconds / 1000.0;
        totalTime += seconds;
        printf("Trial %d: %.6f Seconds\n", trial + 1, seconds);
    }

    check(cudaMemcpy(heights.data(), dHeights, heightBytes, cudaMemcpyDeviceToHost));
    cudaEventDestroy(start);
    cudaEventDestroy(stop);
    cudaFree(dHeights);
    cudaFree(dPath);

    printf("Average Time: %.6f Seconds\n", totalTime / trials);
    printf("Material Removed: %.6f Cubic Units\n", materialRemoved(heights));
    return checkResult(heights, path, gridSize);
}
