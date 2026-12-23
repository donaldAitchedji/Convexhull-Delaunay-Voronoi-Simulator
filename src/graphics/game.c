#include "game.h"

static void asset_path(char *out, size_t n, const char *rel)
{
    snprintf(out, n, "%s%s", SDL_GetBasePath(), rel);   // BasePath se termine par un '/'
}


bool game_init_sdl(Game *g)
{
    // initialisation du sous système de gestion des fenêtres et affichage
    char path1[512];
    asset_path(path1, sizeof path1, "../images/dofbot.ico");
    if (!SDL_Init(SDL_FLAGS))
    {
        fprintf(stderr, "Error initializing SDL3 %s \n", SDL_GetError());
        return false;
    }
    // Initialiser SDL_TTF
    if (!TTF_Init())
    {
        fprintf(stderr, "Error initializing SDL3_TTF %s \n", SDL_GetError());
        return false;
    }
    // Creation d'une fenêtre 
    g->window = SDL_CreateWindow(WINDOW_TITLE, WIDTH, HEIGHT,0);
    if (!g->window)
    {
        fprintf(stderr, "Error creating a window ... %s \n", SDL_GetError());
        return false;
    }

    // Creation d'un afficheur pour notre fenêtre
    g->renderer = SDL_CreateRenderer(g->window,0);
    if (!g->renderer)
    {
        fprintf(stderr, "Error creating a renderer ... %s \n", SDL_GetError());
        return false;
    }
    SDL_SetRenderDrawBlendMode(g->renderer, SDL_BLENDMODE_BLEND);
    SDL_Surface * icon_surf = IMG_Load(path1);
    if (!icon_surf)
    {
        fprintf(stderr, "Error loading game icon: %s \n", SDL_GetError());
        return false;
    }
    
    if(!SDL_SetWindowIcon(g->window, icon_surf))
    {
        printf("Error setting Window Icon: %s \n ",SDL_GetError());
        SDL_DestroySurface(icon_surf);
        return false ;
    }
    SDL_DestroySurface(icon_surf);

    return true;
}


bool game_load_media(Game *g)
{
    // Background
    // exemple dans game_load_media
    char path1[512], path2[512];
    asset_path(path1, sizeof path1, "../images/background.png");
    asset_path(path2, sizeof path2, "../fonts/KarmaFuture.ttf");
    g->background = IMG_LoadTexture(g->renderer, path1);

    if (!g->background)
    {
        fprintf(stderr, "Error loading background: %s \n", SDL_GetError());
        return false;
    }

    // Texte 
    g->text_font = TTF_OpenFont(path2, TEXT_SIZE);
    if(!g->text_font)
    {
        fprintf(stderr, "Error opening font: %s \n", SDL_GetError());
        return false;
    }

     //Text engine
    g->text_engine = TTF_CreateRendererTextEngine(g->renderer);
     if(!g->text_engine)
    {
        fprintf(stderr, "Error creating text engine : %s \n", SDL_GetError());
        return false;
    }

    SDL_Surface* surf = TTF_RenderText_Blended(g->text_font, TEXT, 0, TEXT_COLOR);
    if(!surf)
    {
        fprintf(stderr, "Error rendering text to surface: %s \n", SDL_GetError());
        return false;
    }

    g->text_image = SDL_CreateTextureFromSurface(g->renderer, surf);

    SDL_DestroySurface(surf);

    if(!g->text_image)
    {
        fprintf(stderr, "Error creating text image: %s \n", SDL_GetError());
        return false;
    }

    if(!SDL_SetTextureScaleMode(g->text_image, SDL_SCALEMODE_NEAREST))
    {
        fprintf(stderr, "Error setting texture scale mode: %s \n", SDL_GetError());
        return false;
    }



    return true;
}
bool game_add_tools(Game * g)
{
    // Boutons
    Infos_button str_buttons[] = {{"ConvexHull", 1, {"Graham Scan", "Jarvis March", "Andrew's chain", "Default", "Step by Step"}, 5}, {"ClearCH", 0}, {"DelauTriang", 0}, {"VoronoiDiag", 0}, {"ClearGrid", 0}, {"Delete", 0}, {"DrawLine", 0}, {"ClearLine", 0}, {"Unselect", 0}};

    char * str_notices[] = {"\t No points selected to be deleted !!! \n You have to select some points. \n Thank you!", "The grid is empty. \n You have to add points to the grid. \n Thank you.", "You can't delete a particular group \n of points while a function is \n called on the grid. Thank you.\n","Convex Hull Default Rendering : \n \t ACTIVATED \n", "Convex Hull Step by Step Rendering : \n \t ACTIVATED \n"};

    if (!game_add_toolbar(g, str_buttons, NUMBER_BUTTONS, str_notices, NUMBER_NOTICES))
        return false;

    if (!game_add_menus(g, str_buttons, NUMBER_BUTTONS))
        return false;

    return true;

}


