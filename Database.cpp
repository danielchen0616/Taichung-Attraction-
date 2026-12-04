#include "Database.h"

Database::Database(const std::string& filename)
    : db(filename, SQLite::OPEN_READWRITE) {
}

SQLite::Database& Database::getDB() {
    return db;
}