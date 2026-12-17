#include <iostream>
#include <vector>
#include <cstdlib>
#include <string>

#include <terminal_ctrl.hpp>

const std::string VERT = "\033[32m";
const std::string ORANGE = "\033[38;5;208m";
const std::string ROUGE = "\033[31m";
const std::string ROSE = "\033[38;5;213m";
const std::string NORMAL = "\033[0m";

#include "Plateau.hpp"
#include "Snake.hpp"


//Affichage du plateau de jeu + Déplacement en temps réel

// # représente les murs
// O représente la tête du serpent
// o représente le corps du serpent
// * représente la nourriture
// Les modificateurs sont : 'G' = gèle, 'F' = fantôme et 'R' = ralentisseur
// 'X' représente l'ennemi


//Dessiner le plateau initial
std::vector<std::vector<char>> draw_init(Plateau const& plateau, Snake const& snake, Position const& food, int niveau)
{
    std::vector<std::vector<char>> grille(
        plateau.height,
        std::vector<char>(plateau.width, ' ')
    );

    //Couleur des murs : 
    std::string couleur_mur;

    //Murs verts pour le niveau facile
    if (niveau == 1)
    {
        couleur_mur = VERT;
    }

    //Murs orange pour le niveau moyen
    else if (niveau == 2)
    {
        couleur_mur = ORANGE;
    }

    //Murs rouges pour le niveau difficile
    else if (niveau == 3)
    {
        couleur_mur = ROUGE;
    }

   
    // Dessiner les bordures
    for (int i{0}; i < plateau.width; i++)
    {
        grille[0][i] = '#';
        grille[plateau.height - 1][i] = '#';
    }

    for (int j{0}; j < plateau.height; j++)
    {
        grille[j][0] = '#';
        grille[j][plateau.width - 1] = '#';
    }

    // Dessiner les murs intérieurs
    for (Position mur : plateau.murs)
    {
        grille[mur.y][mur.x] = '#';
    }

    
    // Dessiner le serpent
    grille[snake.body[0].y][snake.body[0].x] = 'O';

    for (int i{1}; i < snake.body.size(); i++)
    {
        grille[snake.body[i].y][snake.body[i].x] = 'o';
    }


    // Dessiner la nourriture
    grille[food.y][food.x] = '*';


    // Afficher la grille
    for (int j{0}; j < plateau.height; j++)
    {
        for (int i{0}; i < plateau.width; i++)
        {
            //Appliquer la couleur aux murs
            if (grille[j][i] == '#')
            {
                std::cout << couleur_mur << grille[j][i] << NORMAL ;
            }

            //Faire un serpent rose
            else if (grille[j][i] == 'o' || grille[j][i] == 'O')
            {
                std::cout << ROSE << grille[j][i] << NORMAL ;
            }

            else 
            {
                std::cout << grille[j][i];
            }
        }
        std::cout << '\n';
    }

    return grille;
}


