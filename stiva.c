#include<stdio.h>
#include<malloc.h>
#include<string.h>

struct Firma{
    char* name;
    int nrAngajati;
    float revenue;
};
typedef struct Firma Firma;
typedef struct Nod Nod;

struct Nod{
    Firma info;
    Nod* next_p;
};


Firma initializareFirma(char* name, int nrAngajati, float revenue){
    Firma f;
    f.name = (char*)malloc(strlen(name)+1);
    strcpy(f.name, name);
    f.nrAngajati=nrAngajati;
    f.revenue=revenue;
    return f;
}

void push(Nod** varf_p, Firma f){
    Nod* nou_p = (Nod*)malloc(sizeof(Nod));
    nou_p->next_p = (*varf_p);
    nou_p->info = f;
    (*varf_p) = nou_p;
}

Firma pop(Nod** varf_p){
    if((*varf_p== NULL)){
        return initializareFirma(NULL, 0, 0);
    }
    Firma f;
    f =(*varf_p)->info;
    Nod* aux;
    aux = (*varf_p);
    *varf_p=(*varf_p)->next_p;
    //dezalaocare char* din ->info
    free(aux);
    return f; 
}




void afisareFirma(Firma f){
    printf("Firma %s, are %d angajati si are un profit de %.02f pessos.\n", f.name ,f.nrAngajati, f.revenue);
}

int main(){
    Nod* stiva = NULL;
    Firma f = initializareFirma("box", 2, 777.7);
    Firma f2 = initializareFirma("bob", 4, 888.8);
    Firma f4 = initializareFirma("bibi", 6, 90090);
    afisareFirma(f);
    push(&stiva, f);
    push(&stiva, f2);
    push(&stiva, f4);
    afisareFirma(pop(&stiva));
    afisareFirma(pop(&stiva));

    return 0;
}