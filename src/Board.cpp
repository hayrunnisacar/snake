#include "Board.hpp"

Board create_board(int width, int height) {
    Board board {};
    board.width = width;
    board.height = height;

    // je remplis le plateau ligne par ligne
    for (int y{0}; y < height; ++y){
        std::vector<char> new_line {};

        for (int x{0}; x < width; ++x){
            if (y == 0 || x == 0 || y == height - 1 || x == width - 1) {
                new_line.push_back('#');
            } else{
                new_line.push_back(' ');
            }
        }
        board.cells.push_back(new_line);
    }
    return board;
}

bool is_wall(Board const& board, Position const& pos) {
    // hors plateau = mur
    if(pos.x < 0 || pos.x >= board.width || pos.y < 0 || pos.y >= board.height){
        return true;
    } else {
        return board.cells[pos.y][pos.x] == '#';
    }
}