#ifndef JOUEUR_H
#define JOUEUR_H

typedef struct {
    char nom[20];         // nom du joueur
    char pion;            // symbole du pion ('A', 'Q', 'B', 'W')
    int score;            // score du joueur
    int mursRestants;     // nombre de murs restants
    int x;                // position X actuelle sur le plateau
    int y;                // position Y actuelle sur le plateau
    const char *couleur; // couleur du jeton en ANSI
} Joueur;

// prototypes
void initialiserJoueurs(Joueur joueurs[], int nombreJoueurs);

#endif
