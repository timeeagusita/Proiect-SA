#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void merge(int l[],int start,int mij,int final){
    int *temp = malloc((final - start + 1) * sizeof(int)); // lista temporara
    int i=start; // startul primei jumatati
    int j=mij+1; // startul a doua jumatate
    int k=0; // index pt temp

    while(i<=mij && j<=final){
        if(l[i]<l[j]){ // se compara elementele si se pun in temp
            temp[k++]=l[i++];
        }
        else{
            temp[k++]=l[j++];
        }
    }

    while(i<=mij){ // se pun in temp elementele ramase din prima jumatate
        temp[k++]=l[i++];
    }
    while(j<=final){ // se pun in temp elementele ramase din a doua jumatate
        temp[k++]=l[j++];
    }

    for(i=start,k=0;i<=final;i++,k++){ // pun toate elementele in lista originala
        l[i]=temp[k];
    }
    free(temp);    
}
void mergeSort(int l[],int start,int final){
    if(start<final){
        int mij=(start+final)/2; // impart lista in 2

        mergeSort(l,start,mij); // sortez prima jumatate
        mergeSort(l,mij+1,final); // sortez a doua jumatate

        merge(l,start,mij,final); // se combina cele 2 parti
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
        printf("... (%d elemente total)\n", n);
    }
}

double timpExecutie(void (*sort)(int[], int,int), int v[], int n) {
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

    printf("\n-- Liste cu %d elemente --\n", n);

    ListaRandom(v,n);
    printf(" Liste cu elemente random: %.10f sec\n", timpExecutie(mergeSort,v,n)); // timpul pt lista


    ListaSortata(v,n);
    printf("Liste cu elemente sortate: %.10f sec\n",timpExecutie(mergeSort,v,n));

    
    ListaInversSortata(v,n);
    printf("Liste cu elemente invers sortate: %.10f sec\n", timpExecutie(mergeSort,v,n));

   
    ListaAproapeSortata(v,n);
    printf("Liste cu elemente aproape sortate: %.10f sec\n",timpExecutie(mergeSort,v,n));

    
    ListaPlata(v,n);
     printf("Liste cu elemente plate: %.10f sec\n", timpExecutie(mergeSort,v,n));

    free(v);
}

int main(){
    int dimensiuni[]={10,20,50,100,5000,10000,500000,1000000};
    printf("Merge Sort\n");
    for(int i=0;i<7;i++){
        TesteListe(dimensiuni[i]);
    }
    return 0;
}
