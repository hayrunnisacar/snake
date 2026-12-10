#include "Snake.hpp"

Snake create_snake(Position start_position, int initial_size){
    Snake snake {};

    for (int i = 0; i < initial_size; i++){
        Position fragment {};
        fragment.x = start_position.x - i;
        fragment.y = start_position.y;
        snake.body.push_back(fragment);
    }
    return snake;
}

Position next_head_position(Snake const& snake){
    Position head {snake.body[0]};

    if (snake.direction == Direction::Up) {
        head.y = head.y-1;
    } else if (snake.direction == Direction::Right) {
        head.x = head.x+1;
    } else if (snake.direction == Direction::Down) {
        head.y = head.y+1;
    } else if (snake.direction == Direction::Left) {
        head.x = head.x-1;
    }
    return head;
}