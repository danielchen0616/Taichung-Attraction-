
#include <iostream>

#include "Database.h"
#include "Attraction.h"
#include "AttractionRepository.h"

int main()
{
    try
    {
        // 1. 建立資料庫連線
        Database database("taichung_tourism.db");

        std::cout << "資料庫連線成功！" << std::endl;

        // 2. 建立 Repository
        AttractionRepository repository(database.getDB());

        // 3. 取得所有景點
        std::vector<Attraction> attractions =
            repository.getAllAttractions();

        // 4. 顯示取得的景點數量
        std::cout << "共取得 "
                  << attractions.size()
                  << " 筆景點資料" << std::endl;

        std::cout << "------------------------" << std::endl;

        // 5. 逐筆顯示景點資料
        for (const auto& a : attractions)
        {
            std::cout << "ID：" << a.ID << std::endl;
            std::cout << "景點名稱：" << a.Name << std::endl;

            std::cout << "------------------------" << std::endl;
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << "發生錯誤：" << e.what() << std::endl;
        return 1;
    }

    return 0;
}
