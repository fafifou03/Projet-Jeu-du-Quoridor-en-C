#include <stdio.h>
#include "deroulementJeu.h"
#include <stdlib.h>
#include "plateau.h"
#include "joueur.h"
#include "deplacement.h"
#include "mur.h"
#include "score.h"
#include "sauvegarde.h"


void menuInGame(char plateau[TAILLE][TAILLE], Joueur joueurs[], int nombreJoueurs,
                int murVertical[N][N - 1], int murHorizontal[N - 1][N]) {
    int choix;
    int joueurActuel = rand() % nombreJoueurs; // choisir un joueur initial aléatoirement
    int partieTerminee = 0;
    Joueur *gagnant = NULL;

    // vérifier si les positions des joueurs sont valides
    for (int i = 0; i < nombreJoueurs; i++) {
        if (joueurs[i].x < 0 || joueurs[i].x >= TAILLE || joueurs[i].y < 0 || joueurs[i].y >= TAILLE) {
            printf("Erreur : Position invalide pour le joueur %s. Vérifiez la sauvegarde.\n", joueurs[i].nom);
            return;
        }
    }

    printf("Le joueur %s commence la partie !\n", joueurs[joueurActuel].nom);

    while (!partieTerminee) {
        afficherPlateauAvecMenu(plateau, joueurs, nombreJoueurs, joueurActuel);

        printf("\nTour du joueur %s\n", joueurs[joueurActuel].nom);
        printf("1 - Déplacer un pion\n");
        printf("2 - Placer un mur\n");
        printf("3 - Passer son tour\n");
        printf("4 - Quitter et sauvegarder la partie\n");

        printf("Votre choix : ");
        if (scanf("%d", &choix) != 1) { // valider l'entrée utilisateur
            printf("Entrée invalide. Réessayez.\n");
            while (getchar() != '\n'); // vider le tampon
            continue;
        }

        switch (choix) {
            case 1:
                deplacerPion(plateau, &joueurs[joueurActuel], joueurs, nombreJoueurs, murVertical, murHorizontal);
                break;
            case 2:
                placerMur(plateau, &joueurs[joueurActuel]);
                break;
            case 3:
                printf("%s passe son tour.\n", joueurs[joueurActuel].nom);
                break;
            case 4:
                printf("Sauvegarde de la partie en cours...\n");
                if (sauvegarderPartie(plateau, joueurs, nombreJoueurs, murVertical, murHorizontal)) {
                    printf("Partie sauvegardée avec succès. À bientôt !\n");
                    return; // pour quitter le jeu
                } else {
                    printf("Erreur lors de la sauvegarde. Réessayez.\n");
                }
                break;
            default:
                printf("Option invalide. Réessayez.\n");
        }

        // vérification de la victoire après l'action du joueur
        if ((joueurActuel == 0 && joueurs[joueurActuel].x == 16) || // joueur 1 atteint la ligne du bas
            (joueurActuel == 1 && joueurs[joueurActuel].x == 0) ||  // joueur 2 atteint la ligne du haut
            (joueurActuel == 2 && joueurs[joueurActuel].y == 16) || // joueur 3 atteint la colonne de droite (4 joueurs)
            (joueurActuel == 3 && joueurs[joueurActuel].y == 0)) {  // joueur 4 atteint la colonne de gauche (4 joueurs)
            gagnant = &joueurs[joueurActuel];

            // mettre à jour l'affichage du pion à la position finale
            plateau[joueurs[joueurActuel].x][joueurs[joueurActuel].y] = joueurs[joueurActuel].pion;

            afficherPlateauAvecMenu(plateau, joueurs, nombreJoueurs, joueurActuel);

            partieTerminee = 1;
            break;
        }

        // passer au joueur suivant
        joueurActuel = (joueurActuel + 1) % nombreJoueurs;
    }

    if (gagnant != NULL) {
        printf("Le gagnant est %s !\n", gagnant->nom);
        mettreAJourScores(gagnant);
        printf("Le score de %s a augmenté de 5 points et est maintenant de %d.\n", gagnant->nom, gagnant->score);
    } else {
        printf("Partie bloquée, aucun point attribué.\n");
    }
}




void lancerJeu() {
    char plateau[TAILLE][TAILLE];
    Joueur joueurs[4];
    int nombreJoueurs;

    printf("Combien de joueurs (2 ou 4) ? ");
    scanf("%d", &nombreJoueurs);

    if (nombreJoueurs != 2 && nombreJoueurs != 4) {
        printf("Nombre invalide. Une partie ne peut avoir que 2 ou 4 joueurs.\n");
        return;
    }

    initialiserJoueurs(joueurs, nombreJoueurs);
    chargerScores(joueurs, nombreJoueurs); // charger les scores existants
    initialiserPlateau(plateau, joueurs, nombreJoueurs);
    initialiserMurs(); // initialisation des matrices des murs

    menuInGame(plateau, joueurs, nombreJoueurs, murVertical, murHorizontal);

    sauvegarderScores(joueurs, nombreJoueurs); // sauvegarder les scores après la partie
}


#include "deroulementJeu.h"
#include <stdio.h>

// vérifie si un joueur a gagné
int verifierVictoire(Joueur joueurs[], int nombreJoueurs) {
    for (int i = 0; i < nombreJoueurs; i++) {
        if ((i == 0 && joueurs[i].x == 16) || // joueur 1 atteint la ligne du bas
            (i == 1 && joueurs[i].x == 0) || // joueur 2 atteint la ligne du haut
            (i == 2 && joueurs[i].y == 16) || // joueur 3 atteint la colonne de droite (pour 4 joueurs)
            (i == 3 && joueurs[i].y == 0)) { // joueur 4 atteint la colonne de gauche (pour 4 joueurs)
            printf("\n%s a gagné la partie !\n", joueurs[i].nom);
            return 1; // fin de la partie
            }
    }
    return 0; // personne n'a encore gagné
}
