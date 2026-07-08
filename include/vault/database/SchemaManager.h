#pragma once

#include <filesystem>

namespace vault::database
{
    class Database;

    class SchemaManager
    {
    public:
        explicit SchemaManager(Database& database);

        bool initialize();

    private:
        Database& m_database;
        bool executeMigration(const std::filesystem::path& path);
        bool executeMigrationsFromDirectory(const std::filesystem::path& path);
    };
}