bool game_add_toolbar(Game * g, Infos_button str_buttons[], int number_buttons, char * str_notices[], int number_notices)
{

    int i;
    // Butons
    g->buttons = (ButtonNoticePoint*)calloc(number_buttons, sizeof(ButtonNoticePoint));
    if (!g->buttons )
    {
        fprintf(stderr, "Error creating the buttons : %s \n", SDL_GetError());
        return false;
    }

    for (i = 0; i < number_buttons; i++)
    {
        g->buttons[i].rect.x = i*(150 + 1);
        g->buttons[i].rect.y = 0;
        g->buttons[i].rect.w = 150;
        g->buttons[i].rect.h = 50;

        //setting the color when pressed and not pressed
        g->buttons[i].color_rect = ButtonNotice_COLOR;
        g->buttons[i].button.color_rect_pressed = BUTTON_COLOR_PRESSED; // pressed
 
        g->buttons[i].button.text = TTF_CreateText(g->text_engine, g->text_font, str_buttons[i].nom, 0);
        if (!g->buttons[i].button.text)
        {
            fprintf(stderr,"Error creating text: %s\n", SDL_GetError());
            return false;
        }
        
        g->buttons[i].button.color_text = TEXT_COLOR;
        g->buttons[i].button.is_pressed = false;
        g->buttons[i].type = 0; 
    }

    // Notices
    g->notices = (ButtonNoticePoint*)calloc(number_notices, sizeof(ButtonNoticePoint));
    if (!g->notices )
    {
        fprintf(stderr, "Error creating notices : %s \n", SDL_GetError());
        return false;
    }

    for (i = 0; i < number_notices; i++)
    {
        g->notices[i].rect.w = 400.0;
        g->notices[i].rect.h = 100.0;
        g->notices[i].rect.x = (float) WIDTH/2 - (float)g->notices[i].rect.w/2  ;
        g->notices[i].rect.y = (float) HEIGHT/2- (float)g->notices[i].rect.h/2;
      

        //setting the color when pressed and not pressed
        g->notices[i].color_rect = ButtonNotice_COLOR;

        g->notices[i].notice.text = TTF_CreateText(g->text_engine, g->text_font, str_notices[i], 0);
        if (!g->notices[i].notice.text)
        {
            fprintf(stderr,"Error creating text: %s\n", SDL_GetError());
            return false;
        }

        g->notices[i].notice.color_text = TEXT_COLOR;
        g->notices[i].notice.is_called = false;
        g->notices[i].type = 1; 
        g->notices[i].notice.timer = NOTICE_TIME;
    }
    return true;

}

bool game_add_menus(Game * g, Infos_button str_buttons[], int number_buttons)
{
    for (int i = 0; i < number_buttons; i++)
    {
        if (str_buttons[i].had_menu) // ce bouton a un menu
        {
            g->buttons[i].button.menu = (Menu *)calloc(1, sizeof(Menu));
            if(!g->buttons[i].button.menu)
            {
                printf("Error while creating menu\n");
                return false;
            }
            g->buttons[i].button.menu->number_buttons = str_buttons[i].number_buttons_menu;
            if(!game_add_menu_to_button(g, &g->buttons[i], str_buttons[i].menu_noms, str_buttons[i].number_buttons_menu))
            {
                printf("Error while adding menu to a button\n");
                return false;
            }
            
        }
        else
        {
            g->buttons[i].button.menu = NULL;
        }
            
    }
    return true;

}

