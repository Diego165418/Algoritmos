#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Ingrediente {
    string nombre;
    int peso;       // en libras, por ejemplo
    string dueno;
};

// Función auxiliar de intercambio 
template <typename T>
void intercambiar(T* a, T* b) {
    T temp = *a;
    *a = *b;
    *b = temp;
}

// Ordenamiento usando Bubble Sort con bandera
void ordenarMochila(vector<Ingrediente>& ingredientes) {
    int n = ingredientes.size();
    bool huboIntercambio;

    for (int i = 0; i < n - 1; i++) {
        huboIntercambio = false; // Se reinicia la bandera en cada pasada principal
        
        // El límite n - i - 1 evita comparar los elementos finales que ya están en su lugar
        for (int j = 0; j < n - i - 1; j++) {
            if (ingredientes[j].peso > ingredientes[j + 1].peso) {
                intercambiar(&ingredientes[j], &ingredientes[j + 1]);
                huboIntercambio = true; // Se levanta la bandera si ocurre al menos un cambio
            }
        }
        
        // Si se recorrió todo el arreglo sin hacer cambios, ya está ordenado
        if (!huboIntercambio) {
            break; 
        }
    }
}

int main() {
    vector<Ingrediente> ingredientes = {
        {"lembas", 1, "Sam"}, 
        {"espada", 5, "Frodo"}, 
        {"cuerda", 3, "Sam"}, 
        {"capa", 2, "Pippin"}
    };
    
    ordenarMochila(ingredientes);
    
    for (size_t i = 0; i < ingredientes.size(); i++) {
        cout << ingredientes[i].nombre << "(" << ingredientes[i].peso << ")";
        if (i < ingredientes.size() - 1) cout << ", ";
    }
    cout << endl;
    // Salida esperada: lembas(1), capa(2), cuerda(3), espada(5)
    
    return 0;
}