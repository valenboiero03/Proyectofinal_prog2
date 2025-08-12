
#ifndef TPFINAL_CLIENT_H
#define TPFINAL_CLIENT_H
#pragma once
#include <string>
using namespace std;

class Client {

protected:
    long client_n;
    std::string nombre;
    std::string apellido;
    std::string tipo;
    int anio;
    bool estado;
    float balance;


public:
    void set_true();

    void set_false();

    //constructor
    Client();
    //destructor
    Client(long c_n, std::string n, std::string s, std::string t, int y, bool stat, float b);

    void printClient();

    void set_balance(float b);

    long getClientN();
    string getNombre();
    string getApellido();
    string getTipo();
    int getAnio();
    bool getEstado();
    float getBalance();


};

#endif //TPFINAL_CLIENT_H
