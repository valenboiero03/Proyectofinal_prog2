
#ifndef TPFINAL_BANCO_H
#define TPFINAL_BANCO_H
#pragma once
#include "vector"
#include "Client.h"
#include "Transaction.h"
using namespace std;

class Banco {

private:
    vector<Client> clients;
    vector<Transaction> transactions;

public:

    //constructor
    Banco();


    void add_client(Client c);

    void add_transaction(Transaction t);

    long available_client_id();

    long available_transaction_id();

    void set_client_estado_to_true(long id);

    void set_client_estado_to_false(long id);

    void leer_clients_txt();

    void escribirClient();

    void leer_transaction_txt();

    void escribirTransaction();

    Client client_from_id(long id);

    //clients vector
    vector<Client> get_clients();

    //transactions vector
    vector<Transaction> get_transactions();

    //deposit vector
    vector<Transaction> get_deposits();

    // extraction vector
    vector<Transaction> get_extractions();

    //extraccion
    void extract(long id, float amount);

    //deposit
    void deposit(long id, float amount);

};


#endif //TPFINAL_BANCO_H
