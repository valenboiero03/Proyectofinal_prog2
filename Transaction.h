
#ifndef TPFINAL_TRANSACTION_H
#define TPFINAL_TRANSACTION_H
#pragma once
#include <string>
using namespace std;

class Transaction {
protected:

    long transaction_n;
    float cantidad;
    string t_tipo;
    int dia;
    int mes;
    int anio;
    long client_n;
    string t_cambio;

public:

    Transaction();
    Transaction(long tn, float q, string t, int d, int m, int y, long cn);
    long get_Transaction_n();
    long get_Cantidad();
    string get_T_tipo();
    int get_Dia();
    int get_Mes();
    int get_Anio();
    long get_Client_n();


};


#endif //TPFINAL_TRANSACTION_H
