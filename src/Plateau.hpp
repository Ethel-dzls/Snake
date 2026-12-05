#pragma once

#include "Position.hpp"

struct Snake;

//Structure du plateau 
struct Plateau {
    int width;
    int height;

    //x augmente vers la droite, y augmente vers le bas
    bool est_un_mur(Position pos) const {
        return pos.x == 0 || pos.x == width - 1 ||
               pos.y == 0 || pos.y == height - 1 ||
               pos.x < 0 || pos.x >= width ||
               pos.y < 0 || pos.y >= height;
    }
};

void draw(Plateau const& plateau, Snake const& snake, Position const& food);

bool collision_mur(Plateau const& plateau, Position pos);

Plateau choix_dim ();