#include <stdio.h>
#include <time.h>
#include <stdlib.h>

void bubbleSort(int l[],int n){
    for(int i=0;i<n-1;i++){ // merg pana la penultimul element
        for(int j=0;j<n-i-1;j++){ // se compara elementele ce sunt unu langa altul
            if(l[j]>l[j+1]){ 
                int temp=l[j];
                l[j]=l[j+1];
                l[j+1]=temp;
            }
        }
    }
}

// functie pentru liste cu elemente aleatoare:
void ListaRandom(int l[], int n){
    for(int i=0;i<n;i++){
        l[i]=rand() % n;  // rand=functie care da numere aleatorii, de la 0 la n
    }
}

// functie pentru liste cu elemente sortate:
void ListaSortata(int l[],int n){
    for(int i=0;i<n;i++){
        l[i]=i;
    }
}

//functie pentru liste cu elemente invers sortate:
void ListaInversSortata(int l[],int n){
    for(int i=0;i<n;i++){
        l[i]=n-i;
    }
}

// functie pentru liste aproape sortate:
void ListaAproapeSortata(int l[],int n){
    ListaSortata(l,n);
    for(int i=0;i<n-1;i+=15){ // schimba vecinii din 15 in 15
        int temp=l[i];
        l[i]=l[i+1];
        l[i+1]=temp;
    } 

}
//functie pentru lista plata:
void ListaPlata(int l[],int n){
    for(int i=0;i<n;i++){
        l[i]=rand()%5; // face random doar cu 5 elemente
    }
}

// Afisare lista
void Afisare(int l[], int n) {
    int repetari = 1000;
    if(n <= 100000) {
        for(int i = 0; i < n; i++) printf("%d ", l[i]);
        printf("\n");
    } else {
        for(int i = 0; i < repetari; i++) printf("%d ", l[i]);
        printf("%d elemente total\n", n);
    }
}

double timpExecutie(void (*sort)(int[], int), int v[], int n) {
    clock_t start = clock();
    sort(v, n);
    clock_t end = clock();
    return (double)(end - start)/CLOCKS_PER_SEC;
}

void TesteListe(int n){
    int *v = malloc(n * sizeof(int));
    int repetari;
    if(n<=100) repetari=10000;
    else repetari=1;

    double total;

    printf("\n-- Liste cu %d elemente--\n", n);

        ListaRandom(v,n);
    printf(" Liste cu elemente random: %.10f sec\n", timpExecutie(bubbleSort,v,n)); // timpul pt lista


    ListaSortata(v,n);
    printf("Liste cu elemente sortate: %.10f sec\n",timpExecutie(bubbleSort,v,n));

    
    ListaInversSortata(v,n);
    printf("Liste cu elemente invers sortate: %.10f sec\n", timpExecutie(bubbleSort,v,n));

   
    ListaAproapeSortata(v,n);
    printf("Liste cu elemente aproape sortate: %.10f sec\n",timpExecutie(bubbleSort,v,n));

    
    ListaPlata(v,n);
     printf("Liste cu elemente plate: %.10f sec\n", timpExecutie(bubbleSort,v,n));

    free(v);
}

int main(){
    int dimensiuni[]={10,20,50,100,5000,10000,1000000};
    printf("Bubble Sort\n");
    for(int i=0;i<7;i++){
        TesteListe(dimensiuni[i]);
    }
    return 0;
}
