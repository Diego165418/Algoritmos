#include <iostream>
#include <vector>

using namespace std;

void invertir(vector<int>& v) {
    if (v.empty()) return; 

    int* izq = &v[0];
    int* der = &v[v.size() - 1];

    while (izq < der) {
        int temp = *izq;
        *izq = *der;
        *der = temp;

        izq++;
        der--;
    }
}

int main() {
    vector<int> miVector = {1, 2, 3, 4, 5};
    
    invertir(miVector);
    
    for (int num : miVector) {
        cout << num << " ";
    }
    cout << "\n";
    
    return 0;
}