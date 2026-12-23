#include "list.h"
#include<stdio.h>
#include<stdlib.h>
#include<string.h>


int parcours (element** tete,void*data,int(*operation)(element**liste,void*userdata))
{

    int compteur=0,k=0;
    element**curr=tete;
    if(tete==0)
        return -1;

    do
    {
        compteur++;
        if(operation)
        {
            k=operation(curr,data); 
            if (k==1)
                return k;
            else
            {
                curr=*curr==0 ? 0 : &((*curr)->next);
            }
        }
            
        else 
            return 0;

        
    }
    while(curr && *curr);
    return compteur;
   
}



int creation(element**elem,void*data)
{
    if (data==NULL)
        return 0;
    else 
    {
        element*elemen=(element*)malloc(sizeof(element));
        if(elemen==NULL)
        exit(0);
        elemen->data=data;
        elemen->next=NULL;
        return 1;
    }
}




int insert_first(element**elem,void*data)
{
    if (elem==NULL || data==NULL)
        return -1;

    element* elemen=(element*)malloc(sizeof(element));
    if(elemen==NULL)
        exit(0);

    elemen->data=data;
    elemen->next=*elem;
    
    *elem=elemen;
    return 1;

}

int insert_avant_p(element**elem,void*data)
{

    if( data==NULL)
    {
        return 1;
    }
    else{
        if(*elem==NULL)
        return 1;
        
        else
        {
        element* elemen=(element*)malloc(sizeof(element));
        if(elemen==NULL)
            exit(0);

        elemen->data=data;
        elemen->next=(*elem)->next;
        (*elem)->next=elemen;
        return 1;
        }
    }

}


int insert_apres_p(element**elem,void*data)
{
if( data==NULL)
    {
        return 1;
    }
    else{
        if(*elem==NULL)
        return 1;
        
        else
        {
        element* elemen=(element*)malloc(sizeof(element));
        if(elemen==NULL)
            exit(0);

        elemen->data=data;
        elemen->next=(*elem)->next;
        (*elem)->next=elemen;
        return 1;
        }
    }

}



int insert_end(element**elem,void*data)
{
    if (data!=NULL)
    {
        if(*elem==NULL)
        {
            element*elemen=(element*)malloc(sizeof(element));
            if(elemen==NULL)
                exit(0);
           elemen->data=data;
           elemen->next=*elem;
           *elem=elemen;
            return 1;
        }
        else 
        {
            if((*elem)->next==NULL)
            {
            element*elemen=(element*)malloc(sizeof(element));
            if(elemen==NULL)
                exit(0);
           elemen->data=data;
           elemen->next=NULL;
           (*elem)->next=elemen;
           return 1;
            }
            else
                return 0;
        }
        
    }

}
    

int recherche(element**elem,void*data)
{
    if(data!=NULL)
    {
        if(*elem==NULL)
        {
            return 0;
        }
        else 
        {
           if ((*elem)->data == data)
            return 1;
        return 0;
        }
    } 
    return 0;
}


int len_list(element**elem,void*data)
{
    if(data==NULL)
    {
        return 1;
    }
    else
    {
        
        if(*elem==NULL)
        {
            return 1;
        }
        (*((int*)data))++;
        return 0;
    }
}

int remove_first(element**elem,void*data)
{
    element*p;
    if (*elem!=NULL)
    {
        
            p=*elem;
            *elem=(*elem)->next;
            free(p);

    }
    return 1;


}


int remove_inside(element**elem,void*data)
{
    element*p;
    if(data==NULL)
    {
        return 1;
    }
    else
    { 
        if (*elem!=NULL)
        {
            if ((*elem)->data==data) // l'élément à supprimer est le tete
            {
                printf("Cas tete\n");
                remove_first(elem, NULL);
                return 1;
            }
            if((*elem)->next!=NULL)
            {
                if((*elem)->next->data==data)
                {

                    p=(*elem)->next;
                    (*elem)->next=p->next;
                    free(p);
                    return 1;
                }
                else 
                    return 0;

            }
        }
        return 1;
    }

}

int remove_end(element**elem,void*data)
{
    element*p;
    if (*elem!=NULL )
    {
        if((*elem)->next==NULL)//liste ne contenant qu'un seul element
        {
            p=*elem;
            *elem=NULL;
            free(p);
        }
        else if((*elem)->next->next==NULL)
        {
            p=(*elem)->next;
            (*elem)->next=NULL;
            free(p);


        }
        else 
            return 0;

    }
    return 1;

}



//Livre

