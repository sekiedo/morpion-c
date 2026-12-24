#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    char nom[100];
    char symbole;
} Joueur;

/* Lit une ligne au clavier et enleve le retour a la ligne */
void lire_ligne(char texte[100])
{
    int n;

    if (fgets(texte, 100, stdin) == NULL) {
        exit(0);    /* plus rien a lire : on quitte */
    }
    n = strlen(texte);
    if (n > 0 && texte[n - 1] == '\n') {
        texte[n - 1] = '\0';
    }
}

/* Renvoie 1, 2 ou 3, ou 0 si la saisie est invalide */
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

/* Renvoie 1 si le symbole s est aligne 3 fois, 0 sinon */
int a_gagne(char grille[3][3], char s)
{
    int i;

    for (i = 0; i < 3; i++) {
        if (grille[i][0] == s && grille[i][1] == s && grille[i][2] == s) {
            return 1;    /* ligne */
        }
        if (grille[0][i] == s && grille[1][i] == s && grille[2][i] == s) {
            return 1;    /* colonne */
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

/* Demande X et Y jusqu'a obtenir une case libre */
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

/* V1 : une case libre au hasard */
void coup_hasard(char grille[3][3], int *ligne, int *colonne)
{
    do {
        *ligne = rand() % 3;
        *colonne = rand() % 3;
    } while (grille[*ligne][*colonne] != ' ');
}

/* Cherche une case qui fait gagner s. Renvoie 1 si elle existe, 0 sinon */
int chercher_coup(char grille[3][3], char s, int *ligne, int *colonne)
{
    int i, j, gagne;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (grille[i][j] == ' ') {
                grille[i][j] = s;       /* on essaie le coup */
                gagne = a_gagne(grille, s);
                grille[i][j] = ' ';     /* puis on l'annule */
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

/* V2 : gagner, sinon bloquer, sinon le centre, sinon au hasard */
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

/* solo vaut 1 contre l'ordinateur, 0 a deux joueurs */
void jouer_partie(int solo)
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
    tour = rand() % 2;    /* tirage au sort du premier joueur */

    while (fini == 0) {
        printf("Tour de %s (%c)\n", joueurs[tour].nom, joueurs[tour].symbole);

        if (solo == 1 && tour == 1) {
            coup_ordinateur(grille, &ligne, &colonne);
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

    srand(time(NULL));

    while (choix != 3) {
        printf("===== MORPION =====\n");
        printf("1. Joueur contre joueur\n");
        printf("2. Joueur contre ordinateur\n");
        printf("3. Quitter\n");
        printf("Votre choix : ");
        choix = lire_chiffre();

        if (choix == 1) {
            jouer_partie(0);
        } else if (choix == 2) {
            jouer_partie(1);
        } else if (choix == 0) {
            printf("Choix invalide.\n\n");
        }
    }
    printf("Au revoir !\n");
    return 0;
}
