// =====================================================
// CYBER ESCAPE - programme principal
// =====================================================

#include <iostream>
#include <cstdlib>
#include <windows.h>

#include "Console.h"
#include "Ecrans.h"
#include "Jeu.h"

using namespace std;

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleTitleA("Cyber Escape");
    system("mode con cols=120 lines=36");

    int choix;

    do
    {
        choix = menuPrincipal();

        switch (choix)
        {
        case 1:
            commencerJeu();
            break;

        case 2:
            voirScore();
            break;

        case 3:
            afficherRegles();
            break;

        case 4:
            couleur(7);
            system("cls");
            couleur(10);
            cout << "\nMerci d'avoir joue a Cyber Escape !\n";
            couleur(7);
            break;
        }

    } while (choix != 4);

    return 0;
}
