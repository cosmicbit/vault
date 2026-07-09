#include "vault/database/Statement.h"
#include <stdexcept>

namespace vault::database
{
    Statement::Statement(sqlite3* db, std::string_view sql)
        : m_db(db)
    {
        if (sqlite3_prepare_v2(m_db, sql.data(), static_cast<int>(sql.size()), &m_stmt, nullptr) != SQLITE_OK)
        {
            throw std::runtime_error("Failed to prepare statement: " + std::string(sqlite3_errmsg(m_db)));
        }
    }

    Statement::~Statement()
    {
        if (m_stmt)
        {
            sqlite3_finalize(m_stmt);
        }
    }

    Statement::Statement(Statement&& other) noexcept
        : m_stmt(other.m_stmt), m_db(other.m_db)
    {
        other.m_stmt = nullptr;
        other.m_db = nullptr;
    }

    Statement& Statement::operator=(Statement&& other) noexcept
    {
        if (this != &other)
        {
            if (m_stmt)
            {
                sqlite3_finalize(m_stmt);
            }
            m_stmt = other.m_stmt;
            m_db = other.m_db;
            other.m_stmt = nullptr;
            other.m_db = nullptr;
        }
        return *this;
    }

    void Statement::bindInt(int index, int value)
    {
        if (sqlite3_bind_int(m_stmt, index, value) != SQLITE_OK)
        {
            throw std::runtime_error("Failed to bind statement: " + std::string(sqlite3_errmsg(m_db)));
        }
    }

    void Statement::bindText(int index, std::string_view value)
    {
        if (sqlite3_bind_text(m_stmt, index, value.data(), static_cast<int>(value.size()), SQLITE_TRANSIENT) != SQLITE_OK)
        {
            throw std::runtime_error("Failed to bind statement: " + std::string(sqlite3_errmsg(m_db)));
        }
    }

    int Statement::step()
    {
        int rc = sqlite3_step(m_stmt);

        if (rc != SQLITE_ROW && rc != SQLITE_DONE)
        {
            throw std::runtime_error(
                "Failed to execute statement: " +
                std::string(sqlite3_errmsg(m_db))
            );
        }

        return rc;
    }

    int Statement::columnInt(int index) const
    {
        return sqlite3_column_int(m_stmt, index);
    }

    std::string Statement::columnText(int index) const
    {
        const unsigned char* text = sqlite3_column_text(m_stmt, index);
        if (text)
        {
            return std::string(reinterpret_cast<const char*>(text));
        }
        else
        {
            return std::string();
        }
    }
}