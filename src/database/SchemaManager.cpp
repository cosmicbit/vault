#include "vault/database/SchemaManager.h"
#include "vault/database/Database.h"

namespace vault
{
    SchemaManager::SchemaManager(Database& database)
        : m_database(database)
    {
    }

    bool SchemaManager::initialize()
    {
        return true;
    }
}