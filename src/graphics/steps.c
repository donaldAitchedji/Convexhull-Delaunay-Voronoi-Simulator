// steps.c
#include "steps.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>   // <<< MODIF >>> memset
#include "Point.h"   // <<< MODIF >>> DIM_POINTS, HEIGHT (n'est plus inclus par steps.h)

void steps_record(StepPlayer *sp, element *pile,
                  const ButtonNoticePoint *from, const ButtonNoticePoint *to,
                  const ButtonNoticePoint *best, const char *fmt, ...)
{
    if (!sp) return;                       // enregistrement désactivable (sp == NULL)

    if (sp->count == sp->cap) {
        sp->cap = sp->cap ? sp->cap * 2 : 64;
        sp->items = realloc(sp->items, sp->cap * sizeof(Step));
    }
    Step *s = &sp->items[sp->count++];
    memset(s, 0, sizeof *s);

    // instantané de la pile
    int n = 0;
    for (element *e = pile; e; e = e->next) n++;
    s->hull = n ? malloc(n * sizeof(SDL_FPoint)) : NULL;
    s->hull_n = n;
    int i = 0;
    for (element *e = pile; e; e = e->next, i++) {
        ButtonNoticePoint *p = (ButtonNoticePoint*)e->data;
        s->hull[i] = (SDL_FPoint){p->rect.x, p->rect.y};
    }

    // >>>>>>>>>> MODIF : en mode Default on ignore les etapes qui ne changent pas la pile
    // (tests de virage, candidats de Jarvis...) : seule la construction de l'enveloppe est montree >>>>>>>>>>
    if (!sp->controlled && sp->count > 1) {
        Step *prev = &sp->items[sp->count - 2];
        bool same = (prev->hull_n == n);
        for (int k = 0; same && k < n; k++)
            same = (prev->hull[k].x == s->hull[k].x && prev->hull[k].y == s->hull[k].y);
        if (same) { free(s->hull); sp->count--; return; }
    }
    // <<<<<<<<<< FIN MODIF <<<<<<<<<<

    if (from && to) {
        s->from = (SDL_FPoint){from->rect.x, from->rect.y};
        s->to   = (SDL_FPoint){to->rect.x,   to->rect.y};
        s->has_test = true;
    }
    if (best) {
        s->best = (SDL_FPoint){best->rect.x, best->rect.y};
        s->has_best = true;
    }

    va_list ap; va_start(ap, fmt);
    vsnprintf(s->msg, sizeof s->msg, fmt, ap);
    va_end(ap);
}

void steps_clear(StepPlayer *sp)
{
    for (int i = 0; i < sp->count; i++) free(sp->items[i].hull);
    free(sp->items);
    *sp = (StepPlayer){0};
}

void steps_start(StepPlayer *sp, Uint64 delay_ms)
{
    sp->current = 0;
    sp->active = sp->count > 0;
    sp->playing = true;
    sp->delay_ms = delay_ms;
    sp->last_tick = SDL_GetTicks();
}

void steps_next(StepPlayer *sp) { if (sp->current < sp->count - 1) sp->current++; }
void steps_prev(StepPlayer *sp) { if (sp->current > 0) sp->current--; }

void steps_update(StepPlayer *sp)
{
    if (!sp->active || !sp->playing) return;
    Uint64 now = SDL_GetTicks();
    if (now - sp->last_tick >= sp->delay_ms) {
        if (sp->current < sp->count - 1) steps_next(sp);
        // else sp->playing = false;          // fin : on reste sur l'enveloppe finale   (ancienne ligne)
        else if (sp->controlled) sp->playing = false;   // <<< MODIF >>> Step by Step : on reste sur la derniere etape
        else sp->active = false;                        // <<< MODIF >>> Default : fin -> affichage normal de l'enveloppe
        sp->last_tick = now;
    }
}

