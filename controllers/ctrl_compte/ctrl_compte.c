#include <stdio.h>
#include "ctrl_compte.h"
#include "../../views/Vue_selection_compte/vue_selection_compte.h"
#include "../../views/Vue_creation_compte/vue_creation_compte.h"
#include "../../services/gestion_comptes/gestion_comptes.h"

int ctrl_choix_compte(Compte comptes[], int *nb_comptes) {
    int choix = afficher_vue_selection_compte(comptes, *nb_comptes);

    if (choix == 0) {
        return -1;
    } else if (choix == *nb_comptes + 1) {
        char pseudo[TAILLE_PSEUDO];
        demande_pseudo_pour_creation_compte(pseudo, TAILLE_PSEUDO);
        int idx = creer_compte(comptes, nb_comptes, pseudo);
        if (idx >= 0) {
            printf("Compte cree avec succes !\n");
            return idx;
        }
        printf("Erreur lors de la creation du compte.\n");
        return -1;
    } else if (choix > 0 && choix <= *nb_comptes) {
        return choix - 1;
    } else if (choix == *nb_comptes + 2) {
        int idx = connexion_en_invite(comptes, nb_comptes);
        if (idx >= 0) {
            printf("Connexion invite reussie !\n");
            return idx;
        }
        printf("Erreur connexion invite.\n");
        return -1;
    }
    printf("Choix invalide.\n");
    return -1;
}
