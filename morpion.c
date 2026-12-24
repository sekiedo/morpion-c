#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    char nom[100];
    char symbole;
} Joueur;

void lire_ligne(char texte[100])
{
    int n;

    if (fgets(texte, 100, stdin) == NULL) {
        exit(0);
    }
    n = strlen(texte);
    if (n > 0 && texte[n - 1] == '\n') {
        texte[n - 1] = '\0'; // sinon ca garde l'entree
    }
}

int lire_chiffre(void)
{
    char texte[100];

    lire_ligne(texte);
    if (strlen(texte) == 1 && texte[0] >= '1' && texte[0] <= '3') {
        return texte[0] - '0';
    }
    return 0;
}

void lire_nom(char nom[100])
{
    lire_ligne(nom);
    while (strlen(nom) == 0) {
        printf("Le nom est vide, recommencez : ");
        lire_ligne(nom);
    }
}

void vider_grille(char grille[3][3])
{
    int i, j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            grille[i][j] = ' ';
        }
    }
}

void afficher_grille(char grille[3][3])
{
    int i;

    printf("\n    1   2   3   (X)\n");
    for (i = 0; i < 3; i++) {
        printf("%d   %c | %c | %c\n", i + 1, grille[i][0], grille[i][1], grille[i][2]);
        if (i < 2) {
            printf("   ---+---+---\n");
        }
    }
    printf("(Y)\n\n");
}

int a_gagne(char grille[3][3], char s)
{
    int i;

    for (i = 0; i < 3; i++) {
        if (grille[i][0] == s && grille[i][1] == s && grille[i][2] == s) {
            return 1;
        }
        if (grille[0][i] == s && grille[1][i] == s && grille[2][i] == s) {
            return 1;
        }
    }
    if (grille[0][0] == s && grille[1][1] == s && grille[2][2] == s) {
        return 1;
    }
    if (grille[0][2] == s && grille[1][1] == s && grille[2][0] == s) {
        return 1;
    }
    return 0;
}

void coup_humain(char grille[3][3], int *ligne, int *colonne)
{
    int x, y;
    int valide = 0;

    while (valide == 0) {
        printf("X (colonne, 1 a 3) : ");
        x = lire_chiffre();
        printf("Y (ligne, 1 a 3) : ");
        y = lire_chiffre();

        if (x == 0 || y == 0) {
            printf("Saisie invalide, il faut 1, 2 ou 3.\n");
        } else if (grille[y - 1][x - 1] != ' ') {
            printf("Cette case est deja occupee.\n");
        } else {
            *ligne = y - 1;
            *colonne = x - 1;
            valide = 1;
        }
    }
}

void coup_hasard(char grille[3][3], int *ligne, int *colonne)
{
    do {
        *ligne = rand() % 3;
        *colonne = rand() % 3;
    } while (grille[*ligne][*colonne] != ' '); // pas ouf mais ca marche
}

int chercher_coup(char grille[3][3], char s, int *ligne, int *colonne)
{
    int i, j, gagne;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (grille[i][j] == ' ') {
                grille[i][j] = s;
                gagne = a_gagne(grille, s);
                grille[i][j] = ' ';
                if (gagne == 1) {
                    *ligne = i;
                    *colonne = j;
                    return 1;
                }
            }
        }
    }
    return 0;
}

void coup_ordinateur(char grille[3][3], int *ligne, int *colonne)
{
    if (chercher_coup(grille, 'O', ligne, colonne) == 1) {
        return;
    }
    if (chercher_coup(grille, 'X', ligne, colonne) == 1) {
        return;
    }
    if (grille[1][1] == ' ') {
        *ligne = 1;
        *colonne = 1;
        return;
    }
    coup_hasard(grille, ligne, colonne);
}

void jouer_partie(int solo, int niveau)
{
    char grille[3][3];
    Joueur joueurs[2];
    int tour, ligne, colonne;
    int nb_coups = 0;
    int fini = 0;

    joueurs[0].symbole = 'X';
    joueurs[1].symbole = 'O';

    printf("Nom du joueur 1 : ");
    lire_nom(joueurs[0].nom);
    if (solo == 1) {
        strcpy(joueurs[1].nom, "Ordinateur");
    } else {
        printf("Nom du joueur 2 : ");
        lire_nom(joueurs[1].nom);
    }

    vider_grille(grille);
    afficher_grille(grille);
    tour = rand() % 2;

    while (fini == 0) {
        printf("Tour de %s (%c)\n", joueurs[tour].nom, joueurs[tour].symbole);

        if (solo == 1 && tour == 1) {
            if (niveau == 1) {
                coup_hasard(grille, &ligne, &colonne);
            } else {
                coup_ordinateur(grille, &ligne, &colonne);
            }
        } else {
            coup_humain(grille, &ligne, &colonne);
        }

        grille[ligne][colonne] = joueurs[tour].symbole;
        nb_coups++;
        afficher_grille(grille);

        if (a_gagne(grille, joueurs[tour].symbole) == 1) {
            printf("%s a gagne !\n\n", joueurs[tour].nom);
            fini = 1;
        } else if (nb_coups == 9) {
            printf("Match nul !\n\n");
            fini = 1;
        } else {
            tour = 1 - tour;
        }
    }
}

int main(void)
{
    int choix = 0;
    int niveau;

    srand(time(NULL)); // sinon toujours pareil

    while (choix != 3) {
        printf("===== MORPION =====\n");
        printf("1. Joueur contre joueur\n");
        printf("2. Joueur contre ordinateur\n");
        printf("3. Quitter\n");
        printf("Votre choix : ");
        choix = lire_chiffre();

        if (choix == 1) {
            jouer_partie(0, 0);
        } else if (choix == 2) {
            printf("\n1. Ordinateur facile (V1, au hasard)\n");
            printf("2. Ordinateur fort (V2, strategique)\n");
            printf("Votre choix : ");
            niveau = lire_chiffre();
            while (niveau != 1 && niveau != 2) {
                printf("Choix invalide, tapez 1 ou 2 : ");
                niveau = lire_chiffre();
            }
            jouer_partie(1, niveau);
        } else if (choix == 0) {
            printf("Choix invalide.\n\n");
        }
    }
    printf("Au revoir !\n");
    return 0;
}