void steps_draw(SDL_Renderer *r, const StepPlayer *sp)
{
    if (!sp->active || sp->count == 0) return;
    const Step *s = &sp->items[sp->current];

    // pile courante (rouge)
    SDL_SetRenderDrawColor(r, 255, 0, 0, 255);
    for (int i = 0; i < s->hull_n; i++) {
        SDL_RenderFillRect(r, &(SDL_FRect){s->hull[i].x, s->hull[i].y, DIM_POINTS, DIM_POINTS});
        if (i + 1 < s->hull_n)
            SDL_RenderLine(r, s->hull[i].x, s->hull[i].y, s->hull[i+1].x, s->hull[i+1].y);
    }
    // segment testé (orange)
    if (sp->controlled && s->has_test) {   // <<< MODIF >>> (mode Default : pas de surbrillance)
        SDL_SetRenderDrawColor(r, 255, 165, 0, 255);
        SDL_RenderLine(r, s->from.x, s->from.y, s->to.x, s->to.y);
        SDL_RenderFillRect(r, &(SDL_FRect){s->to.x, s->to.y, DIM_POINTS, DIM_POINTS});
    }
    // meilleur candidat (vert)
    if (sp->controlled && s->has_best) {   // <<< MODIF >>> (mode Default : pas de surbrillance)
        SDL_SetRenderDrawColor(r, 0, 200, 0, 255);
        SDL_RenderFillRect(r, &(SDL_FRect){s->best.x, s->best.y, DIM_POINTS, DIM_POINTS});
    }
    // >>>>>>>>>> MODIF : texte uniquement en mode Step by Step, sur un fond clair (lisible quel que soit le background) >>>>>>>>>>
    if (!sp->controlled) return;
    SDL_SetRenderDrawColor(r, 235, 235, 235, 255);
    SDL_RenderFillRect(r, &(SDL_FRect){0, HEIGHT - 70, 800, 70});
    SDL_SetRenderDrawColor(r, 0, 0, 0, 255);   // texte noir (la ligne blanche d'origine est conservee ci-dessous)
    // <<<<<<<<<< FIN MODIF <<<<<<<<<<
    // texte (police 8x8 intégrée à SDL3, sans SDL_ttf)
    // SDL_SetRenderDrawColor(r, 255, 255, 255, 255);   // ancienne couleur (blanc)
    char head[64];
    snprintf(head, sizeof head, "Step %d/%d  %s  (%d ms)", sp->current + 1, sp->count,   // <<< MODIF >>> + vitesse
             sp->playing ? "[playing]" : "[pause]", (int)sp->delay_ms);
    SDL_RenderDebugText(r, 10, HEIGHT - 60, head);   // <<< MODIF >>> positions decalees
    SDL_RenderDebugText(r, 10, HEIGHT - 45, s->msg);
    SDL_RenderDebugText(r, 10, HEIGHT - 25, "Space: pause | Left/Right: step | Up/Down: speed | Escape: quit");   // <<< MODIF >>>
}

// >>>>>>>>>> MODIF : nouvelle fonction, touches du mode Step by Step (rien ne se passe en mode Default) >>>>>>>>>>
void steps_handle_key(StepPlayer *sp, SDL_Scancode key)
{
    if (!sp->active || !sp->controlled) return;
    switch (key) {
        case SDL_SCANCODE_SPACE:  sp->playing = !sp->playing; sp->last_tick = SDL_GetTicks(); break;
        case SDL_SCANCODE_RIGHT:  sp->playing = false; steps_next(sp); break;
        case SDL_SCANCODE_LEFT:   sp->playing = false; steps_prev(sp); break;
        case SDL_SCANCODE_UP:     if (sp->delay_ms > 100) sp->delay_ms -= 100; break;   // plus rapide
        case SDL_SCANCODE_DOWN:   sp->delay_ms += 100; break;                           // plus lent
        case SDL_SCANCODE_ESCAPE: sp->active = false; break;   // retour a l'affichage normal
        default: break;
    }
}
// <<<<<<<<<< FIN MODIF <<<<<<<<<<
