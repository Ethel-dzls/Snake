#pragma once

#include <vector>
#include "Position.hpp"

struct Plateau;

enum class Direction {
    Up,
    Down,
    Left,
    Right
};

struct Snake {
    std::vector<Position> body{};
    Direction direction{Direction::Up};
    int score{0};
};

Snake init_snake(Plateau const& plateau);

Position nv_pos_tete(Position pos_tete, Direction dir);

std::vector<Position> deplacement_corps(
    std::vector<Position> pos_snake,
    Position ancienne_pos_tete
);

bool verif_auto_collision(Snake const& snake);

void changer_dir(Snake& snake, Direction nv_dir);

Position prochaine_tete(Snake const& snake);

bool collision_serpent(Snake const& snake, Position pos);

void grandir_serpent(Snake& snake);

//Amélioration :
void teleportation (Position& nv_pos_tete, Plateau const& plateau);