// Convex hull
#ifndef CONVEX_HULL
#define CONVEX_HULL

#include "../../data_structures/list.h"
#include "stdbool.h"
#include "math.h"
#include "../../graphics/ButtonNoticePoint.h" 
#include "stdio.h"
#include "../../graphics/Point.h"
#include "../../graphics/steps.h"   // <<< MODIF >>> (type StepPlayer)



typedef struct Vector{

    ButtonNoticePoint a;
    ButtonNoticePoint b;
}Vector;

// Graham scan

ButtonNoticePoint lowest_point(element** points);

void sorting_points(ButtonNoticePoint lowest_point, ButtonNoticePoint* tab_points, element** points, int num);

float norm_vector(Vector v);

float scalar_product(Vector v1, Vector v2);

float cross_product(Vector v1, Vector v2);

float calcul_angle(Vector v1, Vector v2);

bool counter_clockwise(Vector v1, Vector v2);

//Graham scan
// element* graham_scan(element** points, int number_points);   // ancienne version
// >>>>>>>>>> MODIF : parametre StepPlayer *sp (NULL = pas d'enregistrement) >>>>>>>>>>
element* graham_scan(element** points, int number_points, StepPlayer *sp);
// <<<<<<<<<< FIN MODIF <<<<<<<<<<

//Jarvis march 
// element* jarvis_march(element** points, int number_points);   // ancienne version
// >>>>>>>>>> MODIF : parametre StepPlayer *sp (NULL = pas d'enregistrement) >>>>>>>>>>
element* jarvis_march(element** points, int number_points, StepPlayer *sp);
// <<<<<<<<<< FIN MODIF <<<<<<<<<<

// Andrew's monoton chain
element* andrew_monoton_chain(element** points);

#endif
