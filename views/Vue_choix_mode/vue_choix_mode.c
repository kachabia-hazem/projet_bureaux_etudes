#include <stdio.h>
#include "vue_choix_mode.h"
#include "../../services/moteur_motus/moteur_motus.h"

#define CYAN   "\033[1;36m"
#define JAUNE  "\033[1;33m"
#define ROUGE  "\033[1;31m"
#define RESET  "\033[0m"

int vue_choix_mode_afficher(void) {
    int choix = 0;
    for (int i = 0; i < 20; i++) printf("\n");

    printf(CYAN "=========================================\n" RESET);
    printf(CYAN "               CHOIX DU MODE             \n" RESET);
    printf(CYAN "=========================================\n\n" RESET);
    printf(JAUNE "   1." RESET " Classique (6 essais, 6 lettres)\n");
    printf(JAUNE "   2." RESET " Chronometre (temps limite)\n");
    printf(JAUNE "   3." RESET " Normal (7 essais, longueur auto)\n");
    printf(JAUNE "   4." RESET " Duel (2 joueurs, mot saisi)\n");
    printf(JAUNE "   5." RESET " Configuration Perso (longueur & essais)\n");
    printf(ROUGE "   0." RESET " Retour\n\n");
    printf("Votre choix : ");

    if (scanf("%d", &choix) != 1) {
        nettoyer_buffer_stdin();
        return -1;
    }
    nettoyer_buffer_stdin();
    if (choix < 0 || choix > 5) return -1;
    return choix;
}
