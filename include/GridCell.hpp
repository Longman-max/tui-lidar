#pragma once
#include <limits>
#include <cstdint>

struct GridCell {
    uint8_t braille_mask = 0;
    int density = 0;
    float maxZ = -std::numeric_limits<float>::infinity();
};
