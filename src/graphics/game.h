#ifndef GAME_H
#define GAME_H

#include <SDL3/SDL.h> 
#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>
#include "../data_structures/list.h" 
#include "ButtonNoticePoint.h"
#include "Point.h"
#include "steps.h" 
#include "../geometry/convex_hull/convex_hull.h"
#include <stdio.h>
#include <stdbool.h> 
#include <stdlib.h> 

typedef struct {
    element* points;           // liste des points (data = ButtonNoticePoint*)
    element* selected_points;  // liste des points sélectionnés (data = ButtonNoticePoint*)
    element* pile_points; // pile de points pour convex hull, diagramme de voronoi
    int number_selected_points;
    int number_points;
}Grid;

typedef struct Game { 
    SDL_Window* window; // un pointeur sur une variable de type fenêtre 
    SDL_Renderer* renderer; // un pointeur sur une variable de type affichage
    SDL_Texture* background;
    SDL_Event event;
    TTF_Font* text_font;
    SDL_Texture* text_image;
    ButtonNoticePoint* buttons;
    ButtonNoticePoint* notices;
    TTF_TextEngine* text_engine;
    Grid grid;
    SDL_FRect * selecting_rect;
    StepPlayer player;   // lecteur d'etapes de l'enveloppe convexe (Default / Step by Step)
    bool is_running;
}Game;

#define SDL_FLAGS SDL_INIT_VIDEO
#define WINDOW_TITLE "GEOMETRY SIMULATOR"
#define WIDTH  1500
#define HEIGHT 900
#define TEXT "Simulator"
#define TEXT_SIZE 20
#define TEXT_COLOR (SDL_Color){0, 0, 0, 255}


bool game_init_sdl(Game *g);
bool game_load_media(Game *g);
bool game_add_tools(Game * g);
bool game_add_toolbar(Game * g, Infos_button str_buttons[], int number_buttons, char * str_notices[], int number_notices);
bool game_add_menus(Game * g, Infos_button str_buttons[], int number_buttons);
bool game_add_menu_to_button(Game* g, ButtonNoticePoint* button, char* name_buttons_menu[], int number_buttons);
bool game_new(Game **game);
void game_free(Game **game);
void game_events(Game *g);
void game_draw(Game *g);
void game_run(Game *g);
void create_point(Game* g, float x, float y);
element* convex_hull(Game* g, int index_algorithm, bool * default_t);
int clear_grid(Grid *grid);

#endif 
