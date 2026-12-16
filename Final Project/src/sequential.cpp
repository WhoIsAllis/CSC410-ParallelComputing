#include "milling.h"
#include <chrono>

int main(int argc, char **argv)
{
    int gridSize = argc > 1 ? atoi(argv[1]) : 1024;
    int trials = argc > 2 ? atoi(argv[2]) : 5;
    int stepover = argc > 3 ? atoi(argv[3]) : 5;

    if (argc > 4 || gridSize < 1 || gridSize > 46340 || trials < 1 || stepover < 1) {
        fprintf(stderr, "Usage: %s [grid size] [trials] [stepover]\n", argv[0]);
        return 1;
    }

    std::vector<ToolPosition> path = createToolpath(stepover);
    std::vector<float> heights(gridSize * gridSize);
    double totalTime = 0.0;

    printf("Sequential   Grid: %d x %d   Stepover: %d   Positions: %d\n", gridSize, gridSize, stepover, (int)path.size());

    for (int trial = 0; trial < trials; trial++) {
        auto start = std::chrono::steady_clock::now();
        sequential(heights, path, gridSize);
        auto stop = std::chrono::steady_clock::now();
        double seconds = std::chrono::duration<double>(stop - start).count();
        totalTime += seconds;
        printf("Trial %d: %.6f Seconds\n", trial + 1, seconds);
    }

    printf("Average Time: %.6f Seconds\n", totalTime / trials);
    printf("Material Removed: %.6f Cubic Units\n", materialRemoved(heights));
    return 0;
}
