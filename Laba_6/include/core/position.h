#pragma once
#include <cmath>

namespace game::core {
    struct Position {
        int x, y;
        Position(int x = 0, int y = 0) : x(x), y(y) {};
        
        double distanceTo(const Position& other) const {
            return std::sqrt(std::pow(x - other.x, 2) + std::pow(y - other.y, 2));
        }
        
        bool isValid() const { 
            return x >= 0 && x <= 500 && y >= 0 && y <= 500; 
        }
    };
}