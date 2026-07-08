#include <iostream>
#include "vault/database/Database.h"

namespace vault::database
{
    Database::~Database()
    {
        disconnect();
    }

    bool Database::connect(const std::string& databasePath)
    {
        if (sqlite3_open(databasePath.c_str(), &m_db) != SQLITE_OK)
        {
            std::cerr << "SQLite Error: " << sqlite3_errmsg(m_db) << '\n';
            disconnect();
            return false;
        }

        return true;
    }

    bool Database::execute(const std::string& sql)
    {
        if (m_db == nullptr)
        {
            std::cerr << "Database is not connected.\n";
            return false;
        }
        char* errorMessage = nullptr;
        if (sqlite3_exec(m_db, sql.c_str(), nullptr, nullptr, &errorMessage) != SQLITE_OK)
        {
            std::cerr << "SQLite Error: " << errorMessage << '\n';
            sqlite3_free(errorMessage);
            return false;
        }

        return true;
    }

    void Database::disconnect()
    {
        if (m_db != nullptr)
        {
            sqlite3_close(m_db);
            m_db = nullptr;
        }
    }
}