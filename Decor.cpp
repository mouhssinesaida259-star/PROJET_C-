#include "Decor.h"
#include "Console.h"

#include <iostream>
#include <cstdlib>

using namespace std;

// Police 5x5 en blocs
//                 C        Y        B        E        R        S        A        P
static const char* GL[8][5] = {
    {" ####", "#    ", "#    ", "#    ", " ####"},   // C
    {"#   #", " # # ", "  #  ", "  #  ", "  #  "},   // Y
    {"#### ", "#   #", "#### ", "#   #", "#### "},   // B
    {"#####", "#    ", "#### ", "#    ", "#####"},   // E
    {"#### ", "#   #", "#### ", "#  # ", "#   #"},   // R
    {" ####", "#    ", " ### ", "    #", "#### "},   // S
    {" ### ", "#   #", "#####", "#   #", "#   #"},   // A
    {"#### ", "#   #", "#### ", "#    ", "#    "}    // P
};

static int indexLettre(char c)
{
    switch (c)
    {
    case 'C': return 0;
    case 'Y': return 1;
    case 'B': return 2;
    case 'E': return 3;
    case 'R': return 4;
    case 'S': return 5;
    case 'A': return 6;
    case 'P': return 7;
    }
    return 0;
}

void ecrireMotGeant(int x, int y, const string& mot, int col)
{
    couleur(col);

    for (int r = 0; r < 5; r++)
    {
        gotoxy(x, y + r);
        string ligne = "";

        for (size_t k = 0; k < mot.size(); k++)
        {
            const char* g = GL[indexLettre(mot[k])][r];
            for (; *g; g++)
            {
                ligne += (*g == '#') ? BLOC : string(" ");
            }
            ligne += " ";
        }
        cout << ligne;
    }
}

void dessinerTitre(int col1, int col2)
{
    ecrireMotGeant(27, 1, "CYBER", col1);
    ecrireMotGeant(57, 1, "ESCAPE", col2);
}

void dessinerBouclier(int x, int y)
{
    couleur(11);
    gotoxy(x, y);     cout << " .-------. ";
    gotoxy(x, y + 1); cout << " |  .-.  | ";
    gotoxy(x, y + 2); cout << " |  | |  | ";
    gotoxy(x, y + 3); cout << " | [===] | ";
    gotoxy(x, y + 4); cout << " |  (o)  | ";
    gotoxy(x, y + 5); cout << "  \\  |  /  ";
    gotoxy(x, y + 6); cout << "   '-.-'   ";
}

void dessinerHacker(int x, int y)
{
    couleur(9);
    gotoxy(x, y);      cout << "     ,-\"\"\"\"-.     ";
    gotoxy(x, y + 1);  cout << "    /  _  _  \\    ";
    gotoxy(x, y + 2);  cout << "   |  (o)(o)  |   ";
    gotoxy(x, y + 3);  cout << "   |    __    |   ";
    gotoxy(x, y + 4);  cout << "  .-\\  \\__/  /-.  ";
    gotoxy(x, y + 5);  cout << " /   '------'   \\ ";
    gotoxy(x, y + 6);  cout << "|  .----------.  |";
    gotoxy(x, y + 7);  cout << "|  |   [##]   |  |";
    gotoxy(x, y + 8);  cout << "'--'----------'--'";
}

void dessinerBinaire(int x, int y, int nbColonnes)
{
    couleur(9);
    for (int col = 0; col < nbColonnes; col++)
    {
        int hauteur = 4 + (col * 3) % 5;
        for (int l = 0; l < hauteur; l++)
        {
            gotoxy(x + col * 3, y + l);
            cout << (rand() % 2);
        }
    }
}

void dessinerEnveloppe(int x, int y)
{
    couleur(9);
    gotoxy(x, y);     cout << " ____________ ";
    gotoxy(x, y + 1); cout << "|\\          /|";
    gotoxy(x, y + 2); cout << "| \\        / |";
    gotoxy(x, y + 3); cout << "|  \\  []  /  |";
    gotoxy(x, y + 4); cout << "|   \\    /   |";
    gotoxy(x, y + 5); cout << "|____\\__/____|";
}

void dessinerCircuits()
{
    couleur(11);

    // Gauche
    gotoxy(2, 1);  cout << "------.";
    gotoxy(8, 2);  cout << "'----o";
    gotoxy(2, 3);  cout << "-----.";
    gotoxy(7, 4);  cout << "'---o";
    gotoxy(2, 5);  cout << "-----o";

    // Droite
    gotoxy(109, 1); cout << ".------";
    gotoxy(108, 2); cout << "o----'";
    gotoxy(113, 3); cout << ".-----";
    gotoxy(110, 4); cout << "-----'";
    gotoxy(111, 5); cout << "o-----";
}

void dessinerCircuitsBas()
{
    couleur(13);
    gotoxy(92, 10);  cout << "o-------.";
    gotoxy(100, 11); cout << "'--------------.";
    gotoxy(114, 12); cout << "o";
    gotoxy(92, 19);  cout << "o----------.";
    gotoxy(103, 20); cout << "'-------------";
    gotoxy(92, 21);  cout << "--------o";
}
