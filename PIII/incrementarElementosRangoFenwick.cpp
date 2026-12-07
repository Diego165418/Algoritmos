/* Incrementar todos los elementos en un rango [l, r] en un valor x .
Para incrementar todos los elementos en un rango $[l, r]$ en un valor $x$ en $\mathcal{O}(\log n)$ (en lugar de recorrer el rango uno por uno en $\mathcal{O}((r - l) \log n)$), el Fenwick Tree no almacena directamente los valores de $A$, sino su arreglo de diferencias $D$.   Idea clave (arreglo de diferencias)En lugar de guardar $A[i]$, el Fenwick Tree guarda $D[i] = A[i] - A[i - 1]$ (con $A[0] = 0$). De esta forma, el valor actual de cualquier elemento $A[i]$ es simplemente la suma de prefijo hasta $i$:$$A[i] = \sum_{j=1}^{i} D[j] = \text{prefixSum}(F, i)$$Para sumar $x$ a todo el rango $[l, r]$, bastan dos llamadas a add:add(l, +x): suma $x$ a partir de la posición $l$ (afecta a todos los índices $\ge l$).add(r + 1, -x) (si $r + 1 \le n$): cancela ese $+x$ justo después de $r$ (para todos los índices $> r$, el $+x$ y el $-x$ se anulan entre sí). */

#include <iostream>
#include <vector>

using namespace std;

int lsb(int i) {
    return i & (-i);
}

// Operación base del Fenwick Tree en O(log n)
void add(vector<long long>& F, int i, long long delta) {
    int n = (int)F.size() - 1; // Índices válidos: 1..n
    while (i <= n) {
        F[i] += delta;
        i += lsb(i);
    }
}

// Incrementa todos los elementos en [l, r] en un valor x en O(log n)
void incrementarRango(vector<long long>& F, int l, int r, long long x) {
    int n = (int)F.size() - 1;
    add(F, l, x);
    if (r + 1 <= n) {
        add(F, r + 1, -x);
    }
}

// Consulta el valor actualizado de A[i] mediante suma de prefijo en O(log n)
long long consultarElemento(const vector<long long>& F, int i) {
    long long suma = 0;
    while (i > 0) {
        suma += F[i];
        i -= lsb(i);
    }
    return suma;
}

int main() {
    // Arreglo original 1-indexado (la posición 0 no se utiliza)
    vector<long long> A = {0, 7, 10, 11, 2, 10};
    int n = (int)A.size() - 1;
    vector<long long> F(n + 1, 0);

    // Inicializar F con el arreglo de diferencias D[i] = A[i] - A[i - 1]
    for (int i = 1; i <= n; i++) {
        add(F, i, A[i] - A[i - 1]);
    }

    // Incrementar el rango [2, 4] en +5
    incrementarRango(F, 2, 4, 5);

    cout << "Arreglo tras incrementar [2, 4] en +5:\n";
    for (int i = 1; i <= n; i++) {
        cout << "A[" << i << "] = " << consultarElemento(F, i) << "\n";
    }
    // Salida esperada: 7, 15, 16, 7, 10

    return 0;
}

/* 
// F[1..N] -> Fenwick Tree construido sobre el arreglo de diferencias D[1..N]

FUNCION LSB(i)
    RETORNAR i & (-i)
FIN FUNCION

PROCEDIMIENTO ADD(F, N, i, delta)
    MIENTRAS i <= N HACER
        F[i] <- F[i] + delta
        i <- i + LSB(i)
    FIN MIENTRAS
FIN PROCEDIMIENTO

// Construye el Fenwick Tree de diferencias a partir de un arreglo A[1..N]
FUNCION CONSTRUIR_DIFERENCIAS(A, N)
    CREAR F[1..N] inicializado en 0
    ADD(F, N, 1, A[1])
    PARA i <- 2 HASTA N HACER
        ADD(F, N, i, A[i] - A[i - 1])
    FIN PARA
    RETORNAR F
FIN FUNCION

// Incrementa todos los elementos en el rango inclusivo [l, r] en un valor x
PROCEDIMIENTO INCREMENTAR_RANGO(F, N, l, r, x)
    ADD(F, N, l, x)
    SI r + 1 <= N ENTONCES
        ADD(F, N, r + 1, -x)
    FIN SI
FIN PROCEDIMIENTO

// Obtiene el valor actual de A[i] tras las actualizaciones de rango
FUNCION CONSULTAR_ELEMENTO(F, i)
    suma <- 0
    MIENTRAS i > 0 HACER
        suma <- suma + F[i]
        i <- i - LSB(i)
    FIN MIENTRAS
    RETORNAR suma
FIN FUNCION */