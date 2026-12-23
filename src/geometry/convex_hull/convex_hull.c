#include "convex_hull.h"


float scalar_product(Vector v1, Vector v2)
{
    float a1 = v1.b.rect.x - v1.a.rect.x, b1 = v1.b.rect.y - v1.a.rect.y, a2 = v2.b.rect.x - v2.a.rect.x, b2 = v2.b.rect.y - v2.a.rect.y;
    return a1 * a2 + b1 * b2 ;
}

float cross_product(Vector v1, Vector v2)
{
    float a1 = v1.b.rect.x - v1.a.rect.x, b1 = v1.b.rect.y - v1.a.rect.y, a2 = v2.b.rect.x - v2.a.rect.x, b2 = v2.b.rect.y - v2.a.rect.y;
    return b2 * a1 - b1 * a2;
}

float calcul_angle(Vector v1, Vector v2)
{
    return atan2f(cross_product(v1, v2), scalar_product(v1, v2));
}


// En coordonnées d'écran (y vers le bas), un virage à gauche visuel
// correspond à un produit vectoriel négatif. Colinéaire => faux (on dépile).
bool counter_clockwise(Vector v1, Vector v2)
{
    return cross_product(v1, v2) <= 0;
}

// Point le plus bas à l'écran (y le plus grand), en coordonnées d'écran
ButtonNoticePoint lowest_point(element** points)
{
    ButtonNoticePoint low_point = *(ButtonNoticePoint*)(*points)->data;
    for (element* current = (*points)->next; current != NULL; current = current->next)
    {
        ButtonNoticePoint* p = (ButtonNoticePoint*)current->data;
        if (p->rect.y > low_point.rect.y)
            low_point = *p;
    }
    return low_point;
}

void permutation(ButtonNoticePoint* a, ButtonNoticePoint* b)
{
ButtonNoticePoint temp = *a;
*a = *b;
*b = temp;

}


void tri_par_insertion(ButtonNoticePoint *tab, int n)
{
    ButtonNoticePoint temp;
    for (int i = 1; i < n; i++)
    {
        ButtonNoticePoint key = tab[i];
        int j = i - 1;

        while (j >= 0 &&
            tab[j].point.angle_horizontal >
            key.point.angle_horizontal)
        {
            tab[j + 1] = tab[j];
            j--;
        }

        tab[j + 1] = key;
    }
}


void sorting_points(ButtonNoticePoint low_point, ButtonNoticePoint* tab_points, element** points, int num)
{
    int i = 0;
    for (element* current = *points; current != NULL; current = current->next)
    {
        ButtonNoticePoint p = *(ButtonNoticePoint*)current->data; // copie
        if (p.rect.x == low_point.rect.x && p.rect.y == low_point.rect.y)
            continue; // c'est le point de départ
        if (i >= num - 1)
            break;
        // angle par rapport à l'horizontale, y inversé car l'écran va vers le bas
        p.point.angle_horizontal = atan2f(low_point.rect.y - p.rect.y, p.rect.x - low_point.rect.x);
        tab_points[i++] = p;
    }
    tri_par_insertion(tab_points, i);
}


// >>>>>>>>>> MODIF : ajout du parametre StepPlayer *sp (peut etre NULL) >>>>>>>>>>
// element* graham_scan(element** points, int number_points)   // ancienne signature
element* graham_scan(element** points, int number_points, StepPlayer *sp)
// <<<<<<<<<< FIN MODIF <<<<<<<<<<
{
    if (!points || !*points)
        return NULL;

    // finding the first point of the stack whatever the number_points is with the necessary condition of number_points being not null.
    ButtonNoticePoint low_point = lowest_point(points);
    element* pile = NULL;              // pile vide
    element** pile_points = &pile;
    insert_first_point(pile_points, &low_point);
    if (number_points >= 2)
    {
        ButtonNoticePoint* tab_points = (ButtonNoticePoint*)malloc((number_points - 1) * sizeof(ButtonNoticePoint));
        if (!tab_points)
        {
            printf("Error (Convex Hull) while sorting points ");
            exit(0);
        }
        sorting_points(low_point, tab_points, points, number_points);
        steps_record(sp, pile, NULL, NULL, &low_point, "Turn (green) = lowest point ; the other points are sorted based on angles");   // <<< MODIF >>>

        insert_first_point(pile_points, &tab_points[0]);
        steps_record(sp, pile, &low_point, &tab_points[0], NULL, "We put the first sorted point on the stack");   // <<< MODIF >>>
        if (number_points >= 3)
        {
            for (int i = 1; i < number_points - 1; i++)
            {
                // We keep poping point off the stack if the turn is not clockwise
                while ((*pile_points)->next != NULL)
                {
                    ButtonNoticePoint top    = *(ButtonNoticePoint*)(*pile_points)->data;
                    ButtonNoticePoint second = *(ButtonNoticePoint*)(*pile_points)->next->data;
                    Vector v1 = {second, top};
                    Vector v2 = {top, tab_points[i]};

                    // >>>>>>>>>> MODIF : on enregistre le test de virage (lignes d'origine conservees en commentaire) >>>>>>>>>>
                    steps_record(sp, pile, &top, &tab_points[i], NULL, "Test of the turn with the point %d", i);
                    // if (counter_clockwise(v1, v2))
                    //     break;
                    if (counter_clockwise(v1, v2))
                    {
                        steps_record(sp, pile, &top, &tab_points[i], NULL, "Counterclockwise turn : we keep");
                        break;
                    }
                    // <<<<<<<<<< FIN MODIF <<<<<<<<<<

                    free((*pile_points)->data);
                    remove_first(pile_points, NULL);
                    steps_record(sp, pile, &top, &tab_points[i], NULL, "Clockwise turn : we pop out");   // <<< MODIF >>>
                }
                insert_first_point(pile_points, &tab_points[i]);
                steps_record(sp, pile, NULL, NULL, NULL, "We stack up the point %d", i);   // <<< MODIF >>>
            }

            insert_first_point(pile_points, &low_point); // fermer le polygone
            steps_record(sp, pile, NULL, NULL, NULL, "Hull finished");   // <<< MODIF >>>
        }
        free(tab_points);  
    }
    return pile;
}

