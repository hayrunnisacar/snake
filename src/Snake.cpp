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

void move_snake(Snake& snake, bool eat) {
    //Nouvelle position de la tete -> tout devant
    snake.body.insert(snake.body.begin(), next_head_position(snake));

    //Eat est faux ? Alors, on retire la queue (dernière case du tableau)
    //Eat est vrai ? Alors, on garde la queue
    if (!eat) {
        snake.body.pop_back();
    }
}

void change_direction(Snake& snake, Direction new_direction){
    if (snake.direction == Direction::Up && new_direction == Direction::Down) {
        return;
    }
    if (snake.direction == Direction::Right && new_direction == Direction::Left) {
        return;
    }
    if (snake.direction == Direction::Down && new_direction == Direction::Up) {
        return;
    }
    if (snake.direction == Direction::Left && new_direction == Direction::Right) {
        return;
    }
    snake.direction = new_direction;
}

bool snake_himself(Snake& snake){
    for (int i {0}; i < static_cast<int>(snake.body.size()); ++i) {
        if (snake.body[i] == next_head_position(snake)) {
            return true;
        }
    }
    return false;
}