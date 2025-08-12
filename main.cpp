#include "utils.h"
#include <iostream>
#include "Client.h"
#include "Transaction.h"
#include "Banco.h"
#include <ctime>
#include <cctype>
#include <string>
using namespace std;

bool check_saldo_extraccion(int id, float cant, vector<Client> clients){
    if (clients[id - 1].getBalance() - cant < 0){
        return false;
    } else{
        return true;
    }
}

bool check_cuenta_anios(int cl_anio, int actual_anio){
    if (actual_anio - cl_anio >= 3){
        return true;
    } else{
        return false;
    }
}

bool check_exis_client_id(int id, vector<Client> clients){
    for (auto c: clients){
        if (c.getClientN() == id){
            return true;
        }
    }
    return false;
}

bool check_exis_transaction_client_id(int id, vector<Transaction> transactions){
    for (auto t: transactions){
        if (t.get_Client_n() == id){
            return true;
        }
    }
    return false;
}

bool check_dia(int d){
    if (d <= 31 && d > 0){
        return true;
    } else{
        return false;
    }
}

bool check_mes(int m){
    if (m <= 12 && m > 0){
        return true;
    } else{
        return false;
    }
}

bool check_anio(int y, int actual_anio){
    if (y <= actual_anio && y > 0){
        return true;
    } else{
        return false;
    }
}

bool check_transaction_tipo(const string& t){
    if (t == "E" || t == "D" || t == "e" || t == "d"){
        return true;
    } else{
        return false;
    }
}

bool check_bool(int num){
    if (num == 0 || num == 1){
        return true;
    } else{
        return false;
    }
}


bool check_positivo(float num){
    if (num > 0){
        return true;
    } else{
        return false;
    }
}

bool check_cuenta_tipo(const string& str){
    if (str == "plata" || str == "oro" || str == "black"){
        return true;
    } else{
        return false;
    }
}

bool check_alpha(const string& str){
    for (auto c: str) {
        if (isalpha(c)){
            continue;
        }else{
            return false;
        }
    }
    return true;
}

//FUNCION DE CASOS

void to_lower_case(string& str){
    for (auto& c: str) {
        c = tolower(c);
    }
}
void to_upper_case(string& str){
    for (auto& c: str) {
        c = toupper(c);
    }
}

//FUNCIONES IMPRESION

void imprimir_clients(Client c){
    cout<<"\n";
    cout<<"Numero de cliente: "<<c.getClientN()<<"\n";
    cout<<"Nombre: "<<c.getNombre()<<"\n";
    cout<<"Apellido: "<<c.getApellido()<<"\n";
    cout<<"Tipo: "<<c.getTipo()<<"\n";
    cout<<"Anio: "<<c.getAnio()<<"\n";
    cout<<"Estado: "<<c.getEstado()<<"\n";
    cout<<"Balance: "<<c.getBalance()<<"\n";
    cout<<"\n";
}

void imprimir_transactions(Transaction t){
    cout<<"\n";
    cout<<"Numer de transaccion: "<<t.get_Transaction_n()<<"\n";
    cout<<"Monto: "<<t.get_Cantidad()<<"\n";
    cout<<"Tipo de transaccion: "<<t.get_T_tipo()<<"\n";
    cout<<"Dia: "<<t.get_Dia()<<"\n";
    cout<<"Mes: "<<t.get_Mes()<<"\n";
    cout<<"Anio: "<<t.get_Anio()<<"\n";
    cout<<"Numero de cliente: "<<t.get_Client_n()<<"\n";
    cout<<"\n";

}

