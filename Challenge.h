#pragma once

#include <string>

// =====================================================
// CLASSE MERE : CHALLENGE
// =====================================================

class Challenge
{
protected:
    std::string question;
    int points;
    std::string indice;

    // Affiche l'ecran de la question et lit la reponse
    std::string poser();

    // Affiche le resultat, met a jour le score a l'ecran
    bool conclure(bool ok);

public:
    Challenge(std::string q, int p, std::string ind = "");

    // Methode virtuelle pure
    virtual bool jouer() = 0;

    int getPoints();

    virtual ~Challenge();
};

// =====================================================
// CLASSE FILLE : QUESTION TEXTE
// =====================================================

class QuestionTexte : public Challenge
{
private:
    std::string bonneReponse;

public:
    QuestionTexte(std::string q, std::string r, int p, std::string ind = "");

    bool jouer();
};

// =====================================================
// CLASSE FILLE : QUESTION NOMBRE
// =====================================================

class QuestionNombre : public Challenge
{
private:
    int bonneReponse;

public:
    QuestionNombre(std::string q, int r, int p, std::string ind = "");

    bool jouer();
};
