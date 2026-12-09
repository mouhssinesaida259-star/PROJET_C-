#include "Jeu.h"
#include "Console.h"
#include "Joueur.h"
#include "Challenge.h"
#include "Niveau.h"

#include <iostream>
#include <string>
#include <cstdlib>

using namespace std;

// Pour "Voir mon score"
static string dernierJoueur = "";
static int dernierScore = -1;
static int meilleurScore = 0;

// =====================================================
// COMMENCER LE JEU
// =====================================================

void commencerJeu()
{
    string nom;

    couleur(7);
    system("cls");

    couleur(11);
    cout << "\n";
    cout << "========================================\n";
    cout << "           C Y B E R   E S C A P E\n";
    cout << "========================================\n";

    couleur(14);
    cout << "\nEntrez votre nom : ";

    couleur(7);
    cin >> nom;

    Joueur joueur(nom);

    // Dans les questions :
    //   '#' au debut d'une ligne = ligne affichee en grand (cyan)
    //   {e} = e accent aigu, {g} = e accent grave, {E} = E accent aigu

    // ---------------- NIVEAU 1 : MESSAGES SECRETS ----------------

    QuestionTexte q1("D{e}chiffrez le message suivant :\n#KHOOR", "HELLO", 10,
        "Chaque lettre est d{e}cal{e}e de 3 : d{e}calez de -3.");
    QuestionTexte q2("D{e}chiffrez le message suivant :\n#FBEHU", "CYBER", 10,
        "Chaque lettre est d{e}cal{e}e de 3 : d{e}calez de -3.");
    QuestionTexte q3("D{e}chiffrez le message suivant :\n#JDPH", "GAME", 10,
        "Chaque lettre est d{e}cal{e}e de 3 : d{e}calez de -3.");

    Niveau niveau1(1, "Message Secret", &q1, &q2, &q3);

    // ---------------- NIVEAU 2 : PASSWORD CRACKER ----------------

    QuestionNombre q4("Je suis entre 20 et 30.\nJe suis divisible par 5.\nJe suis impair.\n"
        "#Quel est le mot de passe ?", 25, 10);
    QuestionNombre q5("Je suis entre 40 et 50.\nJe suis divisible par 7.\nJe suis impair.\n"
        "#Quel est le nombre ?", 49, 10);
    QuestionNombre q6("Je suis entre 10 et 20.\nJe suis divisible par 3.\nJe suis pair.\n"
        "#Quel est le nombre ?", 18, 10);

    Niveau niveau2(2, "Password Cracker", &q4, &q5, &q6);

    // ---------------- NIVEAU 3 : PUZZLES LOGIQUES ----------------

    QuestionNombre q7("Compl{e}tez la suite :\n#2 - 4 - 8 - 16 - ?", 32, 10);
    QuestionNombre q8("Compl{e}tez la suite :\n#5 - 10 - 15 - 20 - ?", 25, 10);
    QuestionNombre q9("Compl{e}tez la suite :\n#1 - 4 - 9 - 16 - ?", 25, 10);

    Niveau niveau3(3, "Puzzles Logiques", &q7, &q8, &q9);

    // ---------------- NIVEAU 4 : INFORMATIQUE ----------------

    QuestionTexte q10("Quel langage utilisons-nous\ndans ce projet ?", "C++", 10);
    QuestionTexte q11("Quel composant est consid{e}r{e} comme\nle cerveau de l'ordinateur ?", "CPU", 10,
        "Sigle de 3 lettres.");
    QuestionTexte q12("Quel mot signifie 'mot de passe'\nen anglais ?", "PASSWORD", 10);

    Niveau niveau4(4, "Informatique", &q10, &q11, &q12);

    // ---------------- NIVEAU 5 : BINAIRE ----------------

    QuestionNombre q13("Convertissez du binaire vers le d{e}cimal :\n#101", 5, 10);
    QuestionNombre q14("Convertissez du binaire vers le d{e}cimal :\n#10", 2, 10);
    QuestionNombre q15("Convertissez du binaire vers le d{e}cimal :\n#1111", 15, 10);

    Niveau niveau5(5, "Mission Binaire", &q13, &q14, &q15);

    // ---------------- NIVEAU 6 : CALCUL RAPIDE ----------------

    QuestionNombre q16("Calculez :\n#7 * 8", 56, 10);
    QuestionNombre q17("Calculez :\n#(10 + 5) * 2", 30, 10);
    QuestionNombre q18("Calculez :\n#100 / 4", 25, 10);

    Niveau niveau6(6, "Calcul Rapide", &q16, &q17, &q18);

    // ---------------- NIVEAU 7 : CYBER PASSWORD ----------------

    QuestionTexte q19("Compl{e}tez le mot :\n#C _ B E R", "Y", 10, "Une seule lettre.");
    QuestionTexte q20("Compl{e}tez le mot :\n#P A S S _ O R D", "W", 10, "Une seule lettre.");
    QuestionTexte q21("Compl{e}tez le mot :\n#H _ C K E R", "A", 10, "Une seule lettre.");

    Niveau niveau7(7, "Cyber Password", &q19, &q20, &q21);

    // ---------------- NIVEAU 8 : LOGIQUE EXPERT ----------------

    QuestionNombre q22("Compl{e}tez la suite :\n#3 - 6 - 12 - 24 - ?", 48, 10);
    QuestionNombre q23("Compl{e}tez la suite :\n#100 - 90 - 80 - 70 - ?", 60, 10);
    QuestionNombre q24("Compl{e}tez la suite :\n#1 - 1 - 2 - 3 - 5 - ?", 8, 10);

    Niveau niveau8(8, "Logique Expert", &q22, &q23, &q24);

    // ---------------- NIVEAU 9 : CYBER SECURITY ----------------

    QuestionTexte q25("Quel symbole s{e}pare le nom d'utilisateur\n"
        "et le domaine dans une adresse email ?", "@", 10);
    QuestionTexte q26("Comment appelle-t-on\nun programme malveillant ?", "MALWARE", 10);
    QuestionTexte q27("Quel mot signifie 'r{e}seau'\nen anglais ?", "NETWORK", 10);

    Niveau niveau9(9, "Cyber Security", &q25, &q26, &q27);

    // ---------------- NIVEAU 10 : FINAL CHALLENGE ----------------

    QuestionNombre q28("FINAL 1 :\nCompl{e}tez la suite :\n#2 - 6 - 18 - 54 - ?", 162, 20);
    QuestionTexte q29("FINAL 2 :\nD{e}chiffrez le message :\n#VDIH", "SAFE", 20,
        "D{e}calez chaque lettre de -3.");
    QuestionTexte q30("FINAL 3 :\nJe suis le contraire de LOCK.\n#Quel est le mot ?", "UNLOCK", 30);

    Niveau niveau10(10, "Final Challenge", &q28, &q29, &q30);

    // ---------------- JOUER LES 10 NIVEAUX ----------------

    Niveau* niveaux[10] = { &niveau1, &niveau2, &niveau3, &niveau4, &niveau5,
                            &niveau6, &niveau7, &niveau8, &niveau9, &niveau10 };

    for (int i = 0; i < 10; i++)
    {
        niveaux[i]->jouerNiveau(joueur);
    }

    // ---------------- RESULTAT FINAL ----------------

    dernierJoueur = joueur.getNom();
    dernierScore = joueur.getScore();
    if (dernierScore > meilleurScore) meilleurScore = dernierScore;

    couleur(7);
    system("cls");

    couleur(13);

    cout << "\n";
    cout << "========================================\n";
    cout << "              FIN DU JEU\n";
    cout << "========================================\n";

    joueur.afficherScore();

    cout << endl;

    if (joueur.getScore() >= 250)
    {
        couleur(10);
        cout << "***************************************\n";
        cout << "           CYBER EXPERT !\n";
        cout << "***************************************\n";
        cout << "Bravo ! Vous avez echappe au systeme !\n";
    }
    else if (joueur.getScore() >= 150)
    {
        couleur(11);
        cout << "***************************************\n";
        cout << "            BON HACKER !\n";
        cout << "***************************************\n";
        cout << "Tres bon resultat !\n";
    }
    else
    {
        couleur(14);
        cout << "Continuez a vous entrainer !\n";
        cout << "Vous deviendrez un Cyber Expert !\n";
    }

    couleur(7);
    cout << "\nMerci d'avoir joue a CYBER ESCAPE !\n";

    attendre();
}

