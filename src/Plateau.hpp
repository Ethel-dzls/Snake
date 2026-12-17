#pragma once

#include <vector>

#include "Position.hpp"

struct Snake;

//Structure du plateau 
struct Plateau {
    int width;
    int height;
    std::vector<Position> murs{};

    bool est_un_mur(Position pos) const {
        // Vérification des bordures
        if (pos.x == 0 || pos.x == width - 1 ||
            pos.y == 0 || pos.y == height - 1 ||
            pos.x < 0 || pos.x >= width ||
            pos.y < 0 || pos.y >= height)
        {
            return true;
        }

        // Vérification des murs intérieurs
        for (Position mur : murs)
        {
            if (pos == mur)
            {
                return true;
            }
        }

        return false;
    }
};

std::vector<std::vector<char>> draw_init(Plateau const& plateau, Snake const& snake, Position const& food, int niveau);

void draw(std::vector<std::vector<char>>& ancienne_grille, Plateau const& plateau, Snake const& snake, Position const& food, Position const& modif, int type_modif, bool modif_present, Position const& enemy, bool enemy_present, int niveau);

bool collision_mur(Plateau const& plateau, Position pos);



//Les améliorations 

Plateau choix_dim ();

void mur_interieurs(Plateau& plateau, int niveau);

void mur_interieurs_aleatoires(Plateau& plateau, int niveau);