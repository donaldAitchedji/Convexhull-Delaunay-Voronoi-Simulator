#ifndef LIST_H
#define LIST_H

#include "../graphics/ButtonNoticePoint.h"

typedef struct Exemplaire{
    int *data;
    struct Exemplaire *next;
}Exemplaire;


typedef struct Infos_livre {
    char titre[30];
    int num_exemplaire;
    Exemplaire *exem_tete;
}Infos_livre;



struct livre{
    Infos_livre*data;
    struct livre*next;
};

typedef struct livre livre;


struct element{
    void*data;
    struct element*next;
};

typedef struct element element;

int parcours (element** liste,void*data,int(*operation)(element**liste,void*userdata));

int recherche(element**elem,void*data);

int creation(element**elem,void*data);

int insert_first(element**elem,void*data); 

int insert_end(element**elem,void*data);

int len_list(element**elem,void*data);

int remove_first(element**elem,void*data);

int remove_inside(element**elem,void*data);

int remove_end(element**elem,void*data);

int insert_avant_p(element**elem,void*data);

int insert_apres_p(element**elem,void*data);

int free_list(element**elem,void*data);

// points
int insert_first_point(element**elem,void*data);

int remove_entire_list(element ** elem, void* data);



//livre
int creation_oeuvre(element**elem,void*data);

int ajout_exemplaire(element**elem,void*data);

int insert_end_livre(element**elem,void*data);

int liste_oeuvres(element**elem,void*data);

int liste_exemplaires(element**elem,void*data);

int print_list_int(element**elem,void*data);

int ecriture_sur_memoire(element**elem,void*data);

#endif