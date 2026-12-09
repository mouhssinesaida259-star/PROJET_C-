#pragma once

#include <string>

// =====================================================
// DECORATION : titre en blocs, boucliers, hacker, etc.
// =====================================================

void ecrireMotGeant(int x, int y, const std::string& mot, int col);
void dessinerTitre(int col1, int col2);

void dessinerBouclier(int x, int y);
void dessinerHacker(int x, int y);
void dessinerBinaire(int x, int y, int nbColonnes);
void dessinerEnveloppe(int x, int y);
void dessinerCircuits();
void dessinerCircuitsBas();
