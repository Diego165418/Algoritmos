/* Incrementar todos los elementos en un rango [l, r] en un valor x .
A diferencia de incrementar un rango en un valor $x$, establecer todos los elementos de un rango $[l, r]$ a un valor constante $c$ no puede resolverse directamente con dos llamadas usando un arreglo de diferencias en un Fenwick Tree puro. La razón es que cada posición $A[i]$ dentro del rango puede tener un valor previo distinto, por lo que la diferencia a propagar ($\text{delta} = c - A[i]$) cambia para cada índice y la asignación no es una operación invertible como la suma.   Con un Fenwick Tree estándar, la solución directa consiste en recorrer el rango $[l, r]$ y aplicar la actualización puntual (update) en cada índice: */

#include <iostream>
#include <vector>

using namespace std;

int lsb(int i) {
    return i & (-i);
}

void add(vector<long long>& F, int i, long long delta) {
    int n = (int)F.size() - 1; // Índices válidos: 1..n
    while (i <= n) {
        F[i] += delta;
        i += lsb(i);
    }
}

void update(vector<long long>& A, vector<long long>& F, int i, long long nuevoValor) {
    long long delta = nuevoValor - A[i];
    if (delta != 0) {
        A[i] = nuevoValor;
        add(F, i, delta);
    }
}

// Establece todos los elementos en el rango [l, r] al valor constante c
void establecerRango(vector<long long>& A, vector<long long>& F, int l, int r, long long c) {
    for (int i = l; i <= r; i++) {
        update(A, F, i, c);
    }
}

// Funciones auxiliares para verificar el resultado
long long prefixSum(const vector<long long>& F, int i) {
    long long suma = 0;
    while (i > 0) {
        suma += F[i];
        i -= lsb(i);
    }
    return suma;
}

long long rangeSum(const vector<long long>& F, int l, int r) {
    return prefixSum(F, r) - prefixSum(F, l - 1);
}

int main() {
    // Arreglo 1-indexado (la posición 0 no se utiliza)
    vector<long long> A = {0, 7, 10, 11, 2, 10};
    int n = (int)A.size() - 1;
    vector<long long> F(n + 1, 0);

    // Construcción inicial
    for (int i = 1; i <= n; i++) {
        add(F, i, A[i]);
    }

    cout << "Suma [1, 5] antes: " << rangeSum(F, 1, 5) << "\n"; // 40

    // Establecer el rango [2, 4] al valor constante 5 -> A = [7, 5, 5, 5, 10]
    establecerRango(A, F, 2, 4, 5);

    cout << "Arreglo actualizado: ";
    for (int i = 1; i <= n; i++) {
        cout << A[i] << " ";
    }
    cout << "\nSuma [2, 4] despues: " << rangeSum(F,+ 2, 4) << "\n"; // 15
    cout << "Suma [1, 5] despues: " << rangeSum(F, 1, 5) << "\n"; // 32

    return 0;
}

/* // A[1..N] -> arreglo original (indexado desde 1)
// F[1..N] -> Fenwick Tree construido sobre A (indexado desde 1)

FUNCION LSB(i)
    RETORNAR i & (-i)
FIN FUNCION

PROCEDIMIENTO ADD(F, N, i, delta)
    MIENTRAS i <= N HACER
        F[i] <- F[i] + delta
        i <- i + LSB(i)
    FIN MIENTRAS
FIN PROCEDIMIENTO

PROCEDIMIENTO UPDATE(A, F, N, i, nuevoValor)
    delta <- nuevoValor - A[i]
    SI delta != 0 ENTONCES
        A[i] <- nuevoValor
        ADD(F, N, i, delta)
    FIN SI
FIN PROCEDIMIENTO

// Establece todos los elementos del rango inclusivo [l, r] al valor constante c
PROCEDIMIENTO ESTABLECER_RANGO(A, F, N, l, r, c)
    PARA i <- l HASTA r HACER
        UPDATE(A, F, N, i, c)
    FIN PARA
FIN PROCEDIMIENTO */