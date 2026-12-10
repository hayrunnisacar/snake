#pragma once

// coordonnées d'une case du plateau
struct Position {
    int x {};
    int y {};
};

// Même position ?
bool operator==(Position const& a, Position const& b);