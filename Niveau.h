#pragma once

#include <string>
#include "Challenge.h"
#include "Joueur.h"

// =====================================================
// CLASSE NIVEAU (3 QUESTIONS)
// =====================================================

class Niveau
{
private:
    int numero;
    std::string nomNiveau;

    Challenge* question1;
    Challenge* question2;
    Challenge* question3;

public:
    Niveau(int num, std::string nom, Challenge* q1, Challenge* q2, Challenge* q3);

    void jouerNiveau(Joueur& joueur);
};
