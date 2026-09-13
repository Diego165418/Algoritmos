#include <iostream>
#include <vector>
#include <chrono>
#include <random>

using namespace std;
using namespace std::chrono;

// Función de Insertion Sort para las sub-listas
void insertionSort(vector<int>& A, int p, int r) {
    for (int i = p + 1; i <= r; i++) {
        int key = A[i];
        int j = i - 1;
        while (j >= p && A[j] > key) {
            A[j + 1] = A[j];
            j = j - 1;
        }
        A[j + 1] = key;
    }
}

// Función Merge estándar
void merge(vector<int>& A, int p, int q, int r) {
    int n1 = q - p + 1;
    int n2 = r - q;
    vector<int> L(n1), R(n2);

    for (int i = 0; i < n1; i++) L[i] = A[p + i];
    for (int j = 0; j < n2; j++) R[j] = A[q + 1 + j];

    int i = 0, j = 0, k = p;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            A[k] = L[i];
            i++;
        } else {
            A[k] = R[j];
            j++;
        }
        k++;
    }
    while (i < n1) {
        A[k] = L[i];
        i++;
        k++;
    }
    while (j < n2) {
        A[k] = R[j];
        j++;
        k++;
    }
}

// Algoritmo Híbrido Merge Sort + Insertion Sort
void mergeSortHibrido(vector<int>& A, int p, int r, int k) {
    // Si el tamaño de la sublista es menor o igual a k, usa Insertion Sort
    if (r - p + 1 <= k) {
        insertionSort(A, p, r);
    } else if (p < r) {
        int q = p + (r - p) / 2;
        mergeSortHibrido(A, p, q, k);
        mergeSortHibrido(A, q + 1, r, k);
        merge(A, p, q, r);
    }
}

int main() {
    int n = 1000000;
    vector<int> datosOriginales(n);
    
    // Generación de 1,000,000 de elementos aleatorios
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(1, 1000000);
    
    for(int i = 0; i < n; i++) {
        datosOriginales[i] = dis(gen);
    }

    // Valores de k a probar. k=1 se comporta igual que merge sort estándar.
    vector<int> valores_k = {1, 2, 4, 8, 16, 32, 64, 128, 256, 512};

    cout << "Tiempos de ejecucion para n = " << n << ":\n\n";

    for(int k : valores_k) {
        // Se crea una copia del arreglo para asegurar una medición justa
        vector<int> datosPrueba = datosOriginales;

        auto inicio = high_resolution_clock::now();
        
        mergeSortHibrido(datosPrueba, 0, n - 1, k);
        
        auto fin = high_resolution_clock::now();
        auto duracion = duration_cast<milliseconds>(fin - inicio);

        cout << "k = " << k << " -> Tiempo: " << duracion.count() << " ms" << endl;
    }

    return 0;
}