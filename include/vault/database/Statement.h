#include <sqlite3.h>
#include <string_view>

namespace vault::database
{
    class Statement
    {
    public:
        Statement(sqlite3* db, const std::string_view sql);
        ~Statement();

        Statement(const Statement&) = delete;
        Statement& operator=(const Statement&) = delete;

        Statement(Statement&&) noexcept;
        Statement& operator=(Statement&&) noexcept;

        void bindInt(int index, int value);
        void bindText(int index, std::string_view value);

        int step();

        int columnInt(int index) const;
        std::string columnText(int index) const;

    private:
        sqlite3_stmt* m_stmt = nullptr;
        sqlite3* m_db = nullptr;
    };
}