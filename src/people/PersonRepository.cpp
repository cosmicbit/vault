#include "vault/people/PersonRepository.h"
#include "vault/database/Database.h"
#include "vault/database/Statement.h"
#include <iostream>

namespace vault::people
{    
    void PersonRepository::createPerson(Person& person)
    {
        sqlite3* db = m_database.connection();
        constexpr std::string_view sql =
    "INSERT INTO People (uuid, name, relationship) VALUES (?, ?, ?);";        
    auto stmt = m_database.prepareStatement(sql);
        stmt.bindText(1, person.uuid);
        stmt.bindText(2, person.name);
        stmt.bindText(3, person.relationship);
        stmt.step();
        person.id = m_database.lastInsertRowId();
    }
}