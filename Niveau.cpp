#include "Niveau.h"
#include "Ecrans.h"

using namespace std;

Niveau::Niveau(int num, string nom, Challenge* q1, Challenge* q2, Challenge* q3)
{
    numero = num;
    nomNiveau = nom;

    question1 = q1;
    question2 = q2;
    question3 = q3;
}

void Niveau::jouerNiveau(Joueur& joueur)
{
    Challenge* questions[3] = { question1, question2, question3 };

    for (int i = 0; i < 3; i++)
    {
        ctxNiveau = numero;
        ctxNomNiveau = nomNiveau;
        ctxQuestion = i + 1;
        ctxScore = joueur.getScore();

        if (questions[i]->jouer())
        {
            joueur.ajouterPoints(questions[i]->getPoints());
        }
    }

    ecranFinNiveau(numero, nomNiveau, joueur.getNom(), joueur.getScore());
}
