#include "milling.h"
#include <omp.h>

void openmp(std::vector<float>& heights, const std::vector<ToolPosition>& path, int gridSize)
{
    float cellWidth = stockWidth / gridSize;
    float cellLength = stockLength / gridSize;
    float radiusSquared = toolDiameter * toolDiameter / 4.0F;

    #pragma omp parallel for schedule(static)
    for (int row = 0; row < gridSize; row++) {
        float y = (row + 0.5F) * cellLength;
        for (int column = 0; column < gridSize; column++) {
            float x = (column + 0.5F) * cellWidth;
            float height = stockHeight;

            for (const ToolPosition& position : path) {
                float dx = x - position.x;
                float dy = y - position.y;
                if (dx * dx + dy * dy <= radiusSquared) {
                    height = std::min(height, position.z);
                }
            }
            heights[row * gridSize + column] = height;
        }
    }
}

int main(int argc, char **argv)
{
    int gridSize = argc > 1 ? atoi(argv[1]) : 1024;
    int trials = argc > 2 ? atoi(argv[2]) : 5;
    int threads = argc > 3 ? atoi(argv[3]) : 8;
    int stepover = argc > 4 ? atoi(argv[4]) : 5;

    if (argc > 5 || gridSize < 1 || gridSize > 46340 || trials < 1 || stepover < 1 || threads < 1) {
        fprintf(stderr, "Usage: %s [grid size] [trials] [threads] [stepover]\n", argv[0]);
        return 1;
    }

    std::vector<ToolPosition> path = createToolpath(stepover);
    std::vector<float> heights(gridSize * gridSize);
    double totalTime = 0.0;

    printf("OpenMP   Grid: %d x %d   Stepover: %d   Positions: %d\n", gridSize, gridSize, stepover, (int)path.size());
    omp_set_num_threads(threads);
    printf("Threads: %d\n", threads);

    for (int trial = 0; trial < trials; trial++) {
        double start = omp_get_wtime();
        openmp(heights, path, gridSize);
        double seconds = omp_get_wtime() - start;
        totalTime += seconds;
        printf("Trial %d: %.6f Seconds\n", trial + 1, seconds);
    }

    printf("Average Time: %.6f Seconds\n", totalTime / trials);
    printf("Material Removed: %.6f Cubic Units\n", materialRemoved(heights));
    return checkResult(heights, path, gridSize);
}
