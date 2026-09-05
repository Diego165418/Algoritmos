#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Proyecto {
    string sector;
    string nombre;
    int nivelSecreto; // más alto = más clasificado
};

// Función auxiliar para insertar el último elemento en el subarreglo ya ordenado
void insertar(vector<Proyecto>& proyectos, int n) {
    Proyecto ultimo = proyectos[n - 1];
    int j = n - 2;

    // Desplazar elementos hacia la derecha si tienen una prioridad MENOR
    // Se usa "<" estricto para mantener la estabilidad del algoritmo
    while (j >= 0 && proyectos[j].nivelSecreto < ultimo.nivelSecreto) {
        proyectos[j + 1] = proyectos[j];
        j--;
    }
    
    // Colocar el elemento en su posición correcta
    proyectos[j + 1] = ultimo;
}

// Algoritmo principal de ordenamiento recursivo
void insertionSortRecursivo(vector<Proyecto>& proyectos, int n) {
    // Caso base: un arreglo de 1 o 0 elementos ya está ordenado
    if (n <= 1) {
        return;
    }

    // Ordenar recursivamente los primeros n - 1 elementos
    insertionSortRecursivo(proyectos, n - 1);

    // Insertar el n-ésimo elemento en su posición correspondiente
    insertar(proyectos, n);
}

// Función envoltorio requerida por el ejercicio
void ordenarProyectos(vector<Proyecto>& proyectos) {
    insertionSortRecursivo(proyectos, proyectos.size());
}

int main() {
    vector<Proyecto> proyectos = {
        {"Anomalous Materials", "Resonance Cascade", 10}, 
        {"Sector C", "Test Chamber 12", 4}, 
        {"Lambda Complex", "Xen Portal", 9}, 
        {"Sector A", "Tram System", 1}
    };
    
    ordenarProyectos(proyectos);
    
    // Imprimir los resultados
    for (size_t i = 0; i < proyectos.size(); i++) {
        cout << proyectos[i].nombre << "(" << proyectos[i].nivelSecreto << ")";
        if (i < proyectos.size() - 1) cout << ", ";
    }
    cout << endl;
    
    return 0;
}