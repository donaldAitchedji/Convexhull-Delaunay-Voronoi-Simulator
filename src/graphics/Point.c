#include "Point.h"


// ---------- Gestion des listes de points ----------



void draw_point(SDL_Renderer* renderer, ButtonNoticePoint point)
{
    SDL_Color color;
    if (point.point.is_pressed)
    {
        color = point.point.color_rect_pressed;
    }
    else
    {
        color = point.color_rect;
    }
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    SDL_RenderFillRect(renderer, &point.rect);
}



int draw_line(SDL_Renderer* renderer, element** points)
{
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    element* p1 = *points;
    float x1, y1, x2, y2;
    
    if(p1 != NULL)
    {     
    if (!p1->next)
    {
        x1 = ((ButtonNoticePoint*)p1->data)->rect.x;
        y1 = ((ButtonNoticePoint*)p1->data)->rect.y;
        SDL_RenderFillRect(renderer, &(SDL_FRect){x1, y1, DIM_POINTS, DIM_POINTS});
    } 
    while (p1->next)
        {
            x1 = ((ButtonNoticePoint*)p1->data)->rect.x;
            y1 = ((ButtonNoticePoint*)p1->data)->rect.y;
            x2 = ((ButtonNoticePoint*)p1->next->data)->rect.x;
            y2 = ((ButtonNoticePoint*)p1->next->data)->rect.y;
            SDL_RenderFillRect(renderer, &(SDL_FRect){x2, y2, DIM_POINTS, DIM_POINTS});    
            SDL_RenderFillRect(renderer, &(SDL_FRect){x1, y1, DIM_POINTS, DIM_POINTS});
            SDL_RenderLine(renderer, x1, y1, x2, y2);
            p1 = p1->next;
        }
    }
    else
        return 0;

    return 1;
   
}


// retourne le point (de la liste) situé sous la position (x, y), ou NULL
ButtonNoticePoint* find_point(element* points, float x, float y)
{
    for (element *e = points; e != NULL; e = e->next)
    {
        ButtonNoticePoint *p = (ButtonNoticePoint*)e->data;
        if (is_mouse_inside(p->rect, x, y))
            return p;
    }
    return NULL;
}

bool pointA_equals_pointB(ButtonNoticePoint pointA, ButtonNoticePoint pointB)
{
    return ((pointA.rect.x == pointB.rect.x) && (pointA.rect.y == pointB.rect.y));
}
bool isPointAlreadyCreated(element* points, float x, float y)
{
    return (find_point(points, x, y) != NULL); // le point existe déjà
}

// Libère les données et les maillons d'une liste
void free_data_list(element **head)
{
    while (*head != NULL)
    {
        free((*head)->data);
        remove_first(head, NULL); // libère le maillon et avance la tête
    }
}


// Opération pour parcours() : supprime de la liste des points celui dont la position est data
int remove_point_op(element **elem, void *data)
{
    if (*elem == NULL)
        return 1;

    ButtonNoticePoint *p = (ButtonNoticePoint*)(*elem)->data;
    ButtonNoticePoint *pos = (ButtonNoticePoint*)data;

    if (p->rect.x == pos->rect.x && p->rect.y == pos->rect.y)
    {
        element *tmp = *elem;
        *elem = tmp->next;
        free(p);
        free(tmp);
        return 1; // trouvé et supprimé : on arrête le parcours
    }
    return 0;
}


// Supprime de la liste des points tous les points sélectionnés.
// À la fin, selected_points vaut NULL. Retourne le nombre de points supprimés.
int delete(element **points, element **selected_points)
{
    int nb = 0;
    while (*selected_points != NULL)
    {
        // on cherche dans la liste des points celui dont la position est sélectionnée
        parcours(points, (*selected_points)->data, remove_point_op);
        nb++;

        // on retire ce point de la liste des sélectionnés
        remove_first(selected_points, NULL);
    }
    return nb;
}



void clear_pile_points(element **pile_points)
{
    if (pile_points)
        free_data_list(pile_points);   // libère data + maillons, laisse *pile_points à NULL
}
