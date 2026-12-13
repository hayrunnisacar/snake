#include <iostream>
#include <terminal_ctrl.hpp>

#include "Display.hpp"

void draw(Board const& board, Snake const& snake, Food const& food){
    //Curseur en haut à gauche
    terminal_ctrl::set_cursor_position(1, 1);
    std::cout << "Score : " << snake.score;

    terminal_ctrl::set_cursor_position(1, 2);
    std::cout << "Appuyez sur Echap pour quitter" << std::flush;

    for (int y {0}; y < board.height; ++y){
        terminal_ctrl::set_cursor_position(1, y + 3);

        for (int x {0}; x < board.width; ++x){
            Position position {x, y};
            //y,x et non x,y car y->ligne et x->colonne
            char cell {board.cells[y][x]};

            if (food.position_food == position){
                cell = '.';
            }
            
            for (int i {1}; i < static_cast<int>(snake.body.size()); ++i){
                if (snake.body[i] == position){
                    cell = 'o';
                }
            }
            
            if (!snake.body.empty() && snake.body[0] == position){
                cell = 'O';
            }
            std::cout << cell;
        }
    }
    std::cout << std::flush;
}

void draw_game_over(int score){
    terminal_ctrl::clear_screen();
    terminal_ctrl::set_cursor_position(1, 1);

    std::cout << "GAME OVER\n";
    std::cout << "Votre score final : " << score << "\n";
    std::cout << "Appuyez sur Echap pour quitter\n" << std::flush;
}