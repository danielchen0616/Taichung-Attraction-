#ifndef ATTRACTION_REPOSITORY_H
#define ATTRACTION_REPOSITORY_H

#include <vector>
#include "Attraction.h"
#include <SQLiteCpp/SQLiteCpp.h>
#include <optional>

class AttractionRepository {

private:
    SQLite::Database& db;

public:
    AttractionRepository(SQLite::Database& database);


    std::vector<Attraction> getAllAttractions();

    std::optional<Attraction> getAttractionById(int id);

};

#endif