#include <iostream>
#include <string>

using namespace std;

bool esPalindromo(const string& s, int izq, int der) {
    if (izq >= der) {
        return true;
    }

    if (s[izq] != s[der]) {
        return false;
    }

    return esPalindromo(s, izq + 1, der - 1);
}

int main() {
    string s1 = "reconocer";
    string s2 = "algoritmo";
    string s3 = "anona";
    string s4 = "perro";

    cout << boolalpha;
    cout << s1 << " -> " << esPalindromo(s1, 0, s1.length() - 1) << endl; // true
    cout << s2 << " -> " << esPalindromo(s2, 0, s2.length() - 1) << endl; // false
    cout << s3 << " -> " << esPalindromo(s3, 0, s3.length() - 1) << endl; // false
    cout << s4 << " -> " << esPalindromo(s4, 0, s4.length() - 1) << endl; // false


    return 0;
}