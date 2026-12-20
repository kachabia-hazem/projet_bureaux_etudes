#include <stdio.h>
#include "Vue_parametres.h"
#include "../../services/moteur_motus/moteur_motus.h"

#define CYAN   "\033[1;36m"
#define JAUNE  "\033[1;33m"
#define ROUGE  "\033[1;31m"
#define RESET  "\033[0m"

static int lire_choix_entier(void) {
    int choix = 0;
    if (scanf("%d", &choix) != 1) {
        nettoyer_buffer_stdin();
        return -1;
    }
    nettoyer_buffer_stdin();
    return choix;
}

int vue_parametres_afficher(Compte *actif) {
    printf(CYAN "\n=========================================\n" RESET);
    printf(CYAN "               PARAMETRES                \n" RESET);
    printf(CYAN "=========================================\n" RESET);
    printf("Audio: %s | Langue: %s | Chrono: %ds\n\n",
           actif->audio_active ? "ON" : "OFF",
           actif->langue == 2 ? "EN" : "FR",
           actif->chrono_reference);
    printf(JAUNE "   1. " RESET "Son\n");
    printf(JAUNE "   2. " RESET "Langues\n");
    printf(JAUNE "   3. " RESET "Chrono de reference\n");
    printf(ROUGE "   0. " RESET "Retour\n\n");
    printf("Votre choix : ");
    return lire_choix_entier();
}

int vue_parametres_afficher_son(Compte *actif) {
    (void)actif;
    printf(CYAN "\n=========== PARAMETRES - SON ============\n" RESET);
    printf(JAUNE "   1. " RESET "Activer le son\n");
    printf(JAUNE "   2. " RESET "Desactiver le son\n");
    printf(ROUGE "   0. " RESET "Retour\n");
    printf("Votre choix : ");
    return lire_choix_entier();
}

int vue_parametres_afficher_langues(Compte *actif) {
    (void)actif;
    printf(CYAN "\n========= PARAMETRES - LANGUES ==========\n" RESET);
    printf(JAUNE "   1. " RESET "Francais\n");
    printf(JAUNE "   2. " RESET "Anglais\n");
    printf(ROUGE "   0. " RESET "Retour\n");
    printf("Votre choix : ");
    return lire_choix_entier();
}

int vue_parametres_afficher_chrono_de_reference(Compte *actif) {
    printf(CYAN "\n==== PARAMETRES - CHRONO (%ds) =========\n" RESET, actif->chrono_reference);
    printf(JAUNE "   1. " RESET "Cycle chrono (30s / 60s / 120s)\n");
    printf(ROUGE "   0. " RESET "Retour\n");
    printf("Votre choix : ");
    return lire_choix_entier();
}
