#pragma once

bool sur_serpent(Position pos, Snake const& snake);

bool ennemi_accessible(Position const& depart, Position const& arrivee, Plateau const& plateau, Snake const& snake);

Position spawn_enemy(Plateau const& plateau, Snake const& snake, Position const& food, Position const& modif, bool modif_present);

Position deplacement_enemy(Plateau const& plateau, Position const& pos_enemy);

bool collision_enemy(Position const& pos_enemy, Snake const& snake);