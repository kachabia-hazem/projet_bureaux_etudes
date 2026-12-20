#ifndef COMPTE_H
#define COMPTE_H

#define MAX_COMPTES 100
#define TAILLE_PSEUDO 32
#define TAILLE_LOGO 128

#define MODE_CLASSIQUE 1
#define MODE_CHRONO    2
#define MODE_NORMAL    3
#define MODE_DUEL      4
#define MODE_PERSO     5

typedef struct {
    char pseudo[TAILLE_PSEUDO];
    char chemin_logo[TAILLE_LOGO];
    int meilleur_score;
    int audio_active;
    int langue;
    int chrono_reference;
    int difficulte; /* 1=Facile, 2=Normal, 3=Difficile */
} Compte;

#endif