bool game_add_menu_to_button(Game* g, ButtonNoticePoint* button, char* name_buttons_menu[], int number_buttons)
{

    int i;
    button->button.menu->buttons = (ButtonNoticePoint*)calloc(number_buttons, sizeof(ButtonNoticePoint));
    if (!button->button.menu->buttons)
    {
        fprintf(stderr, "Error creating the buttons of a menu : %s \n", SDL_GetError());
        return false;
    }

    for (i = 0; i < number_buttons; i++)
    {
        button->button.menu->buttons[i].rect.x = button->rect.x ;
        button->button.menu->buttons[i].rect.y = (i + 1)*(button->rect.h + 1);
        button->button.menu->buttons[i].rect.w = 200;
        button->button.menu->buttons[i].rect.h = 50;

        //setting the color when pressed and not pressed
        button->button.menu->buttons[i].color_rect = ButtonNotice_COLOR;
        button->button.menu->buttons[i].button.color_rect_pressed = BUTTON_COLOR_PRESSED; // pressed

        button->button.menu->buttons[i].button.text = TTF_CreateText(g->text_engine, g->text_font, name_buttons_menu[i], 0);
        if (!button->button.menu->buttons[i].button.text)
        {
            fprintf(stderr,"Error creating text: %s\n", SDL_GetError());
            return false;
        }

        button->button.menu->buttons[i].button.color_text = TEXT_COLOR;
        button->button.menu->buttons[i].button.is_pressed = false;
        button->button.menu->buttons[i].type = 0; 
    }

    return true;

}



bool game_new(Game **game)
{
    *game = calloc(1, sizeof(Game));
    if(!*game)
    {
        fprintf(stderr, "Error Calloc of New Game\n");
        return false;
    }

    if (!game_init_sdl(*game))
    {
        return false;
    }
    
    if (!game_load_media(*game))
    {
        return false;
    }

    if (!game_add_tools(*game))
    {
        return false;
    }
    // Initialisation de la grille 
    (*game)->grid.points = NULL;
    (*game)->grid.selected_points = NULL;
    (*game)->grid.pile_points = NULL;
    (*game)->selecting_rect = NULL;
    (*game)->grid.number_points = 0;
    (*game)->grid.number_selected_points = 0;
    bool default_a = true;
    convex_hull(*game, -1, &default_a);

    (*game)->is_running = true;
    
    return true;


}

int clear_grid(Grid *grid)
{
    //vider la  liste des points de l'enveloppe convexe
    clear_pile_points(&grid->pile_points);
    // vider la liste des points sélectionnés
    element * current = grid->selected_points;
    while (current)
    {   // on trouve 
        element * tmp = current;
        current =  current->next;
        parcours(&grid->selected_points, (ButtonNoticePoint*)tmp->data, remove_inside);
    }
    printf("Selected_points  : %p \n", grid->selected_points);

    // vider la liste des points 
    if (grid->points == NULL) // liste
        return -1;
    free_data_list(&grid->points);
    printf("Grid  : %p \n", grid->points);
    return 0;

}



