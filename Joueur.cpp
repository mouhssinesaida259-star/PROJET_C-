#include "Joueur.h"
#include "Console.h"

#include <iostream>

using namespace std;

Joueur::Joueur(string n)
{
    nom = n;
    score = 0;
}

void Joueur::ajouterPoints(int points)
{
    score += points;
}

int Joueur::getScore()
{
    return score;
}

string Joueur::getNom()
{
    return nom;
}

void Joueur::afficherScore()
{
    couleur(14);
    cout << "\n----------------------------------------\n";

    couleur(11);
    cout << " Joueur : " << nom << endl;

    couleur(14);
    cout << " Score  : " << score << endl;
    cout << "----------------------------------------\n";

    couleur(7);
}