//Modifier uniquement les cases qui ont changé
void draw(std::vector<std::vector<char>>& ancienne_grille, Plateau const& plateau, Snake const& snake, Position const& food, Position const& modif, int type_modif, bool modif_present, Position const& enemy, bool enemy_present, int niveau)
{
    //On crée une nouvelle grille de la taille du plateau
    std::vector<std::vector<char>> nv_grille(plateau.height,std::vector<char>(plateau.width, ' '));

    //Couleur des murs : 
    std::string couleur_mur;

    //Murs verts pour le niveau facile (et sans murs intérieurs)
    if (niveau == 1)
    {
        couleur_mur = VERT;
    }

    //Murs orange pour le niveau moyen
    else if (niveau == 2)
    {
        couleur_mur = ORANGE;
    }

    //Murs rouges pour le niveau difficile
    else if (niveau == 3)
    {
        couleur_mur = ROUGE;
    }

   
    // Dessiner les bordures
    for (int i{0}; i < plateau.width; i++)
    {
        nv_grille[0][i] = '#';
        nv_grille[plateau.height - 1][i] = '#';
    }

    for (int j{0}; j < plateau.height; j++)
    {
        nv_grille[j][0] = '#';
        nv_grille[j][plateau.width - 1] = '#';
    }

    // Dessiner les murs intérieurs
    for (Position mur : plateau.murs)
    {
        nv_grille[mur.y][mur.x] = '#';
    }

    
    // Dessiner le serpent
    nv_grille[snake.body[0].y][snake.body[0].x] = 'O';

    for (int i{1}; i < snake.body.size(); i++)
    {
        nv_grille[snake.body[i].y][snake.body[i].x] = 'o';
    }


    // Dessiner la nourriture
    if (food.x != -1 && food.y != -1)
    {
        nv_grille[food.y][food.x] = '*';
    }


    // Dessiner le modificateur s'il est présent
    //G = gèle, F = fantôme et R = ralentisseur
    if (modif_present == true)
    {
        if (type_modif == 0)
        {
            nv_grille[modif.y][modif.x] = 'G';
        }
        else if (type_modif == 1)
        {
            nv_grille[modif.y][modif.x] = 'F';
        }
        else if (type_modif == 2)
        {
            nv_grille[modif.y][modif.x] = 'R';
        }
    }


    // Dessiner l'ennemi s'il est présent
    if (enemy_present == true)
    {
        nv_grille[enemy.y][enemy.x] = 'X';
    }


    // Afficher la grille (redessiner uniquement ce qui a changé)

    //On parcourt tous les éléments de la grille sauf ceux qui correspondent aux murs extérieurs
    for (int j{1}; j < plateau.height - 1; j++)
    {
        for (int i{1}; i < plateau.width - 1; i++)
        {
            //Les cases à modifier
            if (nv_grille[j][i] != ancienne_grille[j][i])
            {
                //On place le curseur à la bonne position
                terminal_ctrl::set_cursor_position(i + 1, j + 1);

                //On affiche les nouveaux caractères 

                //En rose pour le serpent
                if (nv_grille[j][i] == 'o' || nv_grille[j][i] == 'O')
                {
                    std::cout << ROSE << nv_grille[j][i] << NORMAL ;
                }
                
                //Couleur normale pour les autres 
                else 
                {
                    std::cout << nv_grille[j][i];
                }
                
               
                //On actualise la grille
                ancienne_grille[j][i] = nv_grille[j][i];
            }
        }
    }
}



//Tester la collision avec le mur
bool collision_mur(Plateau const& plateau, Position pos)
{
    return plateau.est_un_mur(pos);
}


//Choisir si on veut des dimensions personnalisées ou définies


//Si on veut choisir les dimensions :
Plateau choix_dim ()
{
    std::cout << "Entrez la largeur du plateau (minimum 10) : ";
    int largeur;
    std::cin >> largeur;

    while (std::cin.fail() || largeur < 10)
    {
        std::cin.clear();
        std::cin.ignore(1000, '\n');

        std::cout << "Entrez une largeur valide (minimum 10) : ";
        std::cin >> largeur;
    }
    
    std::cout << "Entrez la hauteur du plateau (minimum 10) : ";
    int hauteur;
    std::cin >> hauteur;

    while (std::cin.fail() || hauteur < 10)
    {
        std::cin.clear();
        std::cin.ignore(1000, '\n');

        std::cout << "Entrez une hauteur valide (minimum 10) : ";
        std::cin >> hauteur;
    }

    return {largeur, hauteur};
}






//Les améliorations : 



