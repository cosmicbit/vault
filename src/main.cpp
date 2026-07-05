#include <iostream>

#include "vault/database/Database.h"

int main()
{
    vault::Database database;
    
    if (database.connect("data/vault.db")){
        std::cout << "Database connected.\n";
    }

    database.disconnect();

    return 0;
}
