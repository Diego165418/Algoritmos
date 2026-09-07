#include <iostream>
#include <vector>

using namespace std;

struct Pedido
{
    string contenido;
    double valor;
    bool pago;
};

//directamente con memoria
template <typename T>
void intercambioMemo(T& a, T& b){
    T temp = a;
    a = b;
    b = temp;
}

//por puntero
template <typename T>
void intercambioPuntero(T* a, T* b){
    T temp = *a;
    *a = *b;
    *b = temp;
}
//que los pedidos pagados esten antes que los pedidos no pgados, y que dentro de cada grupo salga por mayor valor
void  prioridadPedidoPagoValor(vector<Pedido>& s){
    for (int i = 0; i < s.size(); i++)
    {
        int maxId = i;
        for (int j = i+1; j < s.size(); j++)
        {
            if(s[maxId].pago == false && s[j].pago == true){
                maxId = j;
            }
            else if(s[maxId].pago == s[j].pago){
                if(s[j].valor > s[maxId].valor){
                    maxId = j;
                }
            }
        }
        if(maxId != i){
            intercambioPuntero(&s[i], &s[maxId]);
        }
    }
}

void proridadPedidoValor(vector<Pedido>& s){//prioridad por valor
    for (int i = 0; i < s.size(); i++)
    {
        int maxId = i;
        for (int j = i+1; j < s.size(); j++)
        {
            if(s[maxId].valor < s[j].valor){
                maxId = j;
            }
        }
        intercambioMemo(s[i], s[maxId]);
    }
} 

void mostrarVector(vector<Pedido>& s){
    for (int i = 0; i < s.size(); i++)    {
        cout << "\nPedido " << i+1 <<": \n";
        cout << "Contenido: "<< s[i].contenido<<" \n";
        cout << "Valor: "<< s[i].valor<<" \n";
        cout << "Pago: "<< (s[i].pago ? "Realizado" : "Pendiente") <<" \n";
    }
    
};

void pobladoVector(vector<Pedido>& s){
int tipoPago;

    for (int i= 0; i < s.size(); i++){
        cout << "Inserte Pedido " << i+1 <<": \n";
        cout << "Inserte Contenido : ";
        //cin >> s[i].contenido;
        getline(cin >> ws, s[i].contenido);
        cout << "Inserte Valor : ";
        cin >> s[i].valor;

        do {
            cout << "Inserte pago : (1: Si 0:No)): ";
            cin >> tipoPago;
        } while(tipoPago != 0 && tipoPago != 1); 
        
        s[i].pago = tipoPago;
    }
};

void datosUsuario( int& n){
    cout << "Ingrese cantidad de envio: ";
    cin >> n;
};

int main(){

vector<Pedido> s;
int n;

datosUsuario(n);
s.resize(n);

pobladoVector(s);
cout << "\n --------------Pedido tal se ingreso: --------------";
mostrarVector(s);

proridadPedidoValor(s);
cout << "\n --------------Pedido reordenado con respecto al valor: --------------";
mostrarVector(s);

prioridadPedidoPagoValor(s);
cout << "\n --------------Pedido reordenado con respecto al valor: --------------";
mostrarVector(s);
return 0;
}