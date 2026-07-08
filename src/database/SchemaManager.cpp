#include <iostream>
#include <vector>

#include "vault/database/SchemaManager.h"
#include "vault/database/Database.h"
#include "vault/utils/FileUtils.h"

namespace fs = std::filesystem;
namespace vault::database
{
    SchemaManager::SchemaManager(Database& database)
        : m_database(database)
    {
    }

    bool SchemaManager::initialize()
    {
        if (executeMigrationsFromDirectory("../migrations"))
        {
            std::cout << "Schema initialized successfully.\n";
            return true;
        }
        else
        {
            std::cerr << "Failed to initialize schema.\n";
            return false;
        }
    }

    bool SchemaManager::executeMigration(const std::filesystem::path& path)
    {
        std::cout << "Executing migration: " << path << '\n';
        std::string sql = utils::readFile(path);
        return m_database.execute(sql);
    }

    bool SchemaManager::executeMigrationsFromDirectory(const std::filesystem::path& path)
    {
        std::vector<std::filesystem::path> sqlFiles;

        try {
            // Check if directory exists to avoid crashes
            if (!fs::exists(path) || !fs::is_directory(path)) {
                std::cerr << "Directory does not exist: " << path << std::endl;
                return false;
            }

            // Iterate through the directory
            for (const auto& entry : fs::directory_iterator(path)) {
                // Check if it is a regular file and has a .sql extension
                if (entry.is_regular_file() && entry.path().extension() == ".sql") {
                    sqlFiles.push_back(entry.path().string());
                }
            }

            // Sort files alphabetically by name
            std::sort(sqlFiles.begin(), sqlFiles.end());

            // Execute each migration sequentially
            for (const auto& file : sqlFiles)
            {
                if (!executeMigration(file))
                {
                    return false;
                }
            }
            return true;

        } catch (const fs::filesystem_error& e) {
            std::cerr << "Filesystem error: " << e.what() << std::endl;
        } catch (const std::exception& e) {
            std::cerr << "General error: " << e.what() << std::endl;
        }
        return false;
    }
}