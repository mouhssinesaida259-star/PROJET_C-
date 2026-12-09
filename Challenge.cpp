#include "Challenge.h"
#include "Console.h"
#include "Ecrans.h"

#include <iostream>
#include <cstdlib>
#include <cctype>

using namespace std;

// Transformer une chaine en majuscules
static string majuscule(string texte)
{
    for (int i = 0; i < (int)texte.length(); i++)
    {
        texte[i] = toupper(texte[i]);
    }
    return texte;
}

// ---------------- Challenge ----------------

Challenge::Challenge(string q, int p, string ind)
{
    question = q;
    points = p;
    indice = ind;
}

string Challenge::poser()
{
    dessinerEcranQuestion(question, indice);

    couleur(15);
    gotoxy(46, 23);

    string reponse;
    cin >> reponse;

    return reponse;
}

bool Challenge::conclure(bool ok)
{
    int nouveauScore = ctxScore + (ok ? points : 0);

    if (ok)
    {
        ecrireCentre(fr("[+] BRAVO ! Bonne r{e}ponse !  +") + to_string(points) + " points",
            0, 120, 26, 10);
    }
    else
    {
        ecrireCentre(fr("[-] Mauvaise r{e}ponse !"), 0, 120, 26, 12);
    }

    dessinerPied(nouveauScore, ctxNiveau, ctxQuestion, "Appuyez sur Entr{e}e pour continuer...");
    attendreSilencieux();

    return ok;
}

int Challenge::getPoints()
{
    return points;
}

Challenge::~Challenge()
{
}

// ---------------- QuestionTexte ----------------

QuestionTexte::QuestionTexte(string q, string r, int p, string ind)
    : Challenge(q, p, ind)
{
    bonneReponse = r;
}

bool QuestionTexte::jouer()
{
    string reponse = poser();
    return conclure(majuscule(reponse) == majuscule(bonneReponse));
}

// ---------------- QuestionNombre ----------------

QuestionNombre::QuestionNombre(string q, int r, int p, string ind)
    : Challenge(q, p, ind)
{
    bonneReponse = r;
}

bool QuestionNombre::jouer()
{
    string reponse = poser();

    // Convertir en nombre (si ce sont des lettres => faux)
    char* fin;
    long valeur = strtol(reponse.c_str(), &fin, 10);

    bool ok = (*fin == '\0') && (valeur == bonneReponse);

    return conclure(ok);
}