void game_free(Game **game)
{
    // détruire la fenêtre créée
    if (*game)
    {
        Game * g = *game;
        steps_clear(&g->player);   // <<< MODIF >>>
        clear_grid(&g->grid);
         
        if(g->buttons)
        {
                // Libérer l'espace occupé par les notices et les outils de la toolbars
            for (int i = 0; i < NUMBER_BUTTONS; i++)
            {
                if(g->buttons[i].button.text)
                {
                    TTF_DestroyText(g->buttons[i].button.text);
                    g->buttons[i].button.text = NULL;
                }
                if (g->buttons[i].button.menu)
                {
                    for (int j = 0; j < g->buttons[i].button.menu->number_buttons; j++)
                    {
                        if(g->buttons[i].button.menu->buttons[j].button.text)
                        {
                        TTF_DestroyText(g->buttons[i].button.menu->buttons[j].button.text);
                        g->buttons[i].button.menu->buttons[j].button.text = NULL;
                        }
                    }
                    free(g->buttons[i].button.menu->buttons);
                    free(g->buttons[i].button.menu);
                    g->buttons[i].button.menu = NULL;
                }
            }

            free(g->buttons);
            g->buttons = NULL;
        }
            
        if(g->notices)
        {
            for (int i = 0; i < NUMBER_NOTICES; i++)
            {
            if(g->notices[i].notice.text)
            {
                TTF_DestroyText(g->notices[i].notice.text);
                g->notices[i].notice.text = NULL;
            }
            }
            free(g->notices);
            g->notices = NULL;
        }
        if (g->selecting_rect)
        {    
            free(g->selecting_rect);
            g->selecting_rect = NULL;
        }

        if (g->text_image)
        {
            SDL_DestroyTexture(g->text_image);
            g->text_image = NULL;
        }
      
        if (g->text_engine)
        {
            TTF_DestroyRendererTextEngine(g->text_engine);
            g->text_engine = NULL;
        }


        if (g->text_font)
        {
            TTF_CloseFont(g->text_font);
            g->text_font = NULL;
        }

        if (g->background)
        {
            SDL_DestroyTexture(g->background);
            g->background = NULL;
        }

        if (g->renderer)
        {
            SDL_DestroyRenderer(g->renderer);
            g->renderer = NULL;
        }
        if (g->window)
        {
            SDL_DestroyWindow(g->window);
            g->window = NULL;
        }
        
        // supprime tous les sous systèmes initialisés
        TTF_Quit();  
        SDL_Quit(); 

        free(g);
        g = NULL;
        *game = NULL;

        printf("ALL CLEAN !!!");
    }
}


void update_select_rect(Game * g, SDL_FPoint * initial_mouse_pos, SDL_FPoint * actual_mouse_point)
{
    float w, h;
    SDL_FPoint tmp;
    static SDL_FPoint init ;
    
    if (!g->selecting_rect) // if controle a été appuyé 
    {
        printf("Creation done!!!\n");
        g->selecting_rect = (SDL_FRect * )malloc(sizeof(SDL_FRect));
        if(!g->selecting_rect)
        {
            printf("Error while creating the selecting rectangle \n");
            exit(EXIT_FAILURE);
        }
        init = *initial_mouse_pos;
        w = h = 0;
    }
    else
        w = actual_mouse_point->x - init.x , h = actual_mouse_point->y - init.y;
        g->selecting_rect->h = h >= 0 ?  h : -h;
        g->selecting_rect->w = w >= 0 ?  w : -w;
        g->selecting_rect->x = w >= 0 ?  init.x : actual_mouse_point->x;
        g->selecting_rect->y = h >= 0 ?  init.y : actual_mouse_point->y;
}




element* convex_hull(Game* g, int index_algorithm, bool * default_t)
{
    element* points;
    int number; 
    static bool default_activated;
    if (default_t)// on veut changer l'état actuel du rendering
        default_activated = *default_t;
    if (g->grid.points)
    {
        if( g->grid.selected_points)
        {
            points =  g->grid.selected_points;
            number =  g->grid.number_selected_points;
            printf("Number selected points : %d", g->grid.number_selected_points);
        }   
        else
        {
            points =  g->grid.points;
            number =  g->grid.number_points;
        }
        // >>>>>>>>>> MODIF : Default et Step by Step marchent pour TOUS les algorithmes.
        // Le mode (default_activated) ne change que la lecture des etapes (voir steps.h). >>>>>>>>>>
        if (index_algorithm == 0 || index_algorithm == 1)
        {
            steps_clear(&g->player);                      // on repart de zero
            g->player.controlled = !default_activated;    // Step by Step = controle + texte
            element* result;
            if (index_algorithm == 0)
                result = graham_scan(&points, number, &g->player);
            else
                result = jarvis_march(&points, number, &g->player);
            steps_start(&g->player, default_activated ? DEFAULT_DELAY_MS : STEP_DELAY_MS);
            return result;
        }
        return NULL;
        // <<<<<<<<<< FIN MODIF <<<<<<<<<<
    }
    else 
        return NULL;
}

