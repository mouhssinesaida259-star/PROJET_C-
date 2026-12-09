#include "Ecrans.h"
#include "Console.h"
#include "Decor.h"

#include <iostream>
#include <vector>
#include <sstream>
#include <cstdlib>
#include <conio.h>

using namespace std;

int ctxNiveau = 1;
string ctxNomNiveau = "";
int ctxQuestion = 1;
int ctxScore = 0;

// =====================================================
// MENU PRINCIPAL
// =====================================================

static void dessinerEcran()
{
    couleur(7);
    system("cls");
    srand(7);

    dessinerCircuits();
    dessinerCircuitsBas();
    dessinerBouclier(14, 1);
    dessinerBouclier(95, 1);

    dessinerTitre(11, 13);   // cyan + violet

    string sous = "Hackez " + PUCE + " R" + eA + "solvez " + PUCE + " " + EA + "chappez-vous !";
    ecrireCentre(sous, 0, 120, 7, 11);

    dessinerBinaire(4, 9, 6);
    dessinerHacker(3, 13);

    couleur(13);
    gotoxy(94, 14); cout << "ARE YOU";
    gotoxy(94, 15); cout << "READY ?";

    dessinerCadre(38, 9, 44, 11, 11);
    dessinerCadre(12, 23, 96, 5, 11);

    ecrireCentre("Bienvenue dans  Cyber Escape !", 12, 96, 24, 14);

    string l2 = string("Votre mission : r") + eA + "soudre les " + eA + "nigmes et d" + eA
        + "couvrir le mot de passe";
    string l3 = string("pour sortir de ce syst") + eG + "me s" + eA + "curis" + eA + ".";

    ecrireCentre(l2, 12, 96, 25, 15);
    ecrireCentre(l3, 12, 96, 26, 15);
}

static void dessinerMenu(int sel)
{
    string labels[4] = {
        "Commencer le jeu",
        "Voir mon score",
        string("R") + eG + "gles du jeu",
        "Quitter"
    };
    string icones[4] = { ">>", "*", "?", "X" };
    int couleursIcones[4] = { 15, 14, 11, 12 };

    for (int i = 0; i < 4; i++)
    {
        int y = 11 + i * 2;
        bool actif = (i == sel);
        int fond = (5 << 4) | 15;   // blanc sur violet

        gotoxy(40, y);
        couleur(actif ? fond : 7);
        cout << string(40, ' ');

        gotoxy(43, y);
        couleur(actif ? fond : couleursIcones[i]);
        cout << icones[i];

        gotoxy(48, y);
        couleur(actif ? fond : 15);
        cout << (i + 1) << ". " << labels[i];
    }

    gotoxy(2, 30);
    couleur(15);
    cout << "Votre choix : ";
    couleur(14);
    cout << (sel + 1) << "  ";
    couleur(7);
}

int menuPrincipal()
{
    int sel = 0;

    dessinerEcran();
    dessinerMenu(sel);

    while (true)
    {
        int k = _getch();

        if (k == 0 || k == 224)
        {
            k = _getch();

            if (k == 72) sel = (sel + 3) % 4;      // fleche haut
            else if (k == 80) sel = (sel + 1) % 4; // fleche bas

            dessinerMenu(sel);
        }
        else if (k == 13)
        {
            couleur(7);
            gotoxy(0, 32);
            return sel + 1;
        }
        else if (k >= '1' && k <= '4')
        {
            sel = k - '1';
            dessinerMenu(sel);
            couleur(7);
            gotoxy(0, 32);
            return sel + 1;
        }
    }
}

// =====================================================
// ECRANS DES NIVEAUX
// =====================================================

static vector<string> decouper(const string& texte)
{
    vector<string> lignes;
    stringstream ss(texte);
    string l;

    while (getline(ss, l, '\n'))
    {
        lignes.push_back(l);
    }
    return lignes;
}

// En-tete commun : titre, boucliers, bandeau "Niveau X : Nom", decor
static void dessinerEntete(int num, const string& nom)
{
    couleur(7);
    system("cls");
    srand(7);

    dessinerCircuits();
    dessinerBouclier(14, 1);
    dessinerBouclier(95, 1);
    dessinerTitre(11, 11);   // tout en cyan

    dessinerBinaire(2, 9, 3);
    dessinerBinaire(112, 9, 3);
    dessinerHacker(100, 21);

    string t = "Niveau " + to_string(num) + " : " + nom;
    dessinerCadre(32, 6, 56, 3, 13);
    ecrireCentre(t, 32, 56, 7, 15);
}

void dessinerPied(int score, int niveau, int question, const string& msg)
{
    dessinerCadre(3, 30, 52, 3, 11);
    viderInterieur(3, 30, 52, 3);

    gotoxy(6, 31);
    couleur(14);
    cout << "(*) Score : " << score;

    gotoxy(24, 31);
    couleur(11);
    cout << "Niveau : " << niveau;

    if (question > 0)
    {
        gotoxy(38, 31);
        cout << "Question : " << question << "/3";
    }

    dessinerCadre(66, 30, 50, 3, 13);
    viderInterieur(66, 30, 50, 3);
    ecrireCentre(fr(msg), 66, 50, 31, 15);
}

void dessinerEcranQuestion(const string& question, const string& indice)
{
    dessinerEntete(ctxNiveau, ctxNomNiveau);

    dessinerCadre(10, 10, 100, 11, 11);
    dessinerEnveloppe(15, 12);

    // Texte de la question
    // Une ligne qui commence par '#' est affichee en grand (cyan)
    vector<string> lignes = decouper(question);

    int y = (lignes.size() <= 2) ? 13 : 12;
    int pas = (lignes.size() <= 3) ? 2 : 1;

    for (size_t i = 0; i < lignes.size(); i++)
    {
        string l = lignes[i];
        bool grand = false;

        if (!l.empty() && l[0] == '#')
        {
            grand = true;
            l = l.substr(1);
        }

        l = fr(l);

        if (grand)
        {
            // un mot seul : "K H O O R"
            if (l.find(' ') == string::npos)
            {
                string espace = "";
                for (size_t k = 0; k < l.size(); k++)
                {
                    espace += l[k];
                    if (k + 1 < l.size()) espace += " ";
                }
                l = "\" " + espace + " \"";
            }
            ecrireCentre(l, 34, 72, y + (int)i * pas, 11);
        }
        else
        {
            ecrireCentre(l, 34, 72, y + (int)i * pas, 15);
        }
    }

    // Indice
    if (indice != "")
    {
        dessinerCadre(36, 17, 70, 3, 13);

        gotoxy(38, 18);
        couleur(14);
        cout << "(!)";

        couleur(15);
        cout << " Indice : " << fr(indice);
    }

    // Zone de reponse
    couleur(15);
    gotoxy(26, 23);
    cout << fr("Votre r{e}ponse :");
    dessinerCadre(44, 22, 40, 3, 13);

    dessinerPied(ctxScore, ctxNiveau, ctxQuestion, "Appuyez sur Entr{e}e pour valider...");
}

void ecranFinNiveau(int num, const string& nomNiveau, const string& nomJoueur, int score)
{
    dessinerEntete(num, nomNiveau);

    dessinerCadre(10, 10, 100, 11, 11);

    ecrireCentre("NIVEAU " + to_string(num) + fr(" TERMIN{E} !"), 10, 100, 13, 10);
    ecrireCentre("Joueur : " + nomJoueur, 10, 100, 15, 11);
    ecrireCentre("Score : " + to_string(score), 10, 100, 17, 14);

    dessinerPied(score, num, 0, "Appuyez sur Entr{e}e pour continuer...");
    attendreSilencieux();
}
