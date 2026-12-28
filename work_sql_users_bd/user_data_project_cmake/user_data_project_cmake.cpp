#include "Database.hpp"
#include <iostream>
#include <exception>

int main()
{
    try
    {
        user_information_db::Database db{
            "host=localhost "
            "port=5432 "
            "dbname=clients_db "
            "user=postgres "
            "password=YOUR_PASSWORD"
        };

        // 1. Check database connection
        std::cout << "Connection status: " << std::boolalpha << db.isConnected() << '\n';

        // 2. Create database tables
        db.createTable();
        std::cout << "\nDatabase tables created\n";

        // 3. Add users
        int userId1 = db.addUser("Ivan", "Ivanov", "ivan1@mail.ru");
        int userId2 = db.addUser("Ivan", "Ivanov", "ivan2@mail.ru");
        int userId3 = db.addUser("Alex", "Petrov", "alex@mail.ru");

        std::cout << "\nUsers added:\n";
        std::cout << "User 1 ID: " << userId1 << '\n';
        std::cout << "User 2 ID: " << userId2 << '\n';
        std::cout << "User 3 ID: " << userId3 << '\n';

        // 4. Add phone numbers
        db.addPhone(userId1, "+79991111111");
        db.addPhone(userId1, "+79992222222");
        db.addPhone(userId2, "+79993333333");

        std::cout << "\nPhone numbers added\n";

        // Helper function to display search results
        auto printResult = [](const std::vector<int>& ids)
            {
                if (ids.empty())
                {
                    std::cout << "No users found\n";
                    return;
                }

                for (const auto& id : ids)
                {
                    std::cout << "User ID: " << id << '\n';
                }
            };

        // 5. Search by first name
        std::cout << "\nSearch by first name:\n";
        printResult(db.findUser({ .firstName = "Ivan" }));

        // 6. Search by first and last name
        std::cout << "\nSearch by first and second name:\n";
        printResult(db.findUser({ .firstName = "Ivan", .secondName = "Ivanov" }));

        // 7. Search by email
        std::cout << "\nSearch by email:\n";
        printResult(db.findUser({ .email = "ivan1@mail.ru" }));

        // 8. Search by phone number
        std::cout << "\nSearch by phone number:\n";
        printResult(db.findUser({ .phone = "+79992222222" }));

        // 9. Search for a user without a phone number
        std::cout << "\nSearch for user without phone:\n";
        printResult(db.findUser({ .firstName = "Alex" }));

        // 10. Update user information
        db.updateUser(userId1, { .firstName = "Maxim", .email = "maxim@mail.ru" });

        std::cout << "\nUser information updated\n";
        std::cout << "\nSearch by updated email:\n";
        printResult(db.findUser({ .email = "maxim@mail.ru" }));

        // 11. Delete a phone number
        db.deletePhone(userId1, "+79991111111");

        std::cout << "\nPhone number deleted\n";
        std::cout << "\nSearch by deleted phone:\n";
        printResult(db.findUser({ .phone = "+79991111111" }));

        // 12. Delete a user and verify cascade deletion
        db.deleteUser(userId2);

        std::cout << "\nUser deleted\n";
        std::cout << "\nSearch by deleted user's phone:\n";
        printResult(db.findUser({ .phone = "+79993333333" }));

        // 13. Display all remaining users
        std::cout << "\nAll remaining users:\n";
        printResult(db.findUser({}));

        // 14. Clean up demonstration data
        db.deleteUser(userId1);
        db.deleteUser(userId3);

        std::cout << "\nDemonstration completed successfully\n";

        return 0;
    }
    catch (const pqxx::sql_error& e)
    {
        std::cerr << "SQL error: " << e.what() << '\n';
        std::cerr << "Query: " << e.query() << '\n';

        return 1;
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << '\n';

        return 1;
    }
}
