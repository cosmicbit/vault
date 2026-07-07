#include <iostream>

#include "vault/database/Database.h"
#include "vault/database/SchemaManager.h"

int main()
{
    vault::Database database;

    if (!database.connect("../data/vault.db"))
    {
        std::cout << "Failed to connect.\n";
        return 1;
    }

    std::cout << "Connected successfully.\n";

    vault::SchemaManager schemaManager(database);
    if (!schemaManager.initialize())
    {
        std::cout << "Failed to initialize schema.\n"; 
    }

    database.disconnect();
    return 0;
}