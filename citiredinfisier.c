#define CRT_SECURE_NO_WARNINGS_

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

struct StructuraMasina {
    int id;
    int nrUsi;
    float pret;
    char* model;
    char* numeSofer;
    unsigned char serie;
};

typedef struct StructuraMasina Masina;

void printMasina(Masina masina) {
    printf("ID:%d\n", masina.id);
    printf("nrUsi:%d\n", masina.nrUsi);
    printf("ID:%.2f\n", masina.pret);
    printf("ID:%s\n", masina.model);
    printf("ID:%s\n", masina.numeSofer);
    printf("ID:%c\n", masina.serie);
}

void afisareVectoriMasini(Masina* masini, int nrMasini) {
    if (nrMasini<1) {
        printf("Nu Exista Masini");
    }
    else {
        for (int i=0;i<nrMasini;i++) {
            printMasina(masini[i]);
            printf("\n");
        }
    }
}

void adaugareMasinaInVector(Masina** masini, int* nrMasini, Masina masinaNoua) {
    Masina* aux = (Masina*)malloc(sizeof(Masina)*((*nrMasini)+1));
    for (int i=0;i<(*nrMasini);i++) {
        aux[i]=(*masini)[i];
    }
    aux[(*nrMasini)]=masinaNoua;
    free(*masini);
    (*masini)=aux;
    (*nrMasini)++;
}

Masina initializareMasina(int id, int nrUsi, float pret, char* model, char* numeSofer, char serie) {
    Masina masina;
    masina.id= id;
    masina.nrUsi=nrUsi;
    masina.pret=pret;
    masina.model= (char*)malloc(sizeof(char)*strlen(model));
    strcpy(masina.model, model);
    masina.numeSofer= (char*)malloc(sizeof(char)*strlen(numeSofer));
    strcpy(masina.numeSofer, numeSofer);
    masina.serie=serie;
    return masina;
}

Masina citireMasinaDinFisier(FILE* file) {
    Masina m;
    char buffer[100];
    char sep[4]=",;\n";
    fgets(buffer, 100,file);
    m.id = atoi(strtok(buffer, sep));
    m.nrUsi = atoi(strtok(NULL, sep));
    m.pret = atof(strtok(NULL, sep));
    char* aux;
    aux = strtok(NULL, sep);
    m.model=(char*)malloc(strlen(aux)+1);
    strcpy(m.model, aux);
    aux = strtok(NULL, sep);
    m.numeSofer=(char*)malloc(strlen(aux)+1);
    strcpy(m.numeSofer, aux);
    m.serie = strtok(NULL, sep)[0];
    return m;
}

Masina* citireVextorMasiniInFisier(const char* numeFisier, int* nrMasiniCitite) {
    FILE* file=fopen(numeFisier,"r");
    Masina* masini= NULL;
    (*nrMasiniCitite)=0;
    while (!feof(file)) {
        adaugareMasinaInVector(&masini, nrMasiniCitite, citireMasinaDinFisier(file));
    }
    fclose(file);
    return masini;
}

void dezalocareVextorMasini(Masina** masini, int* nrMasini) {
    for (int i =0;i,nrMasini;i++) {
        free((*vector)[i].model);
        free((*vector)[i].numeSofer);
    }
}

int main() {
    int nrMasini = 0;
    // Masina* masini= (Masina*)malloc(sizeof(Masina)*nrMasini);
    // char numeMasina[80]="pipi";
    // masini[0]=initializareMasina(1,2,55,"caca","pisu",'A');
    // masini[1]=initializareMasina(1,2,55,"caca","pisu",'A');
    Masina* masini = citireVextorMasiniInFisier("masini.txt", &nrMasini);

    afisareVectoriMasini(masini, nrMasini);
    return 0;
}
