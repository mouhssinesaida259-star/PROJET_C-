#pragma once

#include <string>

// =====================================================
// ECRANS : menu principal, ecran de question, fin de niveau
// =====================================================

// Contexte de l'ecran courant (utilise pour dessiner les questions)
extern int ctxNiveau;
extern std::string ctxNomNiveau;
extern int ctxQuestion;
extern int ctxScore;

// Menu principal : retourne le choix (1 a 4)
int menuPrincipal();

// Pied de page : score / niveau / question + message
void dessinerPied(int score, int niveau, int question, const std::string& msg);

// Ecran d'une question
void dessinerEcranQuestion(const std::string& question, const std::string& indice);

// Ecran de fin de niveau
void ecranFinNiveau(int num, const std::string& nomNiveau, const std::string& nomJoueur, int score);
