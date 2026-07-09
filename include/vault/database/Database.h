#pragma once

#include <sqlite3.h>
#include <string>

namespace vault::database
{
    class Database
    {
    public:
        Database() = default;
        ~Database();

        bool connect(const std::string& databasePath);
        bool execute(const std::string& sql);
        void disconnect();
        sqlite3* connection() const { return m_db; }
        Statement prepareStatement(std::string_view sql);
        int64_t lastInsertRowId() const;

    private:
        sqlite3* m_db = nullptr;
    };
}