int main() {
    utils::clearScreen();

    time_t theTime = time(NULL);
    struct tm *aTime = localtime(&theTime);

    int mes = aTime->tm_mon + 1;
    int anio = aTime->tm_year + 1900;

    Banco b1;
    b1.leer_clients_txt();
    b1.leer_transaction_txt();


    int opcion = 1;

    while (opcion != 0) {
        cout << "Elegi una opcion: \n";
        cout << "1) Agregar Cliente\n" << "2) Realizar Transaccion\n" << "3) Listar todos los clientes\n"<< "4) Buscar un cliente\n" <<
                  "5) Buscar transaccion por cliente\n" << "6) Informes de extraccion\n" << "7) Informes de depositos\n"
                  << "8) Cambiar estado de un cliente\n" << "0) Salir del programa\n";
        cin >> opcion;
        utils::clearScreen();


        if (opcion == 1) {//Agregar cliente

            long client_n;
            string nombre;
            string apellido;
            string tipo;
            int c_anio;
            bool estado;

            client_n = b1.available_client_id();

            while (true) {
                try {
                    cout << "Ingrese nombre del cliente: ";
                    cin >> nombre;
                    if (!check_alpha(nombre)) {
                        throw (nombre);
                    } else {
                        break;
                    }
                } catch (string &e) {
                    cout << "Dato Invalido\n\n";
                }
            }

            while (true) {
                try {
                    cout << "Ingrese apellido del cliente: ";
                    cin >> apellido;
                    if (!check_alpha(apellido)) {
                        throw (apellido);
                    } else {
                        break;
                    }
                } catch (string &e) {
                    cout << "Dato Invalido\n\n";
                }
            }

            while (true) {
                try {
                    cout << "Ingrese anio de la cuenta: ";
                    cin >> c_anio;
                    if (!check_positivo(c_anio)) {
                        throw (c_anio);
                    } else {
                        break;
                    }
                } catch (int &e) {
                    cout << "Dato Invalido, anio no puede ser negativo\n\n";
                }
            }

            while (true) {
                try {
                    cout << "Ingrese tipo de cuenta(plata, oro, black): ";
                    cin >> tipo;
                    if (!check_cuenta_tipo(tipo)) {
                        throw (tipo);
                    } else {

                        if (tipo == "black") {
                            if (!check_cuenta_anios(c_anio, anio)) {
                                cout << "Dato Invalido, cuenta black necesita tener al menos 3 anios para ser black\n\n";
                            } else {
                                break;
                            }
                        } else {
                            break;
                        }

                    }
                } catch (string &e) {
                    cout << "Dato Invalido, lo ingresado no forma parte de las opciones\n\n";
                }
            }

            while (true) {
                try {
                    cout << "Ingrese estado(0: inactivo 1:activo) ";
                    cin >> estado;
                    if (!check_bool(estado)) {
                        throw (estado);
                    } else {
                        break;
                    }
                } catch (bool &e) {
                    cout << "Dato Invalido, debe ingresar  0 o 1\n\n";
                }
            }


            to_lower_case(tipo);

            Client c(client_n, nombre, apellido, tipo, c_anio, estado, 0);

            b1.add_client(c);

            utils::clearScreen();

            cout << "Cliente Agregado\n\n";

        } else if (opcion == 2) {//Realizar transaccion

            long transaction_number;
            float cantidad;
            string t_tipo;
            int t_dia;
            int t_mes;
            int t_anio;
            int client_n;

            transaction_number = b1.available_transaction_id();

            while (true) {
                try {
                    cout << "Ingrese cantidad\n";
                    cin >> cantidad;
                    if (!check_positivo(cantidad)) {
                        throw (cantidad);
                    } else {
                        break;
                    }
                } catch (float &e) {
                    cout << "Dato Invalido, lo ingresado debe ser positivo\n\n";
                }
            }

            while (true) {
                try {
                    cout << "Ingrese tipo de transaccion(E o D)\n";
                    cin >> t_tipo;
                    if (!check_transaction_tipo(t_tipo)) {
                        throw (t_tipo);
                    } else {
                        break;
                    }
                } catch (string &e) {
                    cout << "Dato Invalido, las opciones deben ser  E(extracion) or D(deposito)\n\n";
                }
            }

            while (true) {
                try {
                    cout << "Ingrese dia\n";
                    cin >> t_dia;
                    if (!check_dia(t_dia)) {
                        throw (t_dia);
                    } else {
                        break;
                    }
                } catch (int &e) {
                    cout << "Dato Invalido, dia no puede ser mas grande de 31 o mas chico que 1\n\n";
                }
            }


            while (true) {
                try {
                    cout << "Ingrese mes\n";
                    cin >> t_mes;
                    if (!check_mes(t_mes)) {
                        throw (t_mes);
                    } else {
                        break;
                    }
                } catch (int &e) {
                    cout << "Dato Invalido, mes no puede ser mas grande de 12 o mas chico 1\n\n";
                }
            }

            while (true) {
                try {
                    cout << "Ingrese anio\n";
                    cin >> t_anio;
                    if (!check_anio(t_anio, anio)) {
                        throw (t_anio);
                    } else {
                        break;
                    }
                } catch (int &e) {
                    cout << "Dato Invalido, anio no puede ser mas grande que el anio que transcurre y mas chico que 1\n\n";
                }
            }

            while (true) {
                try {
                    cout << "Ingrese numero de cliente\n";
                    cin >> client_n;
                    if (!check_exis_client_id(client_n, b1.get_clients())) {
                        throw (client_n);
                    } else {
                        break;
                    }
                } catch (int &e) {
                    cout << "Dato Invalido, el cliente no existe\n\n";
                }
            }

            to_upper_case(t_tipo);

            if (t_tipo == "D") {
                b1.deposit(client_n, cantidad);
                Transaction t(transaction_number, cantidad, t_tipo, t_dia, t_mes, t_anio, client_n);
                b1.add_transaction(t);
                utils::clearScreen();
                cout << "Transaccion Agregada\n\n";

            } else {

                if (!check_saldo_extraccion(client_n, cantidad, b1.get_clients())) {
                    cout << "No se puede realizar la transaccion, el cliente no tiene suficiente dinero\n\n";
                    continue;

                } else {

                    b1.extract(client_n, cantidad);
                    Transaction t(transaction_number, cantidad, t_tipo, t_dia, t_mes, t_anio, client_n);
                    b1.add_transaction(t);
                    utils::clearScreen();
                    cout << "Transaccion Agregada\n\n";

                }

            }


        } else if (opcion == 3) {//Listar clientes

            vector<Client> clients2 = b1.get_clients();
            for (Client c: clients2) {
                imprimir_clients(c);
            }


        } else if (opcion == 4) {//Buscar cliente

            vector<Client> clients2 = b1.get_clients();

            long c_id;
            cout << "Ingrese el id del cliente:\n";
            cin >> c_id;
            cout << "\n";

            if (!check_exis_client_id(c_id, clients2)) {

                cout << "El cliente no existe\n\n";

            } else {

                for (Client c: clients2) {
                    if (c.getClientN() == c_id) {
                        imprimir_clients(c);
                    }
                }
            }


        } else if (opcion == 5) {//Buscar transaccion por cliente
            vector<Transaction> transactions2 = b1.get_transactions();

            long c_id;
            cout << "Ingrese el id del cliente:\n";
            cin >> c_id;
            cout << "\n";

            if (!check_exis_transaction_client_id(c_id, transactions2)) {

                cout << "El cliente o no existe, o no a realizado ninguna transaccion\n\n";

            } else
                for (Transaction t: transactions2) {

                    if (t.get_Client_n() == c_id) {
                        imprimir_transactions(t);
                    }
                }


        } else if (opcion == 6) {//Informe extraccion


            vector<Transaction> extractions = b1.get_extractions();

            int extraction_info_opcion;
            cout << "Que periodo desea ver:\n";
            cout << "1) Total\n" << "2) Ultimos anio\n" << "3) Ultimos 6 meses\n";
            cin >> extraction_info_opcion;

            if (extraction_info_opcion == 1) {//total

                for (const Transaction &e: extractions) {
                    imprimir_transactions(e);
                }

            } else if (extraction_info_opcion == 2) {//ultimo anio

                int last_anio = anio - 1;

                for (Transaction e: extractions) {
                    if (e.get_Anio() == anio) {
                        imprimir_transactions(e);
                    }
                }

            } else if (extraction_info_opcion == 3) {//ultimos 6 meses

                if (mes > 6) {
                    int seis_meses = mes - 6;

                    for (Transaction e: extractions) {
                        if (e.get_Mes() > seis_meses && e.get_Mes() < mes && e.get_Anio() == anio) {
                            imprimir_transactions(e);
                        }
                    }

                } else {//mes < 6

                    int seis_meses = mes + 6;

                    for (Transaction e: extractions) {

                        if (e.get_Mes() >= seis_meses && e.get_Anio() == anio - 1) {

                            imprimir_transactions(e);

                        } else if (e.get_Mes() < mes && e.get_Anio() == anio) {

                            imprimir_transactions(e);

                        }
                    }
                }
            } else {
                cout << "ERROR: INGRESE NUEVAMENTE UNA OPCION";
                cin >> extraction_info_opcion;
            }


        } else if (opcion == 7) {//Informe deposito

            vector<Transaction> deposits = b1.get_deposits();
            int deposit_info_opcion;

            while (true) {

                cout << "Que periodo desea ver:\n";
                cout << "1) Total\n" << "2) Ultimos anio\n" << "3) Ultimos 6 meses\n";
                cin >> deposit_info_opcion;

                if (deposit_info_opcion == 1) {//total

                    for (const Transaction &d: deposits) {
                        imprimir_transactions(d);
                    }
                    break;

                } else if (deposit_info_opcion == 2) {//ult anio

                    int last_anio = anio - 1;

                    for (Transaction d: deposits) {
                        if (d.get_Anio() == anio) {
                            imprimir_transactions(d);
                        }
                    }

                    break;

                } else if (deposit_info_opcion == 3) {//6 mes

                    if (mes > 6) {
                        int seis_meses = mes - 6;

                        for (Transaction d: deposits) {
                            if (d.get_Mes() > seis_meses && d.get_Mes() < mes && d.get_Anio() == anio) {
                                imprimir_transactions(d);
                            }
                        }

                    } else {

                        int seis_meses = mes + 6;

                        for (Transaction d: deposits) {

                            if (d.get_Mes() > seis_meses && d.get_Anio() == anio - 1) {

                                imprimir_transactions(d);

                            } else if (d.get_Mes() < mes && d.get_Anio() == anio) {

                                imprimir_transactions(d);

                            }
                        }
                    }
                    break;

                } else {
                    cout << "ERROR: INGRESE NUEVAMENTE UNA OPCION\n\n";
                }
            }


        } else if (opcion == 8) {

            int estado_opcion;

            while (true) {
                cout << "0)Dar de Baja\n" << "1)Dar de Alta\n";
                cin >> estado_opcion;

                if (estado_opcion == 0) {

                    long id;
                    cout << "Enter Client ID: ";
                    cin >> id;
                    b1.set_client_estado_to_false(id);
                    utils::clearScreen();
                    cout << "Cliente dado de baja exitosamente\n\n";
                    break;

                } else if (estado_opcion == 1) {

                    long id;
                    cout << "Ingresa ID cliente: ";
                    cin >> id;
                    b1.set_client_estado_to_true(id);
                    utils::clearScreen();
                    cout << "Cliente dado de alta exitosamente\n\n";
                    break;

                } else {
                    cout << "ERROR: INGRESE NUEVAMENTE UNA OPCION\n\n";
                }
            }


        } else if (opcion == 0) {//Terminar programa
            b1.escribirClient();
            b1.escribirTransaction();
            cout << "Hasta luego\n";

        } else {
            cout << "ERROR: INGRESE NUEVAMENTE UNA OPCION\n\n";
        }
    }

    b1.escribirClient();
    b1.escribirTransaction();
    return 0;
}