//Positions définies des murs intérieurs
void mur_interieurs(Plateau& plateau, int niveau)
{
    //Petit plateau 
    if (plateau.width == 15 && plateau.height == 15)
    {
        //Niveau facile (1)
        if (niveau == 1)
        {
            plateau.murs = {{2, 4}, {3, 4}, {4, 4}, {5, 4}, 
            {9, 8}, {10, 8}, {11, 8}, {12, 8}, 
            {4, 10}, {4, 11}, {4, 12}, {4, 13} };
        }

        //Niveau moyen (2)
        else if (niveau == 2)
        {
            plateau.murs = {{4, 3}, {4, 4}, {4, 5}, {4, 6}, {4, 7}, {5, 7}, {6, 7},
            {2, 10}, {3, 10}, {4, 10},
            {10, 3}, {10, 4}, {10, 5}, {10, 6}, {10, 7}, {10, 8}, {10, 9}, {10, 10}, {11, 10}, {12, 10}
            };
        }

        //Niveau difficile (3)
        else if (niveau == 3)
        {
            plateau.murs = {{5, 2}, {6, 2}, {7, 2}, {8, 2}, 
            {2, 5}, {3, 5}, {4, 5}, {5, 5}, {8, 5}, {9, 5}, {10, 5}, {11, 5}, {12, 5},
            {3, 8}, {4, 8}, {5, 8}, {6, 8}, {7, 8}, {10, 8}, {11, 8}, {12, 8},
            {2, 11}, {3, 11}, {4, 11}, {5, 11}, {8, 11}, {9, 11}, {10, 11}, {11, 11}, {12, 11},
            };
        }
    }



    //Plateau moyen
    else if (plateau.width == 20 && plateau.height == 20)
    {
        //Niveau facile (1)
        if (niveau == 1)
        {
            plateau.murs = {{2, 5}, {3, 5}, {4, 5}, {5, 5}, {6, 5}, {7, 5}, {8, 5},
            {12, 12}, {13, 12}, {14, 12}, {15, 12}, {16, 12}, {17, 12},
            {4, 14}, {4, 15}, {4, 16}, {4, 17}, {4, 18}
            };
        }

        //Niveau moyen (2)
        else if (niveau == 2)
        {
            plateau.murs = {{5, 3}, {5, 4}, {5, 5}, {5, 6}, {5, 7}, {5, 8}, {5, 9}, {5, 10}, {5, 11}, {5, 12}, {6, 12}, {7, 12}, {8, 12}, {9, 12}, 
            {3, 15}, {4, 15}, {5, 15}, {6, 15}, {7, 15}, {8, 15},
            {12, 3}, {12, 4}, {12, 5}, {12, 6}, {12, 7}, {12, 8}, {12, 9}, {12, 10}, {12, 11}, {12, 12}, {12, 13}, {12, 14}, {12, 15}, {12, 16}, {13, 16}, {14, 16}, {15, 16}, {16, 16}, {17, 16}
            };
        }

        //Niveau difficile (3)
        else if (niveau == 3)
        {
            plateau.murs = {{3, 2}, {3, 3}, {3, 4}, 
            {5, 6}, {6, 6}, {7, 6}, {8, 6}, {9, 6}, {8, 5}, {8, 4},
            {14, 3}, {14, 4}, {14, 5}, {14, 6}, {14, 7},
            {3, 9}, {4, 9}, {5, 9}, {6, 9}, {9, 9}, {10, 9}, {11, 9}, {12, 9}, {13, 9}, {14, 9}, {15, 9}, {16, 9},
            {5, 13}, {6, 13}, {7, 13}, {8, 13}, {9, 13},  {10, 13}, {10, 12}, {13, 13}, {14, 13}, {15, 13}, {16, 13}, {17, 13}, {17, 12},
            {3, 16}, {4, 16}, {5, 16}, {6, 16}, {7, 16}, {8, 16}, {11, 16}, {12, 16}, {13, 16}, {14, 16}, {15, 16}, {16, 16},
            };
        }
    }



    //Grand plateau 
    else if (plateau.width == 20 && plateau.height == 30)
    {
        //Niveau facile (1)
        if (niveau == 1)
        {
            plateau.murs = {{12, 5}, {13, 5}, {14, 5}, {15, 5}, {16, 5}, {17, 5}, 
            {2, 14}, {3, 14}, {4, 14}, {5, 14}, {6, 14}, {7, 14}, {8, 14},
            {12, 21}, {13, 21}, {14, 21}, {15, 21}, {16, 21}, {17, 21},
            {4, 23}, {4, 24}, {4, 25}, {4, 26}, {4, 27}, {4, 28}
            };
        }

        //Niveau moyen (2)
        else if (niveau == 2)
        {
            plateau.murs = {{5, 3}, {5, 4}, {5, 5}, {5, 6}, {5, 7}, {5, 8}, {5, 9}, {5, 10}, {5, 11}, {5, 12}, {6, 3}, {7, 3}, {8, 3}, {9, 3}, {10, 13}, {11, 3}, {12, 3}, {13, 3}, {14, 3}, {15, 3}, {15, 4}, {15, 5}, {15, 6},
            {3, 16}, {3, 17}, {3, 18}, {3, 19}, {3, 20}, {3, 21}, {3, 22}, {3, 23}, {3, 24}, {3, 25}, {4, 25}, {5, 25}, {6, 25}, {7, 25}, {8, 25},
            {12, 11}, {12, 12}, {12, 13}, {12, 14}, {12, 15}, {12, 16}, {12, 17}, {12, 18}, {12, 19}, {12, 20}, {12, 21}, {12, 22}, {12, 23}, {12, 24}, {12, 25}, {12, 26}, {13, 26}, {14, 26}, {15, 26}, {16, 26}, {17, 26}, {13, 15}, {14, 15}, {15, 15}
            };
        }

        //Niveau difficile (3)
        else if (niveau == 3)
        {
            plateau.murs = {{5, 2}, {5, 3}, {5, 4}, {5, 5}, 
            {8, 3}, {9, 3}, {10, 3},
            {17, 2}, {17, 3}, {17, 4},
            {9, 8}, {10, 8}, {11, 8}, {12, 8}, {13, 8}, {14, 8}, {15, 8}, {13, 7}, {13, 6}, {13, 5},
            {4, 8}, {4, 9}, {4, 10}, {4, 11}, {4, 12}, {4, 13}, {4, 14}, {4, 15}, {5, 15}, {6, 15}, {7, 15},
            {10, 15}, {11, 15}, {12, 15}, {13, 15}, {14, 15}, {15, 15}, {16, 15}, {17, 15}, {14, 14}, {14, 13}, {14, 12},
            {2, 18}, {3, 18}, {4, 18},
            {5, 21}, {6, 21}, {7, 21}, {8, 21}, {9, 21},  {10, 21}, {10, 20}, {10, 19}, {13, 21}, {14, 21}, {15, 21}, {16, 21}, {17, 21},
            {3, 25}, {4, 25}, {5, 25}, {6, 25}, {7, 25}, {8, 25}, {11, 25}, {12, 25}, {13, 25}, {14, 25}, {15, 25}, {16, 25},
            };
        }
    }
}




