#ifndef POINT_H
#define POINT_H

#include <SDL3/SDL.h>
#include "../data_structures/list.h"
#include "ButtonNoticePoint.h"
#include "game.h"

#define POINTS_COLOR (SDL_Color){0, 0, 130, 255}
#define POINTS_COLOR_PRESSED (SDL_Color){0, 255, 0, 255}
#define DIM_POINTS 10.0f // hauteur comme largeur

void draw_point(SDL_Renderer* renderer, ButtonNoticePoint point);
ButtonNoticePoint* find_point(element* points, float x, float y);
bool isPointAlreadyCreated(element* points, float x, float y);
void free_data_list(element **head);
int remove_point_op(element **elem, void *data);
int delete(element **points, element **selected_points);
int draw_line(SDL_Renderer* renderer, element** points);
void clear_pile_points(element** pile_points);
bool pointA_equals_pointB(ButtonNoticePoint pointA, ButtonNoticePoint pointB);


#endif