#ifndef DATABASE_HPP
#define DATABASE_HPP

#include <pqxx/pqxx>
#include <string>
#include <optional>
#include <vector>

namespace user_information_db
{
    struct UpdateUserInformation
    {
        std::optional<std::string> firstName;
        std::optional<std::string> secondName;
        std::optional<std::string> email;
    };

    struct FindUserInformation
    {
        std::optional<std::string> firstName;
        std::optional<std::string> secondName;
        std::optional<std::string> email;
        std::optional<std::string> phone;
    };

    class Database
    {
    private:
        pqxx::connection c;

    public:
        explicit Database(const std::string& connectString);

        bool isConnected() const;

        void createTable();

        int addUser(const std::string& firstName, const std::string& secondName, const std::string& email);

        void addPhone(int userId, const std::string& phoneNumber);

        void updateUser( int userId, const UpdateUserInformation& userInfo);

        void deletePhone(int userId, const std::string& phoneNumber);

        void deleteUser(int userId);

        std::vector<int> findUser(const FindUserInformation& userInfo);
    };
}

#endif