// >>>>>>>>>> MODIF : ajout du parametre StepPlayer *sp (peut etre NULL) >>>>>>>>>>
// element* jarvis_march(element** points, int number_points)   // ancienne signature
element* jarvis_march(element** points, int number_points, StepPlayer *sp)
// <<<<<<<<<< FIN MODIF <<<<<<<<<<
{

    if (!points || !*points)
        return NULL;

    // finding the first point of the stack whatever the number_points is with the necessary condition of number_points being not null.
    ButtonNoticePoint low_point = lowest_point(points);
    element* pile = NULL;              // pile vide
    element** pile_points = &pile;
    element * current;
    ButtonNoticePoint top_pile, second_pile;
    Vector v2, v1;
    float min, angle ;
    ButtonNoticePoint * point_angle_min; 
    insert_first_point(pile_points, &low_point);
    bool is_loop_beginning = true;
    
    if (number_points == 2) // if there is only two points in the grid
    {
        insert_first_point(pile_points, (ButtonNoticePoint*)(*points)->next->data);
        steps_record(sp, pile, NULL, NULL, NULL, "Hull finished");   // <<< MODIF >>>

    }
    else if (number_points >= 3)
    {
        // we keep looping until we come back to the first point
        do
        { 
            if (is_loop_beginning)   // if we are at the beginning of the loop
            {   
                top_pile = *(ButtonNoticePoint*)(*pile_points)->data;
                current = (*points);
                if (pointA_equals_pointB(top_pile, *(ButtonNoticePoint*)current->data))// the first point of the points list appeared to be the lowest point 
                    current = current->next;
                v2 = (Vector){top_pile, *(ButtonNoticePoint*)current->data};
                min = atan2f(v2.a.rect.y - v2.b.rect.y, v2.a.rect.x - v2.b.rect.x );
                point_angle_min = (ButtonNoticePoint*)current->data; 
                current = current->next;                 
                while (current) 
                {
                    if (pointA_equals_pointB(top_pile, *(ButtonNoticePoint*)current->data))// the first point of the points list appeared to be the lowest point 
                    {
                        current = current->next;                        
                        continue;
                    }
                    v2 = (Vector){top_pile, *(ButtonNoticePoint*)current->data};
                    angle = atan2f(v2.a.rect.y - v2.b.rect.y, v2.a.rect.x - v2.b.rect.x );
                    if ( min > angle)// a new minimum
                    {
                        min = angle;
                        point_angle_min = (ButtonNoticePoint*)current->data; 
                    }
                    steps_record(sp, pile, &top_pile, (ButtonNoticePoint*)current->data, point_angle_min, "Testing candidate (orange) ; green = actual best angle");   // <<< MODIF >>>
                    current = current->next;
                }   
                insert_first_point(pile_points, point_angle_min);
                steps_record(sp, pile, NULL, NULL, NULL, "Next point of the hull kept");   // <<< MODIF >>>
                is_loop_beginning = false;
                continue;
            }
            current = *points; 
            top_pile    = *(ButtonNoticePoint*)(*pile_points)->data;
            second_pile = *(ButtonNoticePoint*)(*pile_points)->next->data;
            v1 = (Vector){second_pile, top_pile};
             if (pointA_equals_pointB(top_pile, *(ButtonNoticePoint*)current->data))// the first point of the points list appeared to be the lowest point 
                    current = current->next;
            v2 = (Vector){top_pile, *(ButtonNoticePoint*)current->data};
            min = calcul_angle(v1, v2);
            point_angle_min = (ButtonNoticePoint*)current->data; 
            current = current->next;
            while (current) 
            {
                if (pointA_equals_pointB(top_pile, *(ButtonNoticePoint*)current->data))// the first point of the points list appeared to be the lowest point 
                {
                    current = current->next;                        
                    continue;
                }
                v2 = (Vector){top_pile, *(ButtonNoticePoint*)current->data};
                angle = calcul_angle(v1, v2);
                if ( min > angle)// a new minimum
                {
                    min = angle;
                    point_angle_min = (ButtonNoticePoint*)current->data; 
                }

                steps_record(sp, pile, &top_pile, (ButtonNoticePoint*)current->data, point_angle_min, "Testing candidate (orange) ; green = actual best angle");   // <<< MODIF >>>
                current = current->next;
            }
        
            insert_first_point(pile_points, point_angle_min);
            steps_record(sp, pile, NULL, NULL, NULL, "Next point of the hull kept");   // <<< MODIF >>>
        }while (!pointA_equals_pointB(*((ButtonNoticePoint*)pile->data), low_point));
        steps_record(sp, pile, NULL, NULL, NULL, "Hull finished");   // <<< MODIF >>>
    }

        
    return pile;
}


