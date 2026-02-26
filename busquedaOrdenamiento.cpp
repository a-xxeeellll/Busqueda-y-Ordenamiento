#include <iostream>
#include <chrono>
#include <vector>
#include <algorithm>
#include <random>
using namespace std;

#include "search.h"
#include "sort.h"
#include "view.h"

template <typename F>
double medir_ms(F accion)
{
    auto inicio = chrono::high_resolution_clock::now();
    accion();
    auto fin = chrono::high_resolution_clock::now();

    chrono::duration<double, milli> duracion = fin - inicio;
    return duracion.count();
}

// Generar arreglo
vector<int> generarArreglo(int n, bool repetidos)
{
    vector<int> datos(n);
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(1, n * 10);

    if (repetidos)
    {
        for (int i = 0; i < n; i++)
            datos[i] = dis(gen);
    }
    else
    {
        for (int i = 0; i < n; i++)
            datos[i] = i + 1;

        shuffle(datos.begin(), datos.end(), gen);
    }

    return datos;
}

int main()
{
    int opcion;
    int metodo;
    int n;
    bool repetidos;

    cout << "Ingrese tamaño base N: ";
    cin >> n;

    cout << "¿Permitir repetidos? (1=Si, 0=No): ";
    cin >> repetidos;

    vector<int> datos = generarArreglo(n, repetidos);

    do
    {
        mostrarMenu();
        cin >> opcion;

        switch (opcion)
        {
        case 1:
        {
            int valor = pedirValor();
            int posicion = -1;

            double tiempo = medir_ms([&]() {
                posicion = busquedaSecuencial(datos.data(), n, valor);
                });

            if (posicion != -1)
                cout << "Encontrado en posicion: " << posicion << endl;
            else
                cout << "No encontrado.\n";

            cout << "Tiempo: " << tiempo << " ms\n";
            break;
        }

        case 2:
        {
            double tiempoOrden = medir_ms([&]() {
                ordenarBurbuja(datos.data(), n);
                });

            int valor = pedirValor();
            int posicion = -1;

            double tiempoBusqueda = medir_ms([&]() {
                posicion = busquedaBinaria(datos.data(), n, valor);
                });

            cout << "Tiempo ordenamiento: " << tiempoOrden << " ms\n";
            cout << "Tiempo busqueda binaria: " << tiempoBusqueda << " ms\n";
            break;
        }

        case 3:
        {
            metodo = mostrarMenuOrdenamiento();

            int comparaciones = 0;
            int intercambios = 0;
            double tiempo = 0;

            if (metodo == 1)
                tiempo = medir_ms([&]() { ordenarBurbuja(datos.data(), n); });

            else if (metodo == 2)
                tiempo = medir_ms([&]() { ordenarSeleccion(datos.data(), n); });

            else if (metodo == 3)
                tiempo = medir_ms([&]() { ordenarInsercion(datos.data(), n); });

            else if (metodo == 4)
                tiempo = medir_ms([&]() { quickSort(datos.data(), 0, n - 1, comparaciones, intercambios); });

            else if (metodo == 5)
                tiempo = medir_ms([&]() { mergeSort(datos.data(), 0, n - 1, comparaciones); });

            cout << "Tiempo ordenamiento: " << tiempo << " ms\n";
            break;
        }

        case 4:
            cout << "Saliendo...\n";
            break;

        default:
            cout << "Opcion invalida.\n";
        }

    } while (opcion != 4);

    return 0;
}