#pragma once

#include <sqlite3.h>
#include <string>

namespace vault
{
    class Database
    {
    public:
        Database() = default;
        ~Database();

        bool connect(const std::string& databasePath);
        bool execute(const std::string& sql);
        void disconnect();

    private:
        sqlite3* m_db = nullptr;
    };
}