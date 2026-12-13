#include <vector>
#include <cstdlib>

#include "Outils.hpp"


// Vérifier si une position est occupée par le serpent

bool est_sur_serpent(Position const& pos, Snake const& snake)
{
    for (int k{0}; k < snake.body.size(); k++)
    {
        if (snake.body[k] == pos)
        {
            return true;
        }
    }

    return false;
}


// Vérifier si une position est accessible depuis la tête du serpent

bool est_accessible(Position const& depart, Position const& arrivee,
                    Plateau const& plateau, Snake const& snake)
{
    std::vector<Position> a_verifier;
    std::vector<Position> visites;

    a_verifier.push_back(depart);
    visites.push_back(depart);

    for (int i = 0; i < a_verifier.size(); i++)
    {
        Position pos = a_verifier[i];

        if (pos == arrivee)
        {
            return true;
        }

        // Les quatre cases voisines

        Position voisins[4] = {
            {pos.x, pos.y - 1},
            {pos.x, pos.y + 1},
            {pos.x - 1, pos.y},
            {pos.x + 1, pos.y}
        };

        for (int j = 0; j < 4; j++)
        {
            Position voisin = voisins[j];

            bool deja_visite = false;
            bool sur_serpent = false;

            // Vérifier si la case a déjà été visitée

            for (Position visite : visites)
            {
                if (voisin == visite)
                {
                    deja_visite = true;
                }
            }

            // Vérifier si la case est occupée par le serpent

            for (int k = 1; k < snake.body.size(); k++)
            {
                if (voisin == snake.body[k])
                {
                    sur_serpent = true;
                }
            }

            if (deja_visite == false && sur_serpent == false &&
                plateau.est_un_mur(voisin) == false)
            {
                a_verifier.push_back(voisin);
                visites.push_back(voisin);
            }
        }
    }

    return false;
}


// Générer une position libre et accessible

Position spawn_position(Plateau const& plateau, Snake const& snake,
                        std::vector<Position> const& positions_interdites)
{
    Position pos;

    bool position_interdite;

    do
    {
        pos.x = 1 + std::rand() % (plateau.width - 2);
        pos.y = 1 + std::rand() % (plateau.height - 2);

        position_interdite = false;

        for (Position interdite : positions_interdites)
        {
            if (pos == interdite)
            {
                position_interdite = true;
            }
        }

    } while (est_sur_serpent(pos, snake) ||
             plateau.est_un_mur(pos) ||
             est_accessible(snake.body[0], pos, plateau, snake) == false ||
             position_interdite);

    return pos;
}


// Vérifier si le serpent atteint un objet

bool mange_position(Position const& prochaine_tete, Position const& objet)
{
    return prochaine_tete == objet;
}