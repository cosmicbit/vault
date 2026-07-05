#include <iostream>
#include "vault/database/Database.h"

namespace vault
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

    void Database::disconnect()
    {
        if (m_db != nullptr)
        {
            sqlite3_close(m_db);
            m_db = nullptr;
        }
    }
}