#pragma once

#include "Board.hpp"
#include "Snake.hpp"
#include "Food.hpp"

void draw(Board const& board, Snake const& snake, Food const& food);

void draw_game_over(int score);