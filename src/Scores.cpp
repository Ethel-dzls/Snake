#include <fstream> //Pour lire et modifier le fichier
#include <iostream>
#include <vector>
#include <algorithm> //Pour std::sort


#include "Scores.hpp"


//Lire les scores enregistrés
std::vector<int> lire_scores()	
{
    std::ifstream fichier_scores ("./src/Scores.txt");
    std::vector<int> scores;

    //S'il ne peut pas ouvrir le fichier, il renverra un vecteur vide
    if (fichier_scores.is_open() == false)
    {
        std::cerr << "Erreur : impossible d'ouvrir le fichier" << "\n";
    }

    else {
        int ligne;
        while (fichier_scores >> ligne)
        {
            scores.push_back(ligne);
        }
    }

    return scores;
}

//Ajouter le score de la partie 
void sauvegarder_score(int score_now, std::vector<int>& scores)
{
    //On ouvre le fichier pour rajouter une ligne
    std::ofstream fichier_scores("./src/Scores.txt", std::ios::app);

    //S'il ne peut pas ouvrir le fichier, il se passe rien
    if (fichier_scores.is_open() == false)
    {
        std::cerr << "Erreur : impossible d'ouvrir le fichier" << "\n";
    }

    //S'il peut ouvrir le fichier, on ajoute le nouveau score
    else 
    {
        scores.push_back(score_now);
        fichier_scores << "\n";
        fichier_scores << score_now;
    } 
}

//Trier les scores (les meilleurs en haut)
std::vector<int> trier_scores(std::vector<int>& scores)
{
    //On trie par ordre croissant
    std::sort(scores.begin(), scores.end());

    //On inverse l'ordre
    std::reverse(scores.begin(), scores.end());

    return scores;
}

//Afficher le meilleur score et le score actuel
//La liste score est déjà triée
void afficher_scores(int score_now, std::vector<int> const& scores)
{
    //Calcul rang du score actuel
    int rang = 1;

    for (int i{0}; i < scores.size(); i++)
    {
        if (scores[i] > score_now)
        {
            rang ++;
        }
    }

    //On affiche le score actuel et son rang
    std::cout << "Votre score est de : " << score_now <<"." << "\n"
    << "Vous etes " << rang <<"e." << "\n";
    
    //On affiche le meilleur score
    std::cout << "Le meilleur score est de : " << scores[0] <<"." << "\n";
}