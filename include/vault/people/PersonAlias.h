#include <string>

namespace vault::people
{
    struct PersonAlias
    {
        int id;
        int personId;
        std::string alias;
        std::string createdAt;
        std::string updatedAt;
    };
}