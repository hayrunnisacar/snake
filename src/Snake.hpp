#pragma once

#include <vector>

#include "Position.hpp"

enum class Direction {
    Up,
    Right,
    Down,
    Left,
};

struct Snake {
    //body[0] = tete
    std::vector<Position> body {};
    Direction direction {Direction::Right};
    int score {};
};

Snake create_snake(Position start_position, int initial_size);

Position next_head_position(Snake const& snake);