// =====================================================
// VOIR MON SCORE
// =====================================================

void voirScore()
{
    couleur(7);
    system("cls");

    couleur(11);
    cout << "\n";
    cout << "========================================\n";
    cout << "              MON SCORE\n";
    cout << "========================================\n";

    if (dernierScore < 0)
    {
        couleur(12);
        cout << "\nAucune partie jouee pour le moment.\n";
    }
    else
    {
        couleur(14);
        cout << "\nDernier joueur  : " << dernierJoueur << endl;
        cout << "Dernier score   : " << dernierScore << " / 300" << endl;

        couleur(10);
        cout << "Meilleur score  : " << meilleurScore << " / 300" << endl;
    }

    attendre();
}

// =====================================================
// AFFICHER LES REGLES
// =====================================================

void afficherRegles()
{
    couleur(7);
    system("cls");

    couleur(11);

    cout << "\n";
    cout << "========================================\n";
    cout << "                REGLES\n";
    cout << "========================================\n";

    couleur(14);

    cout << "\n1. Le jeu contient 10 niveaux.\n";
    cout << "2. Chaque niveau contient 3 questions.\n";
    cout << "3. Une bonne reponse donne des points.\n";
    cout << "4. Essayez d'obtenir le meilleur score.\n";
    cout << "5. Dans les messages secrets, dechiffrez avec -3.\n";
    cout << "6. Bonne chance !\n";

    couleur(7);

    attendre();
}
