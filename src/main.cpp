#include <iostream>

#include "vault/database/Database.h"

int main()
{
    vault::Database database;

    if (!database.connect("data/vault.db"))
    {
        std::cout << "Failed to connect.\n";
        return 1;
    }

    std::cout << "Connected successfully.\n";

    return 0;
}