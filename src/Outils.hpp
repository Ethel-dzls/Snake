#pragma once

#include <vector>

#include "Position.hpp"
#include "Plateau.hpp"
#include "Snake.hpp"

bool est_sur_serpent(Position const& pos, Snake const& snake);

bool est_accessible(Position const& depart, Position const& arrivee,
                    Plateau const& plateau, Snake const& snake);

Position spawn_position(Plateau const& plateau, Snake const& snake,
                        std::vector<Position> const& positions_interdites);

bool mange_position(Position const& prochaine_tete, Position const& objet);