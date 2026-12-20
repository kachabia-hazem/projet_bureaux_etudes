#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "moteur_motus.h"

static const char *MOTS_FR[] = {
    "ARBRE", "AVION", "BALLON", "BATEAU", "CAHIER", "CHEMIN", "CLAVIER",
    "ECRAN", "ETOILE", "FLEUVE", "FORET", "GARAGE", "HORLOGE", "JARDIN",
    "LUMIERE", "MAISON", "MONTAGNE", "MUSIQUE", "NUAGE", "OCEAN", "ORAGE",
    "PAPIER", "PLANETE", "RIVIERE", "SOLEIL", "TRAIN", "VOITURE", "TABLEAU"
};

static const char *MOTS_EN[] = {
    "APPLE", "BRIDGE", "CASTLE", "DRAGON", "ENGINE", "FOREST", "GARDEN",
    "HARBOR", "ISLAND", "JUNGLE", "KERNEL", "LANTERN", "MARKET", "NETWORK",
    "ORANGE", "PLANET", "QUANTUM", "ROCKET", "SILVER", "TEMPLE", "VECTOR",
    "WINDOW", "WINTER", "ZEPPELIN"
};

static void mettre_en_majuscules(char *s) {
    for (int i = 0; s[i] != '\0'; i++) {
        s[i] = (char)toupper((unsigned char)s[i]);
    }
}

int charger_dictionnaire(Dictionnaire *dico, int langue) {
    if (!dico) return 0;
    memset(dico, 0, sizeof(Dictionnaire));

    const char *chemin = (langue == 2) ? "data/mots_en.txt" : "data/mots_fr.txt";
    FILE *f = fopen(chemin, "r");
    if (f) {
        char ligne[64];
        while (fgets(ligne, sizeof(ligne), f) && dico->nb_mots < MOTUS_MAX_MOTS_DICO) {
            ligne[strcspn(ligne, "\r\n")] = '\0';
            mettre_en_majuscules(ligne);
            size_t len = strlen(ligne);
            if (len >= 4 && len < MOTUS_MAX_LONGUEUR) {
                int valide = 1;
                for (size_t i = 0; i < len; i++) {
                    if (!isalpha((unsigned char)ligne[i])) {
                        valide = 0;
                        break;
                    }
                }
                if (valide) {
                    strcpy(dico->mots[dico->nb_mots], ligne);
                    dico->nb_mots++;
                }
            }
        }
        fclose(f);
    }

    if (dico->nb_mots == 0) {
        const char **source = (langue == 2) ? MOTS_EN : MOTS_FR;
        int total = (langue == 2) ? (int)(sizeof(MOTS_EN) / sizeof(MOTS_EN[0]))
                                  : (int)(sizeof(MOTS_FR) / sizeof(MOTS_FR[0]));
        for (int i = 0; i < total && dico->nb_mots < MOTUS_MAX_MOTS_DICO; i++) {
            size_t len = strlen(source[i]);
            if (len < MOTUS_MAX_LONGUEUR) {
                strcpy(dico->mots[dico->nb_mots], source[i]);
                dico->nb_mots++;
            }
        }
    }
    return dico->nb_mots;
}

const char *piocher_mot(const Dictionnaire *dico, int longueur_souhaitee) {
    if (!dico || dico->nb_mots == 0) return "MOTUS";

    int indices[MOTUS_MAX_MOTS_DICO];
    int nb_filtres = 0;

    if (longueur_souhaitee > 0) {
        for (int i = 0; i < dico->nb_mots; i++) {
            if ((int)strlen(dico->mots[i]) == longueur_souhaitee) {
                indices[nb_filtres++] = i;
            }
        }
    }

    if (nb_filtres > 0) {
        return dico->mots[indices[rand() % nb_filtres]];
    }
    return dico->mots[rand() % dico->nb_mots];
}

