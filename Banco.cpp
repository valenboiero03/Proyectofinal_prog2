#include "Banco.h"
#include <fstream>
#include "iostream"
#include "sstream"
#include "vector"
using namespace std;

Banco::Banco() {
    clients = {};
    transactions = {};
}

void Banco::add_client(Client c){
    clients.push_back(c);
}

void Banco::add_transaction(Transaction t){
    transactions.push_back(t);
}

long Banco::available_client_id() {
    return clients.size()+1;
}

long Banco::available_transaction_id() {
    return transactions.size()+1;
}

void Banco::set_client_estado_to_true(long id) {
    clients[id - 1].set_true();
}

void Banco::set_client_estado_to_false(long id) {
    clients[id - 1].set_false();
}

void Banco::escribirClient() {

    remove("C:\\Users\\zoe\\Documents\\UNIVERSIDAD\\clients.txt");
    ofstream clients_file;
    clients_file.open("C:\\Users\\zoe\\Documents\\UNIVERSIDAD\\clients.txt",  ios::app);
    clients_file << "Client ID, Nombre, Apellido, Tipo, Ano, Estado, Balance\n";
    for (Client c :clients) {
        clients_file << c.getClientN()<<","<<c.getNombre()<<","<<c.getApellido()<<","<<c.getEstado()<<","<<c.getAnio()<<","<<c.getEstado()<<","<<c.getBalance()<<"\n";
    }
    clients_file.close();
}

void Banco::leer_clients_txt() {
    vector<vector<string>> content;
    vector<string> row;
    string line, word;

    fstream file ("C:\\Users\\zoe\\Documents\\UNIVERSIDAD\\clients.txt", ios::in);
    if(file.is_open())
    {
        while(getline(file, line))
        {
            row.clear();

            stringstream str(line);

            while(getline(str, word, ','))
                row.push_back(word);
            content.push_back(row);

        }
    }
    else
        cout<<"No podes abrir el archivo"<<endl;

    for(int i=1;i<content.size();i++)
    {
        long id = stol(content[i][0]);
        string nombre = content[i][1];
        string apellido = content[i][2];
        string tipo = content[i][3];
        int year = stoi(content[i][4]);
        bool status = stoi(content[i][5]);
        float balance = stof(content[i][6]);

        Client c(id,nombre, apellido, tipo, year, status, balance);
        clients.push_back(c);

    }
}

void Banco::escribirTransaction() {

    remove("C:\\Users\\zoe\\Documents\\UNIVERSIDAD\\transactions.txt");
    ofstream transactions_file;
    transactions_file.open("C:\\Users\\zoe\\Documents\\UNIVERSIDAD\\transactions.txt",  ios::app);
    transactions_file << "Transaction id, Cantidad, Tipo, Día, Mes, Año, ID de cliente" << endl;
    for (Transaction t : transactions) {
        transactions_file << t.get_Transaction_n()<<","<<t.get_Cantidad()<<","<<t.get_T_tipo()<<","<<t.get_Dia()<<","<<t.get_Mes()<<","<<t.get_Anio()<<","<<t.get_Client_n()<<"\n";
    }
    transactions_file.close();
}

void Banco::leer_transaction_txt() {
    vector<vector<string>> content;
    vector<string> row;
    string line, word;

    fstream file ("C:\\Users\\zoe\\Documents\\UNIVERSIDAD\\transactions.txt", ios::in);
    if(file.is_open())
    {
        while(getline(file, line))
        {
            row.clear();

            stringstream str(line);

            while(getline(str, word, ','))
                row.push_back(word);
            content.push_back(row);

        }
    }
    else
        cout<<"No podes abrir el archivo"<<endl;

    for(int i=1;i<content.size();i++)
    {
        long transaction_n = stol(content[i][0]);
        long quantity = stol(content[i][1]);
        string transaction_tipo = content[i][2];
        int dia = stoi(content[i][3]);
        int mes = stoi(content[i][4]);
        int anio = stoi(content[i][5]);
        long client_n = stol(content[i][6]);

        Transaction t(transaction_n, quantity, transaction_tipo, dia, mes, anio, client_n);

        transactions.push_back(t);
    }
}

vector<Client> Banco::get_clients() {return clients;}

//trans vector
vector<Transaction> Banco::get_transactions() {return transactions;}

//deposit vector
vector<Transaction> Banco::get_deposits(){
    vector<Transaction> deposits_vector;

    for (Transaction t : transactions) {
        if (t.get_T_tipo() == "D"){
            deposits_vector.push_back(t);
        }
    }
    return deposits_vector;
}

//extraction vector
vector<Transaction> Banco::get_extractions(){
    vector<Transaction> extraction_vector;

    for (Transaction t : transactions) {
        if (t.get_T_tipo() == "E"){
            extraction_vector.push_back(t);
        }

    }
    return extraction_vector;
}


// suma el saldo después de los depósito
void Banco::deposit(long id, float amount) {
    clients[id - 1].set_balance(clients[id - 1].getBalance() + amount);
}

// resta el saldo después de la extracción
void Banco::extract(long id, float amount) {
    clients[id - 1].set_balance(clients[id - 1].getBalance() - amount);
}




