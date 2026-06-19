#include "GridProjector.hpp"
#include <algorithm>
#include <cmath>

GridProjector::GridProjector(int termWidth, int termHeight, float minX, float maxX, float minY, float maxY)
    : width(termWidth), height(termHeight), minX(minX), maxX(maxX), minY(minY), maxY(maxY) {
    if (width <= 0) width = 80;
    if (height <= 0) height = 24;
    grid.resize(width * height);
}

void GridProjector::project(const std::vector<Point3D>& points) {
    float rangeX = maxX - minX;
    float rangeY = maxY - minY;

    if (rangeX <= 0.0f) rangeX = 1.0f;
    if (rangeY <= 0.0f) rangeY = 1.0f;

    // Virtual resolution for 2x4 braille dot blocks
    int vWidth = width * 2;
    int vHeight = height * 4;

    for (const auto& p : points) {
        float normX = (p.x - minX) / rangeX;
        float normY = (p.y - minY) / rangeY;

        // Virtual coords
        int vCol = static_cast<int>(std::floor(normY * vWidth));
        int vRow = static_cast<int>(std::floor(normX * vHeight));

        vCol = std::max(0, std::min(vCol, vWidth - 1));
        vRow = std::max(0, std::min(vRow, vHeight - 1));

        // Actual terminal cell
        int termCol = vCol / 2;
        int termRow = vRow / 4;
        
        int index = termRow * width + termCol;

        // Sub-pixel index within the cell
        int dx = vCol % 2;
        int dy = vRow % 4;

        uint8_t dot = 0;
        if (dx == 0 && dy == 0) dot = 0x01;
        else if (dx == 0 && dy == 1) dot = 0x02;
        else if (dx == 0 && dy == 2) dot = 0x04;
        else if (dx == 1 && dy == 0) dot = 0x08;
        else if (dx == 1 && dy == 1) dot = 0x10;
        else if (dx == 1 && dy == 2) dot = 0x20;
        else if (dx == 0 && dy == 3) dot = 0x40;
        else if (dx == 1 && dy == 3) dot = 0x80;

        grid[index].braille_mask |= dot;
        grid[index].density++;
        if (p.z > grid[index].maxZ) {
            grid[index].maxZ = p.z;
        }
    }
}

std::string GridProjector::maskToUtf8(uint8_t mask) {
    std::string s;
    // Base codepoint for Braille is U+2800. In UTF-8, this is 3 bytes:
    // 0xE2 0xA0 0x80
    s.push_back(static_cast<char>(0xE2));
    s.push_back(static_cast<char>(0xA0 | (mask >> 6)));
    s.push_back(static_cast<char>(0x80 | (mask & 0x3F)));
    return s;
}
