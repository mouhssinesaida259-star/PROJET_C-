#include "Console.h"

#include <iostream>
#include <windows.h>
#include <conio.h>

using namespace std;

void couleur(int c)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

void gotoxy(int x, int y)
{
    COORD pos;
    pos.X = (SHORT)x;
    pos.Y = (SHORT)y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

string fr(string s)
{
    const char* cles[5] = { "{e}", "{E}", "{g}", "{a}", "{c}" };
    const char* valeurs[5] = { "\xC3\xA9", "\xC3\x89", "\xC3\xA8", "\xC3\xA0", "\xC3\xA7" };

    for (int i = 0; i < 5; i++)
    {
        size_t p;
        while ((p = s.find(cles[i])) != string::npos)
        {
            s.replace(p, 3, valeurs[i]);
        }
    }
    return s;
}

int longueurVisible(const string& s)
{
    int n = 0;
    for (size_t i = 0; i < s.size(); i++)
    {
        if ((s[i] & 0xC0) != 0x80) n++;
    }
    return n;
}

void ecrireCentre(const string& s, int x, int largeur, int y, int col)
{
    couleur(col);
    gotoxy(x + (largeur - longueurVisible(s)) / 2, y);
    cout << s;
}

void dessinerCadre(int x, int y, int w, int h, int col)
{
    couleur(col);

    gotoxy(x, y);
    cout << C_HG;
    for (int i = 0; i < w - 2; i++) cout << C_H;
    cout << C_HD;

    for (int j = 1; j < h - 1; j++)
    {
        gotoxy(x, y + j);
        cout << C_V;
        gotoxy(x + w - 1, y + j);
        cout << C_V;
    }

    gotoxy(x, y + h - 1);
    cout << C_BG;
    for (int i = 0; i < w - 2; i++) cout << C_H;
    cout << C_BD;
}

void viderInterieur(int x, int y, int w, int h)
{
    couleur(7);
    for (int j = 1; j < h - 1; j++)
    {
        gotoxy(x + 1, y + j);
        cout << string(w - 2, ' ');
    }
}

void attendreSilencieux()
{
    FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));

    int k;
    do
    {
        k = _getch();
    } while (k != 13);
}

void attendre()
{
    couleur(7);
    cout << "\nAppuyez sur Entree pour continuer...";
    attendreSilencieux();
}
