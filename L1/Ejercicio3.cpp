#include <iostream>

using namespace std;

struct Nodo {
    int valor;
    Nodo* siguiente;
};

int contarNodos(Nodo* cabeza) {
    if (cabeza == nullptr) {
        return 0;
    }
    
    return 1 + contarNodos(cabeza->siguiente);
}

int main() {
    Nodo* n3 = new Nodo{3, nullptr};
    Nodo* n2 = new Nodo{2, n3};
    Nodo* n1 = new Nodo{1, n2};

    cout << "Nodos en la lista: " << contarNodos(n1) << endl;     // Salida: 3
    cout << "Nodos en lista vacia: " << contarNodos(nullptr) << endl; // Salida: 0

    delete n1;
    delete n2;
    delete n3;

    return 0;
}