// // Calcular la suma de los primeros k elementos de un arreglo usando un FenwickTree.
// Calcular la suma de los primeros $k$ elementos de un arreglo (es decir, el prefijo $[1, k]$) es la consulta fundamental del Fenwick Tree. Se resuelve empezando en el índice k, acumulando F[k] y saltando hacia atrás restando el bit encendido más a la derecha (k -= LSB(k)) hasta llegar a 0

#include <iostream>
#include <vector>

using namespace std;

int lsb(int i) {
    return i & (-i);
}

// Función auxiliar para construir el árbol
void add(vector<int>& F, int i, int delta) {
    int n = (int)F.size() - 1;
    while (i <= n) {
        F[i] += delta;
        i += lsb(i);
    }
}

// Calcula la suma de los primeros k elementos (rango [1, k]) en O(log k)
int sumaPrimerosK(const vector<int>& F, int k) {
    int suma = 0;
    while (k > 0) {
        suma += F[k];
        k -= lsb(k);
    }
    return suma;
}

int main() {
    // Arreglo 1-indexado (la posición 0 no se utiliza)
    vector<int> A = {0, 7, 10, 11, 2, 10, 7, 20, 30, 5};
    int n = (int)A.size() - 1;
    vector<int> F(n + 1, 0);

    // Construcción del Fenwick Tree
    for (int i = 1; i <= n; i++) {
        add(F, i, A[i]);
    }

    int k = 7;
    cout << "Suma de los primeros " << k << " elementos: "
         << sumaPrimerosK(F, k) << "\n"; // 67

    return 0;
}

/*
// F[1..N] -> Fenwick Tree previamente construido (indexado desde 1)
// k       -> cantidad de primeros elementos a sumar (0 <= k <= N)

FUNCION LSB(i)
    RETORNAR i & (-i)
FIN FUNCION

// Devuelve la suma de los primeros k elementos: A[1] + A[2] + ... + A[k]
FUNCION SUMA_PRIMEROS_K(F, k)
    suma <- 0
    MIENTRAS k > 0 HACER
        suma <- suma + F[k]
        k <- k - LSB(k)
    FIN MIENTRAS
    RETORNAR suma
FIN FUNCION
*/