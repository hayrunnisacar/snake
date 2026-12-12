#include <cstdlib>
#include <vector>

#include "Food.hpp"

bool is_on_snake(Snake const& snake, Position const& position){
    for (int i {0}; i < static_cast<int>(snake.body.size()); ++i){
        if (snake.body[i] == position) {
            return true;
        }
    } return false;
}

Food spawn_food(Board const& board, Snake const& snake){
    std::vector<Position> free_cells {};

    for (int y {0}; y < board.height; ++y) {
        for (int x {0}; x < board.width; ++x) {
            Position position {x, y};

            //Sur le mur ou le serpent ?
            if (is_wall(board, position) || is_on_snake(snake, position)) {
                continue;
            }

            free_cells.push_back(position);
        }
    }

    //Génération de food
    Food food {};
    if (!free_cells.empty()) {
        int nb_free_cells {static_cast<int>(free_cells.size())};

        int index {std::rand() % nb_free_cells};
        food.position_food = free_cells[index];
    }

    return food;
}