#pragma once

#include <vector>

#include "Position.hpp"

// Plateau
struct Board {
    int width {};
    int height {};
    std::vector<std::vector<char>> cells {};
};

// Création plateau
Board create_board(int width, int height);

// Mur(hors plateau inclus) ?
bool is_wall(Board const& board, Position const& position);