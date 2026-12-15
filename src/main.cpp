#include <chrono>
#include <iostream>
#include <thread>

#include <terminal_ctrl.hpp>

#include "Board.hpp"
#include "Display.hpp"
#include "Food.hpp"
#include "Position.hpp"
#include "Snake.hpp"

int main() {
    char choice {};

    std::cout << "Bienvenue dans le jeu du Snake\n\n";
    std::cout << "Vous pourrez jouer avec les touches flèches de votre clavier ou avec les touches z, q, s et d.\n\n";
    std::cout << "Choisissez la taille du plateau :\n";
    std::cout << "1. Petit (15x15)\n";
    std::cout << "2. Moyen (20x20)\n";
    std::cout << "3. Grand (30x20)\n\n";

    std::cout << "Écrivez le numéro du plateau souhaité (Si votre choix ne correspond à aucun des plateaux proposés, vous jouerez sur un plateau de 20x20) :\n";
    std::cin >> choice;

    Board board {};

    switch (choice){
        case '1':
            board = create_board(15, 15);
            break;
        case '2':
            board = create_board(20, 20);
            break;
        case '3':
            board = create_board(30, 20);
            break;
        default:
            board = create_board(20, 20);
            break;
    }


    //Linux et MacOS -> lire les touches sans appuyer sur Entrée
    terminal_ctrl::RawModeGuard raw_mode {};
    terminal_ctrl::save_default_attributes();
    // Curseur caché
    terminal_ctrl::set_cursor_visibility(false);

    Snake snake{
        create_snake(Position{board.width / 2, board.height / 2}, 3)
    };
    Food food{
        spawn_food(board, snake)
    };

    bool running {true};

    while (running) {
        terminal_ctrl::clear_screen();
        terminal_ctrl::set_cursor_position(1, 1);

        //Mon plateau de jeu n'était pas correct quand le terminal était trop petit. Solution : "get_terminal_size"
        unsigned int width {};
        unsigned int height {};

        if (terminal_ctrl::get_terminal_size(width, height)){
            if (width < static_cast<unsigned int>(board.width) || height < static_cast<unsigned int>(board.height) + 3){
                terminal_ctrl::set_cursor_position(1, 1);
                std::cout << "Le terminal est trop petit (" << width << "x" << height << "). Agrandissez la fenetre.\n";
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
                continue;
            }
        }

        while (std::optional<terminal_ctrl::KeyCode> const key { terminal_ctrl::get_key_non_blocking() }) {
            if (*key == terminal_ctrl::KeyCode::KEY_ESCAPE) {
                running = false;
            } else if (*key == terminal_ctrl::KeyCode::KEY_UP || *key == terminal_ctrl::KeyCode::KEY_z){
                change_direction(snake, Direction::Up);
            } else if (*key == terminal_ctrl::KeyCode::KEY_DOWN || *key == terminal_ctrl::KeyCode::KEY_s){
                change_direction(snake, Direction::Down);
            } else if (*key == terminal_ctrl::KeyCode::KEY_LEFT || *key == terminal_ctrl::KeyCode::KEY_q){
                change_direction(snake, Direction::Left);
            } else if (*key == terminal_ctrl::KeyCode::KEY_RIGHT || *key == terminal_ctrl::KeyCode::KEY_d){
                change_direction(snake, Direction::Right);
            }
        }

        //Colisions mur et lui meme
        if (is_wall(board, next_head_position(snake)) || snake_himself(snake)){
            running = false;
            continue;
        }

        //Génération de food
        bool eat {false};
        if (next_head_position(snake) == food.position_food) {
            eat = true;
            snake.score += 1;
            food = spawn_food(board, snake);
        }

        // Déplace le serpent d'une case (pas encore de nourriture ici -> false)
        move_snake(snake, eat);

        draw(board, snake, food);

        // Simule une frame avec une pause: ajustez la durée pour changer la vitesse du jeu
        std::this_thread::sleep_for(std::chrono::milliseconds(150));
    }

    draw_game_over(snake.score);
    while (terminal_ctrl::get_key_non_blocking() != terminal_ctrl::KeyCode::KEY_ESCAPE){
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    terminal_ctrl::restore_default_attributes();
    // Restaure le curseur et efface l'écran avant de quitter
    terminal_ctrl::set_cursor_visibility(true);
    terminal_ctrl::clear_screen();
}