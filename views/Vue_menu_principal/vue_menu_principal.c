#include <stdio.h>
#include "vue_menu_principal.h"
#include "../../services/moteur_motus/moteur_motus.h"

#define CYAN   "\033[1;36m"
#define JAUNE  "\033[1;33m"
#define ROUGE  "\033[1;31m"
#define RESET  "\033[0m"

int afficher_vue_menu_principal(Compte *actif) {
    int choix = 0;
    for (int i = 0; i < 20; i++) printf("\n");

    printf(CYAN "=========================================\n" RESET);
    printf(CYAN "              MOTUS EN C                 \n" RESET);
    printf(CYAN "=========================================\n" RESET);
    printf("Joueur actif : " JAUNE "%s" RESET " | Record : %d\n\n", actif->pseudo, actif->meilleur_score);

    printf(JAUNE "   1. " RESET "Jouer\n");
    printf(JAUNE "   2. " RESET "Meilleurs Scores\n");
    printf(JAUNE "   3. " RESET "Parametres\n");
    printf(ROUGE "   4. " RESET "Quitter\n\n");
    printf("Votre choix : ");

    if (scanf("%d", &choix) != 1) {
        nettoyer_buffer_stdin();
        return -1;
    }
    nettoyer_buffer_stdin();
    return choix;
}
