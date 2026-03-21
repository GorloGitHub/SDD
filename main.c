#include<stdlib.h>
#include<stdio.h>
#include<string.h>


typedef struct Meal Meal;
typedef struct Nod Nod;
typedef struct HashTable HashTable;

enum typeOfMeal{
    Breakfast,
    Lunch,
    Dinner,
    Treat,
    Unknown
};

typedef enum typeOfMeal typeOfMeal;

struct Meal{
    typeOfMeal MealType;
    char* MealName;
    int calories;
};

struct Nod{
    Meal info;
    Nod* next;
};

struct HashTable{
    int size;
    Nod** vector;
};


Meal readMealFromFile(FILE* file){
    char buffer[100];
    char sep[3] = ",\n";
    fgets(buffer, 100, file);
    char* aux;
    Meal m;
    aux = strtok(buffer,sep);
    if(strcmp(aux, "Breakfast") == 0){
        m.MealType = Breakfast;
    }
    else if (strcmp(aux, "Lunch") == 0)
    {
        m.MealType = Lunch;
    }
    else if (strcmp(aux,"Dinner") == 0)
    {
        m.MealType = Dinner;
    }
    else if (strcmp(aux, "Treat") == 0)
    {
        m.MealType = Treat;
    }
    else{
        m.MealType = Unknown;
    }
    aux = strtok(NULL, sep);
    m.MealName=malloc(strlen(aux)+1);
    strcpy(m.MealName, aux);
    m.calories = atoi(strtok(NULL, sep));
    
    return m;
}

void inserareLaSfarsit(Nod** cap, Meal m){
    Nod* nou = (Nod*)malloc(sizeof(Nod));
    nou->next=NULL;
    nou->info=m;

    if((*cap)==NULL){
        *cap=nou;
    }
    else{
        Nod* aux = *cap;
        while(aux->next!=NULL){
            aux = aux->next;
        }
        aux->next=nou;
    }
}

HashTable initHT(int size){
    HashTable HT;
    HT.size=size;
    HT.vector=(Nod**)malloc(sizeof(Nod*)*size);
    for(int i=0;i<size;i++){
        HT.vector[i] = NULL;
    }
    return HT;
}

int hash(Meal m){
    return (int)m.MealType;
}

void inserareHT(HashTable HT, Meal m){
    if(HT.size>0){
        int pozitie = hash(m);
        if(pozitie>=0 && pozitie<HT.size){
            inserareLaSfarsit(&(HT.vector[pozitie]), m);
        }
    }
}

HashTable readMealsFromFile(const char* numeFisier){
    FILE* file = fopen(numeFisier, "r");
    if(file){
        HashTable HT = initHT(5);
        while(!feof(file)){
            Meal m = readMealFromFile(file);
            inserareHT(HT, m);
        }
        fclose(file);
        return HT;
    }
}

// AFISARI

void afisareMeal(Meal m){
    switch(m.MealType){
        case 0: puts("Meal type is Breakfast. "); break;
        case 1: puts("Meal type is Lunch. "); break;
        case 2: puts("Meal type is Dinner. "); break;
        case 3: puts("Meal type is Treat. "); break;
        case 4: puts("There was an error while getting mealType. "); break;
    }
    printf("The meal is called %s and has %d calories.\n", m.MealName, m.calories);
}

void afisareListaMeals(Nod* cap){
    while (cap!=NULL){
        afisareMeal(cap->info);
        cap=cap->next;
    }
}

void afisareHT(HashTable HT){
    for(int i=0; i<HT.size; i++){
        afisareListaMeals(HT.vector[i]);
    }
}

int main(){
    HashTable MealPlanner = readMealsFromFile("meals.txt");
    afisareHT(MealPlanner);
    return 0;
}
