#include "vault/database/Database.h"

namespace vault
{
    bool Database::connect(const std::string& databasePath)
    {
        (void)databasePath;

        m_connected = true;
        return true;
    }

    void Database::disconnect()
    {
        m_connected = false;
    }
}
