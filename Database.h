#ifndef DATABASE_H
#define DATABASE_H

#include <SQLiteCpp/SQLiteCpp.h>
#include <string>

class Database {

private:
    SQLite::Database db;

public:
    Database(const std::string& filename);

    SQLite::Database& getDB();

};

#endif