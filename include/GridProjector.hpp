#pragma once

#include <vector>
#include <string>
#include <cstdint>
#include "Point3D.hpp"
#include "GridCell.hpp"

class GridProjector {
private:
    int width;
    int height;
    float minX, maxX;
    float minY, maxY;
    std::vector<GridCell> grid; // Flat 1D array for cache locality

public:
    GridProjector(int termWidth, int termHeight, float minX, float maxX, float minY, float maxY);
    
    // Process a vector of Point3D and map them onto the 2D grid
    void project(const std::vector<Point3D>& points);
    
    // Getters
    const std::vector<GridCell>& getGrid() const { return grid; }
    int getWidth() const { return width; }
    int getHeight() const { return height; }

    // Helper for Braille encoding
    static std::string maskToUtf8(uint8_t mask);
};