void initialiser_partie(PartieMotus *partie, const char *mot_cible, int max_tentatives, int mode, int langue, int duree_chrono) {
    memset(partie, 0, sizeof(PartieMotus));
    strncpy(partie->mot_cible, mot_cible, MOTUS_MAX_LONGUEUR - 1);
    partie->mot_cible[MOTUS_MAX_LONGUEUR - 1] = '\0';
    mettre_en_majuscules(partie->mot_cible);

    partie->longueur = (int)strlen(partie->mot_cible);
    partie->max_tentatives = (max_tentatives > MOTUS_MAX_TENTATIVES) ? MOTUS_MAX_TENTATIVES : max_tentatives;
    partie->tentative_courante = 0;
    partie->duree_chrono_sec = duree_chrono;
    partie->mode = mode;
    partie->langue = langue;

    partie->lettres_debloquees[0] = 1;
    for (int i = 0; i < partie->longueur; i++) {
        partie->grille[0][i] = (i == 0) ? partie->mot_cible[0] : '.';
        partie->etats[0][i] = (i == 0) ? ETAT_BIEN_PLACE : ETAT_VIDE;
    }
}

int est_mot_valide_format(const char *proposition, int longueur) {
    if (!proposition) return 0;
    if ((int)strlen(proposition) != longueur) return 0;
    for (int i = 0; i < longueur; i++) {
        if (!isalpha((unsigned char)proposition[i])) return 0;
    }
    return 1;
}

void evaluer_proposition(PartieMotus *partie, int ligne, const char *proposition) {
    if (!partie || ligne < 0 || ligne >= partie->max_tentatives) return;

    char prop_maj[MOTUS_MAX_LONGUEUR];
    strncpy(prop_maj, proposition, MOTUS_MAX_LONGUEUR - 1);
    prop_maj[MOTUS_MAX_LONGUEUR - 1] = '\0';
    mettre_en_majuscules(prop_maj);

    int freq_restante[26] = {0};
    int len = partie->longueur;

    /* 1. Lettres bien placees */
    for (int i = 0; i < len; i++) {
        partie->grille[ligne][i] = prop_maj[i];
        if (prop_maj[i] == partie->mot_cible[i]) {
            partie->etats[ligne][i] = ETAT_BIEN_PLACE;
            partie->lettres_debloquees[i] = 1;
        } else {
            partie->etats[ligne][i] = ETAT_ABSENT;
            unsigned char c = (unsigned char)partie->mot_cible[i];
            if (c >= 'A' && c <= 'Z') {
                freq_restante[c - 'A']++;
            }
        }
    }

    /* 2. Lettres mal placees (respect des doublons) */
    for (int i = 0; i < len; i++) {
        if (partie->etats[ligne][i] == ETAT_BIEN_PLACE) continue;
        unsigned char c = (unsigned char)prop_maj[i];
        if (c >= 'A' && c <= 'Z' && freq_restante[c - 'A'] > 0) {
            partie->etats[ligne][i] = ETAT_MAL_PLACE;
            freq_restante[c - 'A']--;
        }
    }

    /* Preparer la ligne suivante avec les lettres debloquees */
    if (ligne + 1 < partie->max_tentatives) {
        for (int i = 0; i < len; i++) {
            if (partie->lettres_debloquees[i]) {
                partie->grille[ligne + 1][i] = partie->mot_cible[i];
                partie->etats[ligne + 1][i] = ETAT_BIEN_PLACE;
            } else {
                partie->grille[ligne + 1][i] = '.';
                partie->etats[ligne + 1][i] = ETAT_VIDE;
            }
        }
    }
}

int est_partie_gagnee(const PartieMotus *partie) {
    if (!partie || partie->tentative_courante <= 0) return 0;
    int derniere = partie->tentative_courante - 1;
    for (int i = 0; i < partie->longueur; i++) {
        if (partie->etats[derniere][i] != ETAT_BIEN_PLACE) {
            return 0;
        }
    }
    return 1;
}

int calculer_score_partie(const PartieMotus *partie, int temps_restant_sec) {
    if (!partie || !est_partie_gagnee(partie)) return 0;
    int essais_utilises = partie->tentative_courante;
    int bonus_essais = (partie->max_tentatives - essais_utilises + 1) * 100;
    int bonus_longueur = partie->longueur * 25;
    int bonus_chrono = (temps_restant_sec > 0) ? temps_restant_sec * 2 : 0;
    return bonus_essais + bonus_longueur + bonus_chrono;
}

void nettoyer_buffer_stdin(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}
