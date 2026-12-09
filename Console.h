#pragma once

#include <string>

// =====================================================
// OUTILS CONSOLE (couleur, position, cadres, attente)
// =====================================================

// Caracteres UTF-8 en hexadecimal (marche avec tous les compilateurs)
const std::string BLOC = "\xE2\x96\x88";   // bloc plein
const std::string C_HG = "\xE2\x95\x94";   // coin haut gauche
const std::string C_HD = "\xE2\x95\x97";   // coin haut droit
const std::string C_BG = "\xE2\x95\x9A";   // coin bas gauche
const std::string C_BD = "\xE2\x95\x9D";   // coin bas droit
const std::string C_H = "\xE2\x95\x90";   // trait horizontal
const std::string C_V = "\xE2\x95\x91";   // trait vertical
const std::string PUCE = "\xE2\x80\xA2";   // puce
const std::string eA = "\xC3\xA9";       // e accent aigu
const std::string eG = "\xC3\xA8";       // e accent grave
const std::string EA = "\xC3\x89";       // E accent aigu

void couleur(int c);
void gotoxy(int x, int y);

// Remplace {e} {E} {g} {a} {c} par les lettres accentuees
std::string fr(std::string s);

int longueurVisible(const std::string& s);
void ecrireCentre(const std::string& s, int x, int largeur, int y, int col);
void dessinerCadre(int x, int y, int w, int h, int col);
void viderInterieur(int x, int y, int w, int h);

void attendreSilencieux();
void attendre();
