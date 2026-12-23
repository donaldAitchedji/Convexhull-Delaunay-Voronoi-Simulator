#ifndef BUTTONNOTICEPOINT_H
#define BUTTONNOTICEPOINT_H

#include <stdbool.h>
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

#define NUMBER_BUTTONS 9
#define NUMBER_NOTICES 5
#define BUTTON_COLOR_PRESSED (SDL_Color){50, 50, 50, 255}
#define NOTICE_BORDER_COLOR (SDL_Color){0, 0, 0, 255}
#define ButtonNotice_COLOR (SDL_Color){128, 128, 128, 255}
#define NOTICE_TIME 100

typedef struct ButtonNoticePoint ButtonNoticePoint;
typedef struct Menu Menu;
/*
0: button
1: notice
2: point
*/
typedef struct {
    char nom[20];
    bool had_menu;
    char * menu_noms[10];
    int number_buttons_menu;
}Infos_button;


struct Menu{
    ButtonNoticePoint* buttons;
    int number_buttons;
    bool is_called;
};


typedef struct {
     TTF_Text* text;
    SDL_Color color_text;
    SDL_Color color_rect_pressed;
    Menu * menu;
    bool is_pressed;
}Button;
   

typedef struct {
    SDL_Color color_rect_pressed;
    float angle_horizontal;
    bool is_pressed;
}Point;

typedef struct{
    TTF_Text* text;
    SDL_Color color_text;
    int timer;
    bool is_called;
}Notice;


struct ButtonNoticePoint{
    SDL_FRect rect;
    SDL_Color color_rect;
    Notice notice;
    Point point;
    Button button;
    int type ; 
};


int is_element_in_tab(ButtonNoticePoint* elements, int number, float x, float y);
void draw_buttons_notices(SDL_Renderer *renderer, ButtonNoticePoint *element);
bool is_mouse_inside(SDL_FRect rect, float x, float y);

#endif
