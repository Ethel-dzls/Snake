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

bool est_accessible(Position const& depart, Position const& arrivee, Plateau const& plateau, Snake const& snake)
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

            for (int i{0}; i < visites.size(); i++)
            {
                Position visite = visites[i];
                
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


Position spawn_position(Plateau const& plateau, Snake const& snake, std::vector<Position> const& positions_interdites)
{
    std::vector<Position> positions_valides;

    // Parcourir les cases intérieures du plateau
    for (int y{1}; y < plateau.height - 1; y++)
    {
        for (int x{1}; x < plateau.width - 1; x++)
        {
            Position pos{x, y};

            bool position_interdite = false;

            for (int i{0}; i < positions_interdites.size(); i++)
            {
                Position interdite = positions_interdites[i];

                if (pos == interdite)
                {
                    position_interdite = true;
                }
            }

            if (est_sur_serpent(pos, snake) == false && plateau.est_un_mur(pos) == false && position_interdite == false && est_accessible(snake.body[0], pos, plateau, snake))
            {
                positions_valides.push_back(pos);
            }
        }
    }

    // Vérifier qu'il existe au moins une position valide
    if (positions_valides.empty())
    {
        return {-1, -1};
    }

    // Choisir une position valide au hasard
    int indice = std::rand() % positions_valides.size();

    return positions_valides[indice];
}



// Vérifier si le serpent atteint un objet

bool mange_position(Position const& prochaine_tete, Position const& objet)
{
    return prochaine_tete == objet;
}