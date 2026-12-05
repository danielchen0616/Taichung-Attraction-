#include <optional>
#include <string>
# include"AttractionRepository.h"

AttractionRepository::AttractionRepository(SQLite::Database& db)
    : db(db)
{
}
std::optional<std::string> getOptionalString(
    SQLite::Statement& query,
    int columnIndex
) {
    auto column = query.getColumn(columnIndex);

    if (column.isNull()) {
        return std::nullopt;
    }

    return column.getString();
}
std::vector<Attraction>
AttractionRepository::getAllAttractions() {

    std::vector<Attraction> attractions;

    SQLite::Statement query(db,
        "SELECT ID, Name, Introduction, opentime, town, address, phone, latitude, longitude, staytime, cost, "
        "warning, transportation, publictransportation, parking, officialweb, fanpage, googleID, facility, category FROM attractions;"
    );

    while (query.executeStep()) {

        Attraction a;

        a.ID = query.getColumn(0).getInt();
        a.Name = query.getColumn(1).getString();
        a.Introduction = getOptionalString(query, 2);
        a.opentime = getOptionalString(query, 3);
        a.town = query.getColumn(4).getString();
        a.address = getOptionalString(query, 5);
        a.phone = getOptionalString(query, 6);
        if (a.phone == "0000000000") {
            a.phone = std::nullopt;
        }
        a.latitude = query.getColumn(7).getDouble();
        a.longitude = query.getColumn(8).getDouble();
        a.staytime = getOptionalString(query, 9);
        a.cost = getOptionalString(query, 10);
        a.warning = getOptionalString(query, 11);
        a.transportation = getOptionalString(query, 12);
        a.publictransportation = getOptionalString(query, 13);
        a.parking = getOptionalString(query, 14);
        a.officialweb = getOptionalString(query, 15);
        a.fanpage = getOptionalString(query, 16);
        a.googleID = getOptionalString(query, 17);
        a.facility = getOptionalString(query, 18);
        a.category = getOptionalString(query, 19);

        attractions.push_back(a);
    }

    return attractions;
}

std::optional<Attraction>
AttractionRepository::getAttractionById(int id) {

    // 建立 SQL 查詢
    SQLite::Statement query(
        db,
        "SELECT * FROM attractions WHERE id = ?"
    );

    // 將使用者輸入的 ID 綁定到 SQL
    query.bind(1, id);

    // 執行查詢
    if (query.executeStep()) {

        Attraction a;

        a.ID = query.getColumn(0).getInt();
        a.Name = query.getColumn(1).getString();
        a.Introduction = getOptionalString(query, 2);
        a.opentime = getOptionalString(query, 3);
        a.town = query.getColumn(4).getString();
        a.address = getOptionalString(query, 5);
        a.phone = getOptionalString(query, 6);
        a.latitude = query.getColumn(7).getDouble();
        a.longitude = query.getColumn(8).getDouble();
        a.staytime = getOptionalString(query, 9);
        a.cost = getOptionalString(query, 10);
        a.warning = getOptionalString(query, 11);
        a.transportation = getOptionalString(query, 12);
        a.publictransportation = getOptionalString(query, 13);
        a.parking = getOptionalString(query, 14);
        a.officialweb = getOptionalString(query, 15);
        a.fanpage = getOptionalString(query, 16);
        a.googleID = getOptionalString(query, 17);
        a.facility = getOptionalString(query, 18);
        a.category = getOptionalString(query, 19);

        return a;
    }

    // 查無資料
    return std::nullopt;
}