int creation_oeuvre(element**elem,void*data)
{
    if (data!=NULL)
    {
        if(*elem==NULL)
        {
            livre*elemen=(livre*)malloc(sizeof(livre));
            
            if(elemen==NULL)
                exit(0);

            elemen->data=(Infos_livre*)malloc(sizeof(Infos_livre));
            if(elemen->data==NULL)
                exit(0);
            //remplir les infos du livre
           strcpy(elemen->data->titre,((Infos_livre*)data)->titre);
           elemen->data->num_exemplaire=0;
           elemen->data->exem_tete=NULL;
           elemen->next=NULL;
           *((livre**)elem)=elemen;
            return 1;
        }
        else 
        {
            if(strcmp(((Infos_livre*)(*elem)->data)->titre,((Infos_livre*)data)->titre)==0)
            return 1;
            if((*elem)->next==NULL)
            {
            livre*elemen=(livre*)malloc(sizeof(livre));
            
            if(elemen==NULL)
                exit(0);

            elemen->data=(Infos_livre*)malloc(sizeof(Infos_livre));
            if(elemen->data==NULL)
                exit(0);
            //remplir les infos du livre
           strcpy(elemen->data->titre,((Infos_livre*)data)->titre);
           elemen->data->num_exemplaire=0;
           elemen->data->exem_tete=NULL;
           elemen->next=NULL;
           (*((livre**)elem))->next=elemen;
           return 1;
            }
            else
                return 0;
        }
        
    }

}


int insert_end_livre(element**elem,void*data)
{
    if (data!=NULL)
    {
        if(*elem==NULL)
        {
            element*elemen=(element*)malloc(sizeof(element));
            if(elemen==NULL)
                exit(0);
           elemen->data=data;
           elemen->next=*elem;
           *elem=elemen;
            return 1;
        }
        else 
        {
            if(*((int*)((*elem)->data))==*(((Exemplaire*)data)->data))
            return 1;
            if((*elem)->next==NULL)
            {
            element*elemen=(element*)malloc(sizeof(element));
            if(elemen==NULL)
                exit(0);
           elemen->data=data;
           elemen->next=NULL;
           (*elem)->next=elemen;
           return 1;
            }
            else
                return 0;
        }
        
    }

}



int print_list_int(element**elem,void*data)
{
    if( *elem==NULL)
    return 1;
    printf("Exemplaire_Id : %d  ",*((int*)(*elem)->data));
    return 0;
}

int fprint_list_int(element**elem,void*data)
{
    if( *elem==NULL)
    return 1;
    if(data!=NULL) 
    fprintf((FILE*)data, "Exemplaire_Id : %d  ",*((int*)(*elem)->data));
    return 0;
}




int ajout_exemplaire(element**elem,void*data)
{

    if (data==NULL || *elem==NULL)
    return 1;
    parcours((element**)(&((Infos_livre*)(*elem)->data)->exem_tete),data,insert_end_livre);


}

int liste_oeuvres(element**elem,void*data)
{
    if( *elem==NULL)
    return 1;
    printf("Titre : %s Nombres_exemplaires: %d \n",((Infos_livre*)(*elem)->data)->titre, ((Infos_livre*)(*elem)->data)->num_exemplaire);
    return 0;
}

int liste_exemplaires(element**elem,void*data)
{
    if(*elem==NULL || data==NULL)
    return 1;

    if(strcmp(((Infos_livre*)(*elem)->data)->titre,(char*)data)==0)
    {
        if (((Infos_livre*)(*elem)->data)->num_exemplaire!=0)
        {
            parcours((element**)&((Infos_livre*)(*elem)->data)->exem_tete,0,print_list_int);
            return 1;
        }
        return 0;

    }
    return 0;
   
}

int ecriture_sur_memoire(element**elem,void*data)
{
    if (*elem==NULL)
    return 1;

    FILE *FICHIER; /* pointeur sur FILE */
    FICHIER = fopen("Mediatheque.txt", "a");  /* write*/
    if(FICHIER!=NULL) 
    {
        fprintf(FICHIER,"Titre : %s Nombres_exemplaires: %d ",((Infos_livre*)(*elem)->data)->titre, ((Infos_livre*)(*elem)->data)->num_exemplaire);
        if (((Infos_livre*)(*elem)->data)->num_exemplaire!=0)
        {
            parcours((element**)&((Infos_livre*)(*elem)->data)->exem_tete,FICHIER,fprint_list_int);
        }
        fprintf(FICHIER,"\n");

    }
    fclose(FICHIER);
    return 0;

}

// points
int insert_first_point(element**elem,void*data)
{

    if (elem == NULL || data == NULL)
        return -1;

    element* elemen = (element* )malloc(sizeof(element));
    if(elemen == NULL)
        exit(0);

    ButtonNoticePoint *copy = (ButtonNoticePoint*)malloc(sizeof(ButtonNoticePoint));
    if (copy == NULL)
    {
        free(elemen);
        exit(0);
    }
    *copy = *(ButtonNoticePoint*)data;   // copie complète du point

    elemen->data = copy;
    elemen->next = *elem;
    *elem = elemen;
    return 1;

}
