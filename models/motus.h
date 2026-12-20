#ifndef MOTUS_H
#define MOTUS_H

#define MOTUS_MAX_LONGUEUR 16
#define MOTUS_MAX_TENTATIVES 10
#define MOTUS_MAX_MOTS_DICO 512

typedef enum {
    ETAT_VIDE = 0,
    ETAT_ABSENT,
    ETAT_MAL_PLACE,
    ETAT_BIEN_PLACE
} EtatLettre;

typedef struct {
    char mot_cible[MOTUS_MAX_LONGUEUR];
    int longueur;
    int max_tentatives;
    int tentative_courante;
    int duree_chrono_sec;
    int mode;
    int langue; /* 1=FR, 2=EN */
    char grille[MOTUS_MAX_TENTATIVES][MOTUS_MAX_LONGUEUR];
    EtatLettre etats[MOTUS_MAX_TENTATIVES][MOTUS_MAX_LONGUEUR];
    int lettres_debloquees[MOTUS_MAX_LONGUEUR];
} PartieMotus;

typedef struct {
    char mots[MOTUS_MAX_MOTS_DICO][MOTUS_MAX_LONGUEUR];
    int nb_mots;
} Dictionnaire;

#endif
