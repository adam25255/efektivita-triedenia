#include <stdio.h>
#include <stdlib.h>
#include<conio.h>
#include<stdbool.h>
//bubble sort funkcie
void swap(int *xp, int *yp);
void bubbleSort(int *a, int n);
//quicksort funkcie
int partition(int *a, int l, int r);
void quicksort(int *a, int l, int r);

int main(void)
{
    int*pole;
    int n, i, temp, pom;
    int porovnanie=0;


    printf("Zadajte pocet cisel \n");
    scanf("%d", &n);
    pom = -1*n;
    pole = (int*)malloc(n*sizeof(int));
    if(pole == NULL)
    {
        printf("Nedostatok pamate malloc.\n");
        exit(1);
    }
    printf("Zadajte cisla\n");
    for( i = 0; i < n; i++)
    {
        scanf("%d", &pole[i]);

    }
    printf("Pole: \n");
    for(int i = 0; i < n; i++)
    {
        printf("%d ", pole[i]);
    }
    printf("\n");
//porovnavanie dvojic
    for(int i = 0; i < n-1; i++)
    {
        if (pole[i]<=pole[i+1])
            porovnanie++;
        else
            porovnanie--;
        //printf("porovnanie %d \n", porovnanie);
    }


//ak je porovnanie pocet prvkov -1 tak je usporiadane, bubble sort
//ak je to iste cislo v absoluej hodnote tak je naopak
//ak ne kladne lebo yaporne je ciatocne usporiafdane yostupne vyostupne

//usporiadane a ciastocne usporiadane pole
    if (porovnanie>(n/3))
    {
        printf("Pouzity bubblesort: \n");
        bubbleSort(pole,n);
    }

//usporiadane a ciastocne usporiadane pole ZAPORNE
    if (porovnanie<(-1*(n/3)))
    {
        printf("Pouzity bubblesort reverz: \n");
        //otocenie
        for(int i = 0; i < (n/2); i++)
        {
            temp=pole[i];
            pole[i]=pole[n-1-i];
            pole[n-1-i]=temp;

        }

        bubbleSort(pole,n);
    }

     if (porovnanie>=(-1*(n/3))&&porovnanie<=(n/3))
    {
        printf("Pouzity quicksort: \n");
        quicksort(pole,0,n-1);

    }

    printf("Usporiadane pole: \n");
    for(int i = 0; i < n; i++)
    {
        printf("%d ", pole[i]);
    }
    getch();
}

void swap(int *xp, int *yp)
{
    int temp = *xp;
    *xp = *yp;
    *yp = temp;
}

void bubbleSort(int a[], int n)
{


    bool sorted = false; // vylepsenie, ked
    //prejdeme pole bez jedinej vymeny, tak je
    //zotriedene a dalej uz netriedime
    int last = n-1;
    for (int i = 0; (i < last) && !sorted; i++)
    {
        sorted = true;
        for (int j=last; j > i; j--)
            if (a[j-1] > a[j])
            {
                swap(&a[j],&a[j-1]);
                sorted = false; // signal exchange
            }
    }
}

int partition(int *a, int l, int r)
{
    int i = l-1, j = r;
    int v = a[r];
    for (;;)
    {
        while (a[++i]< v) ;
        while (v<a[--j])
            if (j == l)
                break;
        if (i >= j)
            break;
        swap(&a[i], &a[j]);
    }
    swap(&a[i], &a[r]);
    return i;
}

void quicksort(int *a, int l, int r)
{
    if (r <= l)
        return;

    int i = partition(a, l, r);
    quicksort(a, l, i-1);
    quicksort(a, i+1, r);
}

