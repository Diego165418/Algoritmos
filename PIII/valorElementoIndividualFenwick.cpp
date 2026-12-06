/* Determinar el valor de un elemento individual del arreglo original utilizando un Fenwick Tree
Para recuperar el valor de un elemento individual $A[i]$ utilizando únicamente el Fenwick Tree $F$ (sin almacenar el arreglo original $A$), basta con calcular la consulta de rango $[i, i]$ restando dos sumas de prefijo consecutivas:   $$A[i] = \text{prefixSum}(i) - \text{prefixSum}(i - 1)$$Como $\text{prefixSum}(i) = A[1] + \dots + A[i-1] + A[i]$ y $\text{prefixSum}(i - 1) = A[1] + \dots + A[i-1]$, al restarlos se cancelan todos los términos anteriores y queda únicamente $A[i]$. */
#include <iostream>
#include <vector>

using namespace std;

int lsb(int i) {
    return i & (-i);
}

void add(vector<int>& F, int i, int delta) {
    int n = (int)F.size() - 1;
    while (i <= n) {
        F[i] += delta;
        i += lsb(i);
    }
}

int prefixSum(const vector<int>& F, int k) {
    int suma = 0;
    while (k > 0) {
        suma += F[k];
        k -= lsb(k);
    }
    return suma;
}

// Método 1: recupera A[i] como la suma del rango [i, i] en O(log N)
int obtenerElemento(const vector<int>& F, int i) {
    return prefixSum(F, i) - prefixSum(F, i - 1);
}

// Método 2 (optimizado): resta solo los sub-bloques internos de F[i]
int obtenerElementoOptimizado(const vector<int>& F, int i) {
    int valor = F[i];
    int z = i - lsb(i); // Ancestro común donde ambos caminos coinciden
    int y = i - 1;
    while (y != z) {
        valor -= F[y];
        y -= lsb(y);
    }
    return valor;
}

int main() {
    vector<int> A = {0, 7, 10, 11, 2, 10, 7, 20, 30, 5};
    int n = (int)A.size() - 1;
    vector<int> F(n + 1, 0);

    for (int i = 1; i <= n; i++) {
        add(F, i, A[i]);
    }

    int idx = 6;
    cout << "A[" << idx << "] (directo): " << obtenerElemento(F, idx) << "\n";            // 7
    cout << "A[" << idx << "] (optimizado): " << obtenerElementoOptimizado(F, idx) << "\n"; // 7

    return 0;
}

/* // F[1..N] -> Fenwick Tree previamente construido (indexado desde 1)
// i       -> posición del elemento que se desea recuperar (1 <= i <= N)

FUNCION LSB(i)
    RETORNAR i & (-i)
FIN FUNCION

FUNCION PREFIX_SUM(F, k)
    suma <- 0
    MIENTRAS k > 0 HACER
        suma <- suma + F[k]
        k <- k - LSB(k)
    FIN MIENTRAS
    RETORNAR suma
FIN FUNCION

// Método 1 (directo): diferencia de prefijos
FUNCION OBTENER_ELEMENTO(F, i)
    RETORNAR PREFIX_SUM(F, i) - PREFIX_SUM(F, i - 1)
FIN FUNCION */