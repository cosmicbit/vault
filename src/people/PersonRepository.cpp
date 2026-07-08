#include <sqlite3.h>
#include "vault/people/PersonRepository.h"
#include "vault/database/Database.h"
#include <iostream>

namespace vault::people
{
    
    void PersonRepository::createPerson(Person& person)
    {
        sqlite3* db = m_database.connection();
        sqlite3_stmt* stmt = nullptr;
        constexpr char sql[] = "INSERT INTO people (uuid, name, relationship) VALUES (?, ?, ?);";
        int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
        if (rc != SQLITE_OK) {
            throw std::runtime_error("Failed to prepare statement: " + std::string(sqlite3_errmsg(db)));
        }

        rc = sqlite3_bind_text(stmt, 1, person.uuid.c_str(), -1, SQLITE_TRANSIENT);
        if (rc != SQLITE_OK) {
            throw std::runtime_error("Failed to bind statement: " + std::string(sqlite3_errmsg(db)));
        }

        rc = sqlite3_bind_text(stmt, 2, person.name.c_str(), -1, SQLITE_TRANSIENT);
        if (rc != SQLITE_OK) {
            throw std::runtime_error("Failed to bind statement: " + std::string(sqlite3_errmsg(db)));
        }
        
        rc = sqlite3_bind_text(stmt, 3, person.relationship.c_str(), -1, SQLITE_TRANSIENT);
        if (rc != SQLITE_OK) {
            throw std::runtime_error("Failed to bind statement: " + std::string(sqlite3_errmsg(db)));
        }

        rc = sqlite3_step(stmt);
        if (rc != SQLITE_DONE) {
            sqlite3_finalize(stmt);
            throw std::runtime_error("Failed to execute statement: " + std::string(sqlite3_errmsg(db)));
        }

        person.id = static_cast<int>(sqlite3_last_insert_rowid(db));
        sqlite3_finalize(stmt);
    }
}