void select_point(Grid * grid, ButtonNoticePoint * p)
{
    if (p->point.is_pressed) return;                 // déjà sélectionné
    if (insert_first(&grid->selected_points, p) != 1) return;
    p->point.is_pressed = true;
    grid->number_selected_points++;
}


void unselect_point(Grid *grid, ButtonNoticePoint *p)
{
    if (!p->point.is_pressed) return;                // pas sélectionné : rien à faire
    element **link = &grid->selected_points;         // on modifie la vraie liste
    while (*link)
    {
        if ((*link)->data == p)
        {
            element *tmp = *link;
            *link = tmp->next;
            free(tmp);                               // le maillon seulement, PAS p
            break;
        }
        link = &(*link)->next;
    }
    p->point.is_pressed = false;
    grid->number_selected_points--;
}

void game_events(Game *g)
{
    while(SDL_PollEvent(&g->event))
        {
            switch (g->event.type)
            {
            case SDL_EVENT_QUIT :
                g->is_running = false;
                break;
            case SDL_EVENT_KEY_DOWN :
                steps_handle_key(&g->player, g->event.key.scancode);   // <<< MODIF >>> touches du mode Step by Step
                switch (g->event.key.scancode)
                {
                case SDL_SCANCODE_BACKSPACE : // SPACE KEY
                    g->is_running = false;
                    break;
                case SDL_SCANCODE_LCTRL :
                    if (!g->event.key.repeat) {
                        float mx, my; 
                        SDL_GetMouseState(&mx, &my);
                        printf("Pos : %f %f \n", mx, my);
                        SDL_FPoint actual_mouse_pos = (SDL_FPoint) {mx, my}; 
                        if (!g->selecting_rect) // controle appuyé pour la première fois
                        {   
                            update_select_rect(g, &actual_mouse_pos, &actual_mouse_pos);
                            element* current = g->grid.points;
                            while(current)
                            {
                                ButtonNoticePoint * p = ((ButtonNoticePoint*)current->data);
                                if (is_mouse_inside(*g->selecting_rect, p->rect.x, p->rect.y))// is the point inside the rect?
                                {
                                    select_point(&g->grid, p);
                                }
                                else
                                    unselect_point(&g->grid, p);
                                current = current->next;
                            }
                        }
                        else
                        {
                            update_select_rect(g, NULL, &actual_mouse_pos);
                            element* current = g->grid.points;
                            while(current)
                            {
                                ButtonNoticePoint * p = ((ButtonNoticePoint*)current->data);
                                if (is_mouse_inside(*g->selecting_rect, p->rect.x, p->rect.y))// is the point inside the rect?
                                {
                                    select_point(&g->grid, p);
                                }
                                else
                                    unselect_point(&g->grid, p);
                                current = current->next;
                            }
                        }
                    }
                    break;
                default:
                    break;
                }
                break;
            case SDL_EVENT_MOUSE_MOTION:
                SDL_FPoint actual_mouse_pos = (SDL_FPoint) {g->event.motion.x, g->event.motion.y}; 
                if (g->selecting_rect) 
                {
                    update_select_rect(g, NULL, &actual_mouse_pos);
                    element* current = g->grid.points;
                    while(current)
                    {
                        ButtonNoticePoint * p = ((ButtonNoticePoint*)current->data);
                        if (is_mouse_inside(*g->selecting_rect, p->rect.x, p->rect.y))// is the point inside the rect?
                        {
                            select_point(&g->grid, p);
                        }
                        else
                            unselect_point(&g->grid, p);
                        current = current->next;
                    }
                }
                break;
            case SDL_EVENT_KEY_UP : // if the control key is unpressed
                switch (g->event.key.scancode)
                {
                case SDL_SCANCODE_LCTRL : // control unpressed, clear the selecting rectangle
                    free(g->selecting_rect);
                    g->selecting_rect = NULL;
                    break;
                default:
                    break;
                }
                break;
            case SDL_EVENT_MOUSE_BUTTON_DOWN: 
                
                if (g->event.button.button == SDL_BUTTON_LEFT)
                {
                    float x = g->event.button.x;
                    float y = g->event.button.y;
                    int index_button = is_element_in_tab(g->buttons, NUMBER_BUTTONS, x, y);
                    if (index_button != -1) // un des boutons pressés
                    {
                        g->buttons[index_button].button.is_pressed = true;
                        if(g->buttons[index_button].button.menu)
                            g->buttons[index_button].button.menu->is_called = true;
                        // Wiping off the screen the menu if the click is anywhere else than the menu itself and its associated button
                        for (int k = 0; k < NUMBER_BUTTONS; k++)
                        {   
                            if (k == index_button) 
                                continue;
                            if (g->buttons[k].button.menu) // does this button have a menu ?
                            {
                                if (g->buttons[k].button.menu->is_called) // was the menu called?
                                {
                                    g->buttons[k].button.menu->is_called = false;
                                    
                                }
                            }
                                
                        }
                        switch (index_button)
                        {
                        case 4: 
                            steps_clear(&g->player);   // <<< MODIF >>> stoppe/vide la lecture des etapes
                            int state_grid = clear_grid(&g->grid);
                            if (state_grid == 0) // la grille a été vidée
                            {    g->grid.number_points = 0;
                                g->grid.number_selected_points = 0;
                            }
                            else // la grille est déjà vide 
                                {
                                   g->notices[1].notice.is_called = true;
                                   g->notices[1].notice.timer = NOTICE_TIME;
                                }
                            break;
                        case 1 : // clear convex hull
                            steps_clear(&g->player);   // <<< MODIF >>> stoppe/vide la lecture des etapes
                            clear_pile_points(&g->grid.pile_points);
                            break;
                        default:
                            break;
                        case 5: //delete
                            if(g->grid.pile_points) // si des processus comme le CH, le DT ou DV sont appliquées sur les points
                            {
                                g->notices[2].notice.is_called = true;
                                g->notices[2].notice.timer = NOTICE_TIME;
                                break;
                            }
                            int nb = delete(&g->grid.points, &g->grid.selected_points);
                            if (nb != 0) // des points ont été sélectionnés
                            {   g->grid.number_points -= nb;
                                g->grid.number_selected_points = 0;
                            }
                            else
                                {
                                   g->notices[0].notice.is_called = true;
                                   g->notices[0].notice.timer = NOTICE_TIME;
                                }
                            break;
                        case 8: // unselect all
                            element * current = g->grid.selected_points;
                            while (current)
                            {   // on trouve 
                                element * tmp = current;
                                ((ButtonNoticePoint*)current->data)->point.is_pressed = false;
                                current =  current->next;
                                parcours(&g->grid.selected_points, (ButtonNoticePoint*)tmp->data, remove_inside);
                            }
                            g->grid.number_selected_points = 0;
                            break;
                        }
                        
                    }
                    else // hors de la barre des outils
                    {
                        int index_menu_button = -1, j;
                        for (j = 0; j < NUMBER_BUTTONS; j++)
                        {   // let's check if the click was on a button of this button's menu
                            if (g->buttons[j].button.menu) // does this button have a menu ?
                            {
                                if (g->buttons[j].button.menu->is_called) // was the menu called?
                                {
                                    index_menu_button = is_element_in_tab(g->buttons[j].button.menu->buttons, g->buttons[j].button.menu->number_buttons, x, y);
                                    if (index_menu_button != -1 )// the wanted button was found 
                                        break;
                                }
                            }
                                
                        }
                        if(index_menu_button != -1) // it's really a button of a menu 
                        {
                            g->buttons[j].button.menu->buttons[index_menu_button].button.is_pressed = true;
                        switch (j) // case based on the index of the concerned tool bar button
                        {
                        case 0: // case of convex hull button
                            switch(index_menu_button)
                            {
                                case 3 : // Step by Step Default rendering
                                    g->notices[3].notice.is_called = true;
                                    g->notices[3].notice.timer = NOTICE_TIME;
                                    bool a = true;
                                    convex_hull(g, index_menu_button, &a);
                                    break;
                                case 4 : // step by step rendering with explanation
                                    g->notices[4].notice.is_called = true;
                                    g->notices[4].notice.timer = NOTICE_TIME;
                                    bool b = false;
                                    convex_hull(g, index_menu_button, &b);
                                    break;
                                default:
                                    if (g->grid.pile_points)
                                        clear_pile_points(&g->grid.pile_points);

                                    g->grid.pile_points = convex_hull(g, index_menu_button, NULL);
                                    if(!g->grid.pile_points) // no points on the grid
                                    {
                                        g->notices[1].notice.is_called = true;
                                        g->notices[1].notice.timer = NOTICE_TIME;
                                    }
                            }
                            
                            break;
                        }
                        }
                        else  // it's not a tool of the game, which means it's a point
                        {   
                            // Since the user clicked somewhere else instead of the tool bar or a menu, any menu shown on the screen must be wiped off.
                            for (int k = 0; k < NUMBER_BUTTONS; k++)
                            {   // let's check if the click was on a button of this button's menu
                                if (g->buttons[k].button.menu) // does this button have a menu ?
                                {
                                    if (g->buttons[k].button.menu->is_called) // was the menu called?
                                    {
                                        g->buttons[k].button.menu->is_called = false;
                                        
                                    }
                                }
                                    
                            }
                            ButtonNoticePoint *p = find_point(g->grid.points, x, y);
                            if (p == NULL) // le point n'existe pas encore
                            {
                                create_point(g, x, y);
                            }
                            else // point déjà crée pressé avec le bouton gauche souris = sélectionné
                            {
                                if (p->point.is_pressed) // point déjà sélectionné
                                {
                                    unselect_point(&g->grid, p);
                                }
                                else // point pas encore sélectionné
                                {   
                                    select_point(&g->grid, p);
                                }
                            }
                            
                        }
                        
                    }
                }
                break;
            case SDL_EVENT_MOUSE_BUTTON_UP : 
                if (g->event.button.button == SDL_BUTTON_LEFT)
                {
                    int i, j;
                    for (i = 0; i < NUMBER_BUTTONS; i++)
                    {   if (!g->buttons[7].button.is_pressed && i == 6 && g->grid.points)
                            continue;
                        g->buttons[i].button.is_pressed = false;
                        if (g->buttons[i].button.menu) // does this button have a menu ?
                        {
                            if (g->buttons[i].button.menu->is_called) // was the menu called?
                            {
                                for (j = 0; j < g->buttons[i].button.menu->number_buttons; j++)
                                {
                                    g->buttons[i].button.menu->buttons[j].button.is_pressed = false;
                                }
                            }                                
                        }
                    }
                }
                break;
            default:
                break;
            }

        }
}


