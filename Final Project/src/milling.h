#pragma once

#include <algorithm>
#include <cstdio>
#include <cmath>
#include <cstdlib>
#include <vector>

struct ToolPosition {
    float x;
    float y;
    float z;
};

const float stockWidth = 100.0F;
const float stockLength = 100.0F;
const float stockHeight = 10.0F;
const float toolDiameter = 10.0F;
const float cutDepth = 2.0F;
const float sampleSpacing = 2.0F;

void addLine(std::vector<ToolPosition>& path, float x1, float y1, float x2, float y2)
{
    float dx = x2 - x1;
    float dy = y2 - y1;
    float distance = std::sqrt(dx * dx + dy * dy);
    int steps = static_cast<int>(std::ceil(distance / sampleSpacing));

    for (int i = path.empty() ? 0 : 1; i <= steps; i++) {
        float amount = static_cast<float>(i) / steps;
        path.push_back({x1 + amount * dx, y1 + amount * dy, stockHeight - cutDepth});
    }
}


std::vector<ToolPosition> createToolpath(float stepover)
{
    std::vector<ToolPosition> path;
    int rows = static_cast<int>(std::ceil(stockLength / stepover));

    for (int row = 0; row <= rows; row++) {
        float y = std::min(stockLength, row * stepover);
        float startX = row % 2 == 0 ? 0.0F : stockWidth;
        float endX = row % 2 == 0 ? stockWidth : 0.0F;

        if (!path.empty()) {
            addLine(path, path.back().x, path.back().y, startX, y);
        }
        addLine(path, startX, y, endX, y);
    }
    return path;
}

void sequential(std::vector<float>& heights, const std::vector<ToolPosition>& path, int gridSize)
{
    float cellWidth = stockWidth / gridSize;
    float cellLength = stockLength / gridSize;
    float radiusSquared = toolDiameter * toolDiameter / 4.0F;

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

double materialRemoved(const std::vector<float>& heights)
{
    double removedHeight = 0.0;
    for (float height : heights) {
        removedHeight += stockHeight - height;
    }
    
    return removedHeight * stockWidth * stockLength / heights.size();
}


int checkResult(const std::vector<float>& heights, const std::vector<ToolPosition>& path, int gridSize)
{
    std::vector<float> reference(heights.size());
    sequential(reference, path, gridSize);

    int errors = 0;
    for (size_t i = 0; i < heights.size(); i++) {
        if (heights[i] != reference[i])
            errors++;
    }

    printf("Cells different from sequential: %d\n", errors);
    return errors != 0;
}
