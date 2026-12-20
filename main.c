#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "models/compte.h"
#include "services/gestion_comptes/gestion_comptes.h"
#include "controllers/ctrl_compte/ctrl_compte.h"
#include "controllers/ctrl_menu/ctrl_menu.h"

int main(void) {
    srand((unsigned int)time(NULL));

    Compte comptes[MAX_COMPTES];
    int nb_comptes = charger_tous_comptes(comptes);

    int index = ctrl_choix_compte(comptes, &nb_comptes);
    if (index < 0 || index >= nb_comptes) {
        printf("Aucun compte selectionne. Fermeture du programme.\n");
        return 0;
    }

    Compte *actif = &comptes[index];
    ctrl_menu_lancer(actif, comptes, nb_comptes);

    sauvegarder_tous_comptes(comptes, nb_comptes);
    printf("\nMerci d'avoir joue, %s !\n", actif->pseudo);
    return 0;
}