void create_point(Game* g, float x, float y)
{
    steps_clear(&g->player);   // <<< MODIF >>> les instantanes ne correspondraient plus a la grille
    
    ButtonNoticePoint* p = (ButtonNoticePoint*) calloc(1, sizeof(ButtonNoticePoint));
    if (!p || insert_first(&g->grid.points, p) != 1)
    {
        printf("Memory allocation failed!\n");
        free(p);
        exit(0);
    }

    p->color_rect = POINTS_COLOR;
    p->point.color_rect_pressed = POINTS_COLOR_PRESSED;
    p->rect.x = x;
    p->rect.y = y;
    p->rect.w = DIM_POINTS;
    p->rect.h = DIM_POINTS;
    p->point.is_pressed = false;
    p->type = 2;

    printf("Point %d : x = %f, y = %f\n",
    g->grid.number_points,
    p->rect.x,
    p->rect.y);

    g->grid.number_points++;
}

void game_draw(Game *g)
{   
    int i = 0;
    static float step_w = 0;
    static float step_h = 0;
    float width = 200, height = 50;
    float pos_x = step_w + width, pos_y = step_h + height;
    static bool widthLimitReached = false, heightLimitReached = false;

    SDL_RenderClear(g->renderer);

    SDL_RenderTexture(g->renderer, g->background, NULL, NULL);
    
    // draw all butons except delete
    for (int i = 0; i < NUMBER_BUTTONS; i++)
    {
        draw_buttons_notices(g->renderer, &g->buttons[i]);
        if (g->buttons[i].button.menu && g->buttons[i].button.menu->is_called)
        {
            for (int j = 0; j < g->buttons[i].button.menu->number_buttons; j++)
            {
                draw_buttons_notices(g->renderer, &g->buttons[i].button.menu->buttons[j]);
                
            }
        }
    }

    //draw notices
    for (int i = 0; i < NUMBER_NOTICES; i++)
    {
        draw_buttons_notices(g->renderer, &g->notices[i]);
    }


    for (element *e = g->grid.points; e != NULL; e = e->next)
    {
        draw_point(g->renderer, *(ButtonNoticePoint*)e->data);
    }
    if(g->buttons[6].button.is_pressed)
    {
        if (!draw_line(g->renderer, &g->grid.selected_points)) // il y a des points 
        {
            if (!draw_line(g->renderer, &g->grid.points)) // toute la grille 
            {
                g->notices[1].notice.is_called = true;
                g->notices[1].notice.timer = NOTICE_TIME;
            }
        }
    }

    if (g->selecting_rect) 
    {
        SDL_SetRenderDrawColor(g->renderer, 0 , 255, 0, 80);
        if (g->selecting_rect->h == 0 && g->selecting_rect->w == 0) // est ce que la souris est toujours à la position  initiale
        {
            SDL_RenderPoint(g->renderer, g->selecting_rect->x, g->selecting_rect->y);
        }
        else if (g->selecting_rect->h != 0 && g->selecting_rect->w != 0)
        {
            SDL_RenderFillRect(g->renderer, g->selecting_rect);
        }
        else
        {
            SDL_RenderLine(g->renderer, g->selecting_rect->x, g->selecting_rect->y, g->selecting_rect->x + g->selecting_rect->w, g->selecting_rect->y + g->selecting_rect->h);
        }
    }

    // >>>>>>>>>> MODIF : pendant la lecture des etapes on dessine l'etape courante, sinon l'enveloppe finale >>>>>>>>>>
    steps_update(&g->player);
    if (g->player.active)
        steps_draw(g->renderer, &g->player);
    else   // (le "if" d'origine ci-dessous devient un "else if")
    // <<<<<<<<<< FIN MODIF <<<<<<<<<<
    if (g->grid.pile_points)
    {
        draw_line(g->renderer, &g->grid.pile_points);
    }

    SDL_FRect text_image_rect = {step_w, step_h, width, height};

    if (pos_x == 200)
    {
        widthLimitReached = false;
    }
    else if (pos_x == WIDTH)
    {
        widthLimitReached = true;
    }
    if (pos_y == 50)
    {
        heightLimitReached = false;
    }
    else if (pos_y == HEIGHT)
    {
        heightLimitReached = true;
    }

    
    if (!widthLimitReached)
        step_w ++;
    else
        step_w --;
    if (!heightLimitReached)
        step_h ++;
    else 
        step_h --;


    SDL_RenderTexture(g->renderer, g->text_image, NULL, &text_image_rect);
    

    SDL_RenderPresent(g->renderer);

}

void game_run(Game *g)
{
    while (g->is_running)
    {
        game_events(g);
        
        game_draw(g);


        SDL_Delay(16);
    }
    
    
}


