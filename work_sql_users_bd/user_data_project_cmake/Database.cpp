#include "Database.hpp"
#include <stdexcept>

namespace user_information_db
{
    Database::Database(const std::string& connectString)
        : c{ connectString }
    {
    }

    bool Database::isConnected() const
    {
        return c.is_open();
    }

    void Database::createTable()
    {
        pqxx::work ct{ c };

        ct.exec(
            R"(CREATE TABLE IF NOT EXISTS users (
                id integer GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
                first_name varchar(60) NOT NULL,
                second_name varchar(60) NOT NULL,
                email varchar(120) NOT NULL UNIQUE
            );)"
        );

        ct.exec(
            R"(CREATE TABLE IF NOT EXISTS user_phones (
                id integer GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
                user_id integer NOT NULL REFERENCES users(id)
                ON DELETE CASCADE,
                number varchar(20) NOT NULL,
                UNIQUE (user_id, number)
            );)"
        );

        ct.commit();
    }

    int Database::addUser(const std::string& firstName, const std::string& secondName, const std::string& email)
    {
        pqxx::work aut{ c };

        pqxx::result resultAut = aut.exec(
            R"(INSERT INTO users (first_name, second_name, email)
                VALUES ($1, $2, $3)
                RETURNING id;
            )",

            pqxx::params{ firstName, secondName, email }
        );

        aut.commit();

        return resultAut[0][0].as<int>();
    }

    void Database::addPhone(int userId, const std::string& phoneNumber)
    {
        pqxx::work apt{ c };

        apt.exec(
            R"(INSERT INTO user_phones (user_id, number)
                VALUES ($1, $2);
            )",

            pqxx::params{ userId, phoneNumber }
        );

        apt.commit();
    }

    void Database::updateUser(int userId, const UpdateUserInformation& userInfo)
    {
        pqxx::work upt{ c };

        pqxx::result resultUpt = upt.exec(
            R"(UPDATE users
                SET first_name = COALESCE($2, first_name),
                    second_name = COALESCE($3, second_name),
                    email = COALESCE($4, email)
                WHERE id = $1;
            )",

            pqxx::params{
                userId,
                userInfo.firstName,
                userInfo.secondName,
                userInfo.email
            }
        );

        if (resultUpt.affected_rows() == 0)
        {
            throw std::runtime_error("User not found");
        }

        upt.commit();
    }

    void Database::deletePhone(int userId, const std::string& phoneNumber)
    {
        pqxx::work dppt{ c };

        pqxx::result resultDppt = dppt.exec(
            R"(DELETE FROM user_phones
                WHERE user_id = $1 AND number = $2;
            )",

            pqxx::params{ userId, phoneNumber }
        );

        if (resultDppt.affected_rows() == 0)
        {
            throw std::runtime_error("Phone not found for this user");
        }

        dppt.commit();
    }

    void Database::deleteUser(int userId)
    {
        pqxx::work dupt{ c };

        pqxx::result resultDupt = dupt.exec(
            R"(DELETE FROM users
                WHERE id = $1;
            )",

            pqxx::params{ userId }
        );

        if (resultDupt.affected_rows() == 0)
        {
            throw std::runtime_error("User not found");
        }

        dupt.commit();
    }

    std::vector<int> Database::findUser(const FindUserInformation& userInfo)
    {
        std::vector<int> resultId;

        pqxx::work fpt{ c };

        pqxx::result resultFpt = fpt.exec(
            R"(SELECT u.id FROM users u
                LEFT JOIN user_phones up ON u.id = up.user_id
                WHERE ($1::varchar IS NULL OR first_name = $1)
                AND ($2::varchar IS NULL OR second_name = $2)
                AND ($3::varchar IS NULL OR email = $3)
                AND ($4::varchar IS NULL OR up.number = $4)
                GROUP BY u.id;
            )",

            pqxx::params{
                userInfo.firstName,
                userInfo.secondName,
                userInfo.email,
                userInfo.phone
            }
        );

        fpt.commit();

        resultId.reserve(resultFpt.size());

        for (const auto& res : resultFpt)
        {
            resultId.push_back(res["id"].as<int>());
        }

        return resultId;
    }
}