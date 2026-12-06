// Actualizar un elemento específico en un arreglo utilizando un Fenwick Tree.
// Para actualizar un elemento específico $A[i]$ con un nuevo valor en un Fenwick Tree, se calcula primero la diferencia entre el valor nuevo y el anterior ($\text{delta} = \text{nuevoValor} - A[i]$), se guarda el nuevo valor en el arreglo original $A[i]$ y se propaga únicamente ese delta hacia adelante en el árbol $F$ sumando LSB(i) en cada salto.  
#include <iostream>
#include <vector>

using namespace std;

int lsb(int i) {
    return i & (-i);
}

// Propaga 'delta' desde el índice i hacia adelante en O(log N)
void add(vector<int>& F, int i, int delta) {
    int n = (int)F.size() - 1; // Índices válidos: 1..n
    while (i <= n) {
        F[i] += delta;
        i += lsb(i);
    }
}

// Reemplaza el elemento en la posición i (1-indexada) por 'nuevoValor'
void update(vector<int>& A, vector<int>& F, int i, int nuevoValor) {
    int delta = nuevoValor - A[i];
    A[i] = nuevoValor;
    add(F, i, delta);
}

// Función auxiliar para verificar el resultado con una suma acumulada [1, i]
int prefixSum(const vector<int>& F, int i) {
    int suma = 0;
    while (i > 0) {
        suma += F[i];
        i -= lsb(i);
    }
    return suma;
}

int main() {
    // Arreglo 1-indexado (la posición 0 no se utiliza)
    vector<int> A = {0, 7, 10, 11, 2, 10, 7, 20, 30, 5};
    int n = (int)A.size() - 1;
    vector<int> F(n + 1, 0);

    // Construcción inicial del Fenwick Tree
    for (int i = 1; i <= n; i++) {
        add(F, i, A[i]);
    }

    cout << "Antes -> A[3] = " << A[3]
         << ", Suma [1, 5] = " << prefixSum(F, 5) << "\n"; // 40

    // Actualizar A[3] de 11 a 15 (delta = +4; afecta F[3], F[4] y F[8])
    update(A, F, 3, 15);

    cout << "Despues -> A[3] = " << A[3]
         << ", Suma [1, 5] = " << prefixSum(F, 5) << "\n"; // 44

    return 0;
}

/*
// A[1..N] -> arreglo original (indexado desde 1)
// F[1..N] -> Fenwick Tree previamente construido (indexado desde 1)

FUNCION LSB(i)
    RETORNAR i & (-i)
FIN FUNCION

// Propaga el cambio 'delta' en todas las posiciones de F que cubren al índice i
PROCEDIMIENTO ADD(F, N, i, delta)
    MIENTRAS i <= N HACER
        F[i] <- F[i] + delta
        i <- i + LSB(i)
    FIN MIENTRAS
FIN PROCEDIMIENTO

// Actualiza A[i] con 'nuevoValor' y mantiene consistente el Fenwick Tree
PROCEDIMIENTO UPDATE(A, F, N, i, nuevoValor)
    delta <- nuevoValor - A[i]
    A[i] <- nuevoValor
    ADD(F, N, i, delta)
FIN PROCEDIMIENTO
*/