//Murs intérieurs aléatoires :
void mur_interieurs_aleatoires(Plateau& plateau, int niveau)
{
    //Le pourcentage de mur selon la difficukté
    int pourcentage;

    if (niveau == 1)
    {
        pourcentage = 8;
    }

    else if (niveau == 2)
    {
        pourcentage = 12;
    }

    else
    {
        pourcentage = 18;
    }

    int nombre_cases = (plateau.width - 2) * (plateau.height - 2);
    int nombre_murs = nombre_cases * pourcentage / 100;

    std::vector<Position> cases_possibles;

    //On récupère toutes les cases à l'interieur du plateau
    for (int y = 1; y < plateau.height - 1; y++)
    {
        for (int x = 1; x < plateau.width - 1; x++)
        {
            Position pos{x, y};

            //Pour le bon départ du serpent (on lui laisse toujours une case pour avancer)
            if (pos != Position{plateau.width / 2, plateau.height - 2} &&
                pos != Position{plateau.width / 2, plateau.height - 3} &&
                pos != Position{plateau.width / 2, plateau.height - 4})
            {
                cases_possibles.push_back(pos);
            }
        }
    }

    //On choisit aleatoirement les cases qui deviendront des murs
    for (int i = 0; i < nombre_murs && cases_possibles.size() > 0; i++)
    {
        int indice = std::rand() % cases_possibles.size();

        plateau.murs.push_back(cases_possibles[indice]);

        cases_possibles[indice] = cases_possibles.back();
        cases_possibles.pop_back();
    }
}