#include "ButtonNoticePoint.h"


void draw_buttons_notices(SDL_Renderer *renderer, ButtonNoticePoint *element)
{
    SDL_Color color;

    if (element->type == 0 ) // it's button
    {
        if (element->button.is_pressed)
            color = element->button.color_rect_pressed;
        else
            color = element->color_rect;
        
        // Couleur du rectangle

        SDL_SetRenderDrawColor(
            renderer,
            color.r,
            color.g,
            color.b,
            color.a
        );


        SDL_RenderFillRect(renderer, &element->rect);

        // Couleur du texte
        TTF_SetTextColor(
            element->button.text,
            element->button.color_text.r,
            element->button.color_text.g,
            element->button.color_text.b,
            element->button.color_text.a
        );

        TTF_DrawRendererText(
            element->button.text,
            element->rect.x + 15,
            element->rect.y + 15
        );
    }
    else if (element->type == 1)
    {
        if (element->notice.is_called)
        {
            color = element->color_rect;   
            // Couleur du rectangle

            SDL_SetRenderDrawColor(
            renderer,
            color.r,
            color.g,
            color.b,
            color.a
            );


            SDL_RenderFillRect(renderer, &element->rect);

            
            color = NOTICE_BORDER_COLOR;
            // les bordures de la notice
            SDL_SetRenderDrawColor(
            renderer,
            color.r,
            color.g,
            color.b,
            color.a
            );

            SDL_RenderRect(renderer, &element->rect);
            

            // Couleur du texte
            TTF_SetTextColor(
            element->notice.text,
            element->notice.color_text.r,
            element->notice.color_text.g,
            element->notice.color_text.b,
            element->notice.color_text.a
            );

            TTF_DrawRendererText(
            element->notice.text,
            element->rect.x + 15,
            element->rect.y + 15
            ); 
            element->notice.timer -= 1;
            if (element->notice.timer == 0)
                element->notice.is_called = 0;
        }
    }
}

int is_element_in_tab(ButtonNoticePoint* elements, int number, float x, float y)
{
    int i;
    for (i = 0; i < number; i++)
    {
        if( is_mouse_inside(elements[i].rect, x, y))    
            return i; // l'indice où se trouve l'élément
    }
    return -1;
}


bool is_mouse_inside(SDL_FRect rect, float x, float y)
{
    return (
        x >= rect.x &&
        x <= rect.x + rect.w &&
        y >= rect.y &&
        y <= rect.y + rect.h
    );
}

