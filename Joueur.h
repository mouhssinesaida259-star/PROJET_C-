#pragma once

#include <string>

// =====================================================
// CLASSE JOUEUR
// =====================================================

class Joueur
{
private:
    std::string nom;
    int score;

public:
    Joueur(std::string n);

    void ajouterPoints(int points);
    int getScore();
    std::string getNom();

    void afficherScore();
};
