#include <iostream>
#include <vector>

#include "Plateau.hpp"
#include "Snake.hpp"


//Affichage du plateau de jeu + Déplacement en temps réel

// _ et | représentent les murs
// O représente la tête du serpent
// o représente le corps du serpent
// * représente la nourriture

void draw (Plateau const& plateau, Snake const& snake, Position const& food)
{
    //Plateau vide
    std::vector<std::vector<char>> grille( plateau.height, std::vector<char>(plateau.width, ' ') );

    //Murs verticaux
    for (int j{0}; j < plateau.height; j++)
    {
        grille[j][0] = '|';
        grille[j][plateau.width - 1] = '|';
    }

    //Murs horizontaux 
    for (int i{0}; i < plateau.width; i++)
    {
        grille[0][i] = '_';
        grille[plateau.height - 1][i] = '_';
    }


    //Serpent : 
    //La tête
    grille [snake.body[0].y][snake.body[0].x] = 'O' ;
   
    //Le corps
    for (int k{1}; k < snake.body.size(); k++)
    {
        grille [snake.body[k].y][snake.body[k].x] = 'o' ;
    }


    //Nourriture :
    grille [food.y][food.x] = '*' ;


    // Affichage de la grille
    for (int j{0}; j < plateau.height; j++)
    {
        for (int i{0}; i < plateau.width; i++)
        {
            std::cout << grille[j][i];
        }

        std::cout << '\n';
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
    int largeur;
    std::cin >> largeur;

    while (std::cin.fail() || largeur < 10)
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "Entrez une largeur valide (minimum 10) : ";
        std::cin >> largeur;
    }
    
    int hauteur;
    std::cin >> hauteur;

    while (std::cin.fail() || hauteur < 10)
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "Entrez une hauteur valide (minimum 10) : ";
        std::cin >> hauteur;
    }

    return {largeur, hauteur};
}