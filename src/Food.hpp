#pragma once

#include "Position.hpp"
#include "Board.hpp"
#include "Snake.hpp"

struct Food {
    Position position_food {};
};

bool is_on_snake(Snake const& snake, Position const& position);

Food spawn_food(Board const& board, Snake const& snake);