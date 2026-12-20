#include <stdio.h>
#include "gestion_audio.h"

void activer_son(void) {
    printf("[audio ON]\n");
}

void desactiver_son(void) {
    printf("[audio OFF]\n");
}

void jouer_effet_audio(int actif, const char *evenement) {
    if (!actif) return;
    printf("\a[SFX: %s]\n", evenement);
}
