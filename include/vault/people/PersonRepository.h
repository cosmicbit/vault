#include "vault/people/Person.h"

namespace vault::database
{
    class Database;
}

namespace vault::people
{
    class PersonRepository
    {
    public:
        explicit PersonRepository(vault::database::Database& database)
            : m_database(database) {}
        void createPerson(Person& person);

    private:
        vault::database::Database& m_database;
        
    };
}