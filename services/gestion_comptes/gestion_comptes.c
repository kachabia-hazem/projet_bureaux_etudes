#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "gestion_comptes.h"

#define FICHIER_COMPTES "data/comptes.dat"

static void initialiser_compte_defaut(Compte *c, const char *pseudo) {
    memset(c, 0, sizeof(Compte));
    strncpy(c->pseudo, pseudo, TAILLE_PSEUDO - 1);
    c->pseudo[TAILLE_PSEUDO - 1] = '\0';
    strncpy(c->chemin_logo, "default.png", TAILLE_LOGO - 1);
    c->chemin_logo[TAILLE_LOGO - 1] = '\0';
    c->meilleur_score = 0;
    c->audio_active = 1;
    c->langue = 1;
    c->chrono_reference = 60;
    c->difficulte = 2;
}

int charger_tous_comptes(Compte comptes[]) {
    FILE *f = fopen(FICHIER_COMPTES, "rb");
    if (!f) {
        return 0;
    }
    int nb = 0;
    if (fread(&nb, sizeof(int), 1, f) != 1 || nb < 0 || nb > MAX_COMPTES) {
        fclose(f);
        return 0;
    }
    size_t lus = fread(comptes, sizeof(Compte), (size_t)nb, f);
    fclose(f);
    return (int)lus;
}

void sauvegarder_tous_comptes(Compte comptes[], int nb) {
    if (nb < 0) nb = 0;
    if (nb > MAX_COMPTES) nb = MAX_COMPTES;
    FILE *f = fopen(FICHIER_COMPTES, "wb");
    if (!f) {
        return;
    }
    fwrite(&nb, sizeof(int), 1, f);
    if (nb > 0) {
        fwrite(comptes, sizeof(Compte), (size_t)nb, f);
    }
    fclose(f);
}

int creer_compte(Compte comptes[], int *nb, const char *pseudo) {
    if (!comptes || !nb || !pseudo || pseudo[0] == '\0') return -1;
    if (*nb >= MAX_COMPTES) return -1;

    int existant = trouver_compte(comptes, *nb, pseudo);
    if (existant != -1) {
        return existant;
    }

    initialiser_compte_defaut(&comptes[*nb], pseudo);
    (*nb)++;
    sauvegarder_tous_comptes(comptes, *nb);
    return *nb - 1;
}

int connexion_en_invite(Compte comptes[], int *nb) {
    if (!comptes || !nb || *nb >= MAX_COMPTES) return -1;
    char nom_invite[TAILLE_PSEUDO];
    snprintf(nom_invite, sizeof(nom_invite), "Invite_%d", *nb + 1);
    initialiser_compte_defaut(&comptes[*nb], nom_invite);
    (*nb)++;
    return *nb - 1;
}

int trouver_compte(Compte comptes[], int nb, const char *pseudo) {
    for (int i = 0; i < nb; i++) {
        if (strcmp(comptes[i].pseudo, pseudo) == 0) {
            return i;
        }
    }
    return -1;
}

void trier_comptes_par_score(Compte comptes[], int nb_comptes) {
    for (int i = 0; i < nb_comptes - 1; i++) {
        for (int j = 0; j < nb_comptes - 1 - i; j++) {
            if (comptes[j].meilleur_score < comptes[j + 1].meilleur_score) {
                Compte tmp = comptes[j];
                comptes[j] = comptes[j + 1];
                comptes[j + 1] = tmp;
            }
        }
    }
}

void mettre_a_jour_meilleur_score(Compte *compte, int score) {
    if (!compte) return;
    if (score > compte->meilleur_score) {
        compte->meilleur_score = score;
    }
}
