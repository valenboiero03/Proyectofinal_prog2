#include "Transaction.h"
#include <iostream>
using namespace std;

Transaction::Transaction() {
    transaction_n = 0;
    cantidad = 0;
    t_tipo = "";
    dia =0;
    mes= 0;
    anio = 0;
    client_n = 0;
}

Transaction::Transaction(long tn, float q, string t, int d, int m, int y, long cn) {
    transaction_n = tn;
    cantidad = q;
    t_tipo = t;
    dia =d;
    mes = m;
    anio = y;
    client_n= cn;
}

long Transaction::get_Transaction_n() {return transaction_n;}
long Transaction::get_Cantidad() {return cantidad;}
string Transaction::get_T_tipo() {return t_tipo;}
int Transaction::get_Dia() {return dia;}
int Transaction::get_Mes() {return mes;}
int Transaction::get_Anio() {return anio;}
long Transaction::get_Client_n() {return client_n;}



