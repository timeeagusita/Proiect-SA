#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void quickSort(int l[], int start,int final){
    if(start>=final) return;

    int pivot=l[final]; // pivotul e ultimul element
    int i=start; // i= indicele unde va merge pivotul

    for(int j=start;j<final;j++){
        if(l[j]<pivot){
            int temp=l[i]; // elementele mai mici decat pivot se muta inainte
            l[i]=l[j];
            l[j]=temp;
            i++;
        }
    }
    int temp=l[i];
    l[i]=l[final];
    l[final]=temp; // pivotul se pune pe pozitia corecta

    quickSort(l,start,i-1); // se sorteaza partea din stanga pivotului
    quickSort(l,i+1,final); // se sorteaza partea din dreapta pivotului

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
    if(n <= 1000) {
        for(int i = 0; i < n; i++){
           printf("%d ", l[i]);
        }
        printf("\n");
    } 
}

double timpExecutie(void (*sort)(int[], int, int), int v[], int n) {
    clock_t start = clock();
    sort(v,0,n-1);
    clock_t end = clock();
    return (double)(end - start)/CLOCKS_PER_SEC;
}

void TesteListe(int n){
    int *v = malloc(n * sizeof(int));
    int repetari;
    if(n<=100) repetari=10000;
    else repetari=1;

    double total;

    printf("Quick Sort\n");
    printf("\n--- Liste cu %d elemente---\n", n);

    ListaRandom(v,n);
    printf(" Liste cu elemente random: %.10f sec\n", timpExecutie(quickSort,v,n)); // timpul pt lista


    ListaSortata(v,n);
    printf("Liste cu elemente sortate: %.10f sec\n",timpExecutie(quickSort,v,n));

    
    ListaInversSortata(v,n);
    printf("Liste cu elemente invers sortate: %.10f sec\n", timpExecutie(quickSort,v,n));

   
    ListaAproapeSortata(v,n);
    printf("Liste cu elemente aproape sortate: %.10f sec\n",timpExecutie(quickSort,v,n));

    
    ListaPlata(v,n);
    printf("Liste cu elemente plate: %.10f sec\n", timpExecutie(quickSort,v,n));

    free(v);
}

int main(){
    srand(time(NULL));
    int dimensiuni[]={10,20,50,100,5000,10000,500000,1000000};
    for(int i=0;i<7;i++){
        TesteListe(dimensiuni[i]);
    }
    return 0;
}
