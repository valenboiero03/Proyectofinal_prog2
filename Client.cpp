#include "Client.h"
#include <iostream>
using namespace std;

Client::Client() {
    client_n = 0;
    nombre = "";
    apellido = "";
    tipo = ' ';
    anio = 0;
    estado = false;
    balance = 0;
}

Client::Client(long c_n, string n, string s, string t, int y, bool stat, float b) {
    client_n = c_n;
    nombre = n;
    apellido = s;
    tipo = t;
    anio = y;
    estado =stat;
    balance = b;
}


void Client::set_true() {
    estado = true;
}

void Client::set_false() {
    estado = false;
}

void Client::set_balance(float b) {balance=b;}
long Client::getClientN() {return client_n;}
string Client::getNombre() {return nombre;}
string Client::getApellido() {return apellido;}
string Client::getTipo() {return tipo;}
int Client::getAnio() {return anio;}
bool Client::getEstado() {return estado;}
float Client::getBalance() {return balance;}

