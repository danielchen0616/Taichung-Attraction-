
#include <iostream>

#include "Database.h"
#include "Attraction.h"
#include "AttractionRepository.h"
#include "UI.h"

int main()
{
    try
    {
        // 1. 建立資料庫連線
        Database database("taichung_tourism.db");

        std::cout << "資料庫連線成功！" << std::endl;

        // 2. 建立 Repository
        AttractionRepository repository(database.getDB());

        UserInterface UI(repository);

        UI.run();

    }
    catch (const std::exception& e)
    {
        std::cerr << "發生錯誤：" << e.what() << std::endl;
        return 1;
    }

    return 0;
}
