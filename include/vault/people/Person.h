#include <string>

namespace vault::people
{
    struct Person
    {
        int id;
        std::string uuid;
        std::string name;
        std::string relationship;
        std::string createdAt;
        std::string updatedAt;
    };
}