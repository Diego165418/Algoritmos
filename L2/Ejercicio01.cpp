#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Planeta {
    string nombre;
    bool controlado;
    int prioridad;
};

// Función genérica de intercambio proporcionada en el ejercicio
template <typename T>
void intercambiar(T* a, T* b) {
    T temp = *a;
    *a = *b;
    *b = temp;
}

// Función de ordenamiento usando Selection Sort con criterio de dos niveles
void ordenarPlanetas(vector<Planeta>& planetas) {
    int n = planetas.size();
    
    for (int i = 0; i < n - 1; i++) {
        int mejorIdx = i;
        
        for (int j = i + 1; j < n; j++) {
            // Criterio 1: Los planetas no controlados (false) van primero.
            if (planetas[j].controlado == false && planetas[mejorIdx].controlado == true) {
                mejorIdx = j;
            } 
            // Criterio 2: Si tienen el mismo estado de control, se ordena por mayor prioridad.
            else if (planetas[j].controlado == planetas[mejorIdx].controlado) {
                if (planetas[j].prioridad > planetas[mejorIdx].prioridad) {
                    mejorIdx = j;
                }
            }
        }
        
        // Intercambiar si se encontró un elemento con mayor precedencia
        if (mejorIdx != i) {
            intercambiar(&planetas[i], &planetas[mejorIdx]);
        }
    }
}

int main() {
    vector<Planeta> planetas = {
        {"Hoth", false, 3}, 
        {"Tatooine", true, 7}, 
        {"Endor", false, 9}, 
        {"Naboo", true, 5}
    };
    
    ordenarPlanetas(planetas);
    
    for (const auto& p : planetas) {
        cout << p.nombre << "(" << p.prioridad << ", " 
            << (p.controlado ? "Controlado" : "No Controlado") << ")" << endl;
    }
    // Salida esperada: Endor(9), Hoth(3), Tatooine(7), Naboo(5)
    
    return 0;
}