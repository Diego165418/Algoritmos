// Implementar un Fenwick Tree para manejar consultas de suma en un rango.
// Para manejar consultas de suma en un rango $[L, R]$ con un Fenwick Tree (indexado desde 1 hasta n), se calcula la suma acumulada hasta el extremo derecho y se le resta la suma acumulada justo antes del extremo izquierdo:   $$\text{rangeSum}(L, R) = \text{prefixSum}(R) - \text{prefixSum}(L - 1)$$
#include <iostream>
#include <vector>

using namespace std;

class FenwickTree {
private:
    int n;
    vector<long long> A; // Arreglo original (indexado en 1)
    vector<long long> F; // Árbol de Fenwick (indexado en 1)

    // Obtiene el bit encendido más a la derecha: LSB(i)
    int lsb(int i) const {
        return i & (-i);
    }

public:
    // Inicializa un Fenwick Tree vacío de tamaño n (índices 1..n)
    FenwickTree(int n) : n(n), A(n + 1, 0), F(n + 1, 0) {}

    // Construye el Fenwick Tree a partir de un vector 0-indexado
    FenwickTree(const vector<long long>& datos) : FenwickTree(datos.size()) {
        for (int i = 0; i < n; i++) {
            add(i + 1, datos[i]);
        }
    }

    // Suma 'delta' a la posición i y propaga el cambio hacia adelante
    void add(int i, long long delta) {
        A[i] += delta;
        while (i <= n) {
            F[i] += delta;
            i += lsb(i);
        }
    }

    // Reemplaza A[i] por 'nuevoValor' propagando únicamente la diferencia
    void update(int i, long long nuevoValor) {
        long long delta = nuevoValor - A[i];
        add(i, delta);
    }

    // Devuelve la suma acumulada del rango [1, i]
    long long prefixSum(int i) const {
        long long suma = 0;
        while (i > 0) {
            suma += F[i];
            i -= lsb(i);
        }
        return suma;
    }

    // Devuelve la suma en el rango inclusivo [l, r] (1 <= l <= r <= n)
    long long rangeSum(int l, int r) const {
        return prefixSum(r) - prefixSum(l - 1);
    }
};

int main() {
    vector<long long> datos = {7, 10, 11, 2, 10, 7, 20, 30, 5};
    FenwickTree ft(datos);

    // Suma desde la posición 2 hasta la 5 (10 + 11 + 2 + 10 = 33)
    cout << "Suma [2, 5]: " << ft.rangeSum(2, 5) << "\n";

    // Reemplaza la posición 3 (11) por 15
    ft.update(3, 15);
    cout << "Suma [2, 5] tras update(3, 15): " << ft.rangeSum(2, 5) << "\n";

    // Suma desde el inicio [1, 4]: prefixSum(0) devuelve 0 automáticamente
    cout << "Suma [1, 4]: " << ft.rangeSum(1, 4) << "\n";

    return 0;
}
/*
// Asume arreglos indexados desde 1 hasta N:
// A[1..N] -> arreglo original de valores
// F[1..N] -> árbol de Fenwick

FUNCION LSB(i)
    RETORNAR i & (-i)
FIN FUNCION

// Suma 'delta' a la posición i y propaga el cambio hacia adelante
PROCEDIMIENTO ADD(F, N, i, delta)
    MIENTRAS i <= N HACER
        F[i] <- F[i] + delta
        i <- i + LSB(i)
    FIN MIENTRAS
FIN PROCEDIMIENTO

// Construye el Fenwick Tree a partir de un arreglo A[1..N]
FUNCION CONSTRUIR(A, N)
    CREAR F[1..N] inicializado en 0
    PARA i <- 1 HASTA N HACER
        ADD(F, N, i, A[i])
    FIN PARA
    RETORNAR F
FIN FUNCION

// Reemplaza A[i] por 'nuevoValor' propagando la diferencia
PROCEDIMIENTO UPDATE(A, F, N, i, nuevoValor)
    delta <- nuevoValor - A[i]
    A[i] <- nuevoValor
    ADD(F, N, i, delta)
FIN PROCEDIMIENTO

// Devuelve la suma acumulada del rango [1, i]
FUNCION PREFIX_SUM(F, i)
    suma <- 0
    MIENTRAS i > 0 HACER
        suma <- suma + F[i]
        i <- i - LSB(i)
    FIN MIENTRAS
    RETORNAR suma
FIN FUNCION

// Devuelve la suma en el rango inclusivo [L, R] (1 <= L <= R <= N)
FUNCION RANGE_SUM(F, L, R)
    RETORNAR PREFIX_SUM(F, R) - PREFIX_SUM(F, L - 1)
FIN FUNCION
*/