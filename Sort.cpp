#include "sort.h"

// Burbuja: O(n^2)
void ordenarBurbuja(int arreglo[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - 1 - i; j++)
        {
            if (arreglo[j] > arreglo[j + 1])
            {
                int temp = arreglo[j];
                arreglo[j] = arreglo[j + 1];
                arreglo[j + 1] = temp;
            }
        }
    }
}

// Selección: O(n^2)
void ordenarSeleccion(int arreglo[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        int minIdx = i;
        for (int j = i + 1; j < n; j++)
        {
            if (arreglo[j] < arreglo[minIdx])
                minIdx = j;
        }

        int temp = arreglo[i];
        arreglo[i] = arreglo[minIdx];
        arreglo[minIdx] = temp;
    }
}

// Inserción: O(n^2) (mejor caso O(n))
void ordenarInsercion(int arreglo[], int n)
{
    for (int i = 1; i < n; i++)
    {
        int clave = arreglo[i];
        int j = i - 1;

        while (j >= 0 && arreglo[j] > clave)
        {
            arreglo[j + 1] = arreglo[j];
            j--;
        }
        arreglo[j + 1] = clave;
    }
}

// QuickSort: promedio O(n log n), peor O(n^2)
void quickSort(int arreglo[], int izquierda, int derecha, int& comparaciones, int& intercambios)
{
    int i = izquierda;
    int j = derecha;
    int pivote = arreglo[(izquierda + derecha) / 2];

    while (i <= j)
    {
        while (arreglo[i] < pivote)
        {
            i++;
            comparaciones++;
        }

        while (arreglo[j] > pivote)
        {
            j--;
            comparaciones++;
        }

        if (i <= j)
        {
            int temp = arreglo[i];
            arreglo[i] = arreglo[j];
            arreglo[j] = temp;
            intercambios++;

            i++;
            j--;
        }
    }

    if (izquierda < j)
        quickSort(arreglo, izquierda, j, comparaciones, intercambios);

    if (i < derecha)
        quickSort(arreglo, i, derecha, comparaciones, intercambios);
}

// Merge (aux)
static void merge(int arreglo[], int izquierda, int medio, int derecha, int& comparaciones)
{
    int n = derecha - izquierda + 1;
    int* temp = new int[n];

    int i = izquierda;
    int j = medio + 1;
    int k = 0;

    while (i <= medio && j <= derecha)
    {
        comparaciones++;
        if (arreglo[i] <= arreglo[j])
            temp[k++] = arreglo[i++];
        else
            temp[k++] = arreglo[j++];
    }

    while (i <= medio) temp[k++] = arreglo[i++];
    while (j <= derecha) temp[k++] = arreglo[j++];

    for (int t = 0; t < n; t++)
        arreglo[izquierda + t] = temp[t];

    delete[] temp;
}

// MergeSort: O(n log n)
void mergeSort(int arreglo[], int izquierda, int derecha, int& comparaciones)
{
    if (izquierda < derecha)
    {
        int medio = (izquierda + derecha) / 2;

        mergeSort(arreglo, izquierda, medio, comparaciones);
        mergeSort(arreglo, medio + 1, derecha, comparaciones);
        merge(arreglo, izquierda, medio, derecha, comparaciones);
    }
}