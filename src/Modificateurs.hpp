#pragma once

#include "Position.hpp"
#include "Plateau.hpp"
#include "Snake.hpp"

int choix_modif();

bool modif_est_sur_serpent(Position pos, Snake const& snake);

bool est_accessible(Position const& depart, Position const& arrivee,
                    Plateau const& plateau, Snake const& snake);

Position spawn_modif(Plateau const& plateau, Snake const& snake, Position const& food);

bool eat_modif(Position prochaine_tete, Position modif);

void effet_ralentisseur(int& delai);