#pragma once

#include <vector>

std::vector<int> lire_scores();

void sauvegarder_score(int score_now, std::vector<int>& scores);

std::vector<int> trier_scores(std::vector<int>& scores);

void afficher_scores(int score_now, std::vector<int> const& scores);