#pragma once

namespace vault
{
    class Database;

    class SchemaManager
    {
    public:
        explicit SchemaManager(Database& database);

        bool initialize();

    private:
        Database& m_database;
    };
}