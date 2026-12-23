// steps.h
#pragma once
#include <SDL3/SDL.h>
#include <stdbool.h>
// #include "Point.h"   // ButtonNoticePoint, element   (ancienne ligne)
// >>>>>>>>>> MODIF : on n'inclut plus Point.h ici (inclusion circulaire avec game.h) >>>>>>>>>>
#include "../data_structures/list.h"   // element
#include "ButtonNoticePoint.h"         // ButtonNoticePoint
// vitesses (ms entre deux etapes)
#define DEFAULT_DELAY_MS 600   // mode Default : rapide, non controlable
#define STEP_DELAY_MS    600   // mode Step by Step : plus lent, modifiable avec haut/bas
// <<<<<<<<<< FIN MODIF <<<<<<<<<<

typedef struct {
    SDL_FPoint *hull;  int hull_n;            // copie de la pile à cet instant
    SDL_FPoint from, to;   bool has_test;     // segment testé (orange)
    SDL_FPoint best;       bool has_best;     // meilleur candidat (vert, Jarvis)
    char msg[96];
} Step;

typedef struct {
    Step *items; int count, cap;
    int current;
    bool active, playing;
    bool controlled;   // <<< MODIF >>> true = Step by Step (touches + texte), false = Default (rien)
    Uint64 last_tick, delay_ms;
} StepPlayer;

void steps_record(StepPlayer *sp, element *pile,
                  const ButtonNoticePoint *from, const ButtonNoticePoint *to,
                  const ButtonNoticePoint *best, const char *fmt, ...);
void steps_clear(StepPlayer *sp);
void steps_start(StepPlayer *sp, Uint64 delay_ms);
void steps_update(StepPlayer *sp);
void steps_next(StepPlayer *sp);
void steps_prev(StepPlayer *sp);
void steps_draw(SDL_Renderer *r, const StepPlayer *sp);
void steps_handle_key(StepPlayer *sp, SDL_Scancode key);   // <<< MODIF >>> touches du mode Step by Step
