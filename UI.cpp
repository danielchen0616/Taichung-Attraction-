
#include "UI.h"
#include "AttractionRepository.h"
#include "AttractionSearch.h"
#include <iostream>
#include <limits>
#include <vector>

UserInterface::UserInterface(AttractionRepository& repo)
    : repository(repo) {
}

// 顯示主選單
int UserInterface::showMenu() {

    int choice;

    while (true) {

        std::cout << "\n";
        std::cout << "================================\n";
        std::cout << "       台中景點推薦系統\n";
        std::cout << "================================\n";

        std::cout << "1. 使用ID查詢景點\n";
        std::cout << "2. 查看所有景點\n";
        std::cout << "3. 搜尋景點\n";
        std::cout << "4. 篩選景點\n";
        std::cout << "0. 離開系統\n";

        std::cout << "請輸入選項：";

        if (std::cin >> choice) {
            return choice;
        }

        // 處理非數字輸入
        std::cout << "輸入錯誤，請輸入數字！\n";

        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n'
        );
    }
}

// 根據 ID 顯示景點詳細資訊
void UserInterface::showAttraction(int id) {

    auto attraction = repository.getAttractionById(id);

    // 確認是否找到景點
    if (!attraction.has_value()) {
        std::cout << "\n找不到 ID 為 "
                  << id << " 的景點！\n";
        return;
    }

    // 顯示景點資料
    std::cout << "\n";
    std::cout << "================================\n";
    std::cout << "          景點詳細資訊\n";
    std::cout << "================================\n";

    std::cout << "景點 ID：" << attraction.value().ID << "\n";
    std::cout << "景點名稱：" << attraction.value().Name << "\n";
    std::cout << "介紹：" << attraction->Introduction.value_or("暫無資料") << "\n";
    std::cout << "開放時間：" << attraction->opentime.value_or("暫無資料") << "\n";
    std::cout << "行政區：" << attraction.value().town << "\n";
    std::cout << "地址：" << attraction->address.value_or("暫無資料") << "\n";
    std::cout << "連絡電話：" << attraction->phone.value_or("暫無資料") << "\n";
    std::cout << "門票資訊：" << attraction->cost.value_or("暫無資料") << "\n";
    std::cout << "旅遊叮嚀：" << attraction->warning.value_or("暫無資料") << "\n";
    std::cout << "行車資訊：" << attraction->transportation.value_or("暫無資料") << "\n";
    std::cout << "大眾運輸：" << attraction->publictransportation.value_or("暫無資料") << "\n";
    std::cout << "停車資訊：" << attraction->parking.value_or("暫無資料") << "\n";
    std::cout << "官方網站：" << attraction->officialweb.value_or("暫無資料") << "\n";
    std::cout << "粉絲專頁：" << attraction->fanpage.value_or("暫無資料") << "\n";
    std::cout << "服務設施：" << attraction->facility.value_or("暫無資料") << "\n";

    std::cout << "================================\n";
}

// 顯示所有景點
void UserInterface::showAllAttractions() {

    std::vector<Attraction> attractions =
        repository.getAllAttractions();

    if (attractions.empty()) {
        std::cout << "\n目前沒有景點資料！\n";
        return;
    }

    std::cout << "\n";
    std::cout << "================================\n";
    std::cout << "            景點列表\n";
    std::cout << "================================\n";

    for (const auto& attraction : attractions) {

        std::cout << "ID：" << attraction.ID
                  << " | 名稱：" << attraction.Name
                  << "\n";
    }

    std::cout << "================================\n";
}

void UserInterface::searchAttractions() {

    AttractionSearch searchEngine;

    auto attractions = repository.getAllAttractions();

    SearchCriteria criteria;

    std::cout << "\n========== 景點搜尋 ==========\n";
    std::cout << "請輸入景點關鍵字：" << std::flush;

    std::getline(std::cin, criteria.keyword);

    auto results = searchEngine.search(attractions, criteria);

    std::cout << "\n========== 搜尋結果 ==========\n";

    if (results.empty()) {
        std::cout << "找不到符合條件的景點。\n";
        return;
    }

    std::cout << "共找到 " << results.size() << " 個景點。\n";

    for (const auto& result : results) {

        std::cout << "\n--------------------------\n";

        std::cout << "ID: " << result.attraction.ID << "\n";
        std::cout << "景點名稱：" << result.attraction.Name << "\n";
        std::cout << "地區：" << result.attraction.town << "\n";

        if (result.attraction.address) {
            std::cout << "地址：" << *result.attraction.address << "\n";
        }
    }
}

void UserInterface::filterAttractions() {

    AttractionSearch searchEngine;

    auto attractions = repository.getAllAttractions();

    SearchCriteria criteria;

    std::cout << "\n========== 景點篩選 ==========\n";

    
// 1. 分類篩選（可複選）

    std::vector<std::string> categories = {
        "休閒娛樂",
        "觀光工廠",
        "主題街道",
        "特色文化",
        "花園農場",
        "藝術空間",
        "教育資源",
        "無障礙景點",
        "地方展館",
        "樂齡專區",
        "宗教寺廟",
        "百貨商圈",
        "戶外運動",
        "生態之旅",
        "公園綠地",
        "歷史古蹟",
        "登山步道",
        "原民生活",
        "自行車道"
    };

    std::cout << "\n【景點類型】\n";

    for (int i = 0; i < categories.size(); i++) {
        std::cout << i + 1 << ". "
                << categories[i] << "\n";
    }

    std::cout << "0. 完成選擇\n";

    std::cout << "\n請輸入想篩選的類型（可複選）\n";

    while (true) {

        int choice;

        std::cout << "請輸入編號：";

        if (!(std::cin >> choice)) {
            std::cout << "輸入錯誤，請輸入數字！\n";

            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(),
                '\n'
            );

            continue;
        }

        // 輸入 0，結束分類選擇
        if (choice == 0) {
            break;
        }

        // 檢查編號是否合法
        if (choice < 1 || choice > categories.size()) {
            std::cout << "無效的編號，請重新輸入！\n";
            continue;
        }

        // 取得分類
        std::string selectedCategory = categories[choice - 1];

        // 避免重複選擇
        bool alreadySelected = false;

        for (const auto& category : criteria.preferredCategories) {
            if (category == selectedCategory) {
                alreadySelected = true;
                break;
            }
        }

        if (alreadySelected) {
            std::cout << "此分類已經選擇過了！\n";
        }
        else {
            criteria.preferredCategories.push_back(selectedCategory);

            std::cout << "已選擇：" << selectedCategory << "\n";
        }
    }

    std::cout << "\n已選擇的分類：";

    if (criteria.preferredCategories.empty()) {
        std::cout << "不限";
    }
    else {
        for (const auto& category : criteria.preferredCategories) {
            std::cout << category << " ";
        }
    }

    std::cout << "\n";

    // 2. 距離篩選
    char answer;

    std::cout << "\n是否設定目前位置？(y/n)：";
    std::cin >> answer;

    if (answer == 'y' || answer == 'Y') {

        double latitude, longitude;

        std::cout << "請輸入目前緯度：";
        std::cin >> latitude;

        std::cout << "請輸入目前經度：";
        std::cin >> longitude;

        criteria.userLatitude = latitude;
        criteria.userLongitude = longitude;

        std::cout << "是否設定最大距離？(y/n)：";
        std::cin >> answer;

        if (answer == 'y' || answer == 'Y') {

            double distance;

            std::cout << "請輸入最大距離（公里）：";
            std::cin >> distance;

            criteria.maxDistanceKm = distance;
        }
    }

    // 3. 停留時間篩選
    std::cout << "\n是否設定停留時間範圍？(y/n)：";
    std::cin >> answer;

    if (answer == 'y' || answer == 'Y') {

        int minTime, maxTime;

        std::cout << "最短停留時間（分鐘）：";
        std::cin >> minTime;

        std::cout << "最長停留時間（分鐘）：";
        std::cin >> maxTime;

        criteria.minStayTime = minTime;
        criteria.maxStayTime = maxTime;
    }

    // 清除輸入緩衝區
    std::cin.ignore(
        std::numeric_limits<std::streamsize>::max(), '\n'
    );

    // 執行篩選
    auto results = searchEngine.search(attractions, criteria);

    // 顯示結果
    std::cout << "\n========== 篩選結果 ==========\n";

    if (results.empty()) {
        std::cout << "找不到符合條件的景點。\n";
        return;
    }

    std::cout << "共找到 " << results.size() << " 個景點。\n";

    for (const auto& result : results) {

        std::cout << "\n--------------------------\n";

        std::cout << "ID: " << result.attraction.ID << "\n";
        std::cout << "景點名稱：" << result.attraction.Name << "\n";
        std::cout << "地區：" << result.attraction.town << "\n";

        if (result.distanceKm) {
            std::cout << "距離："
                      << *result.distanceKm << " 公里\n";
        }

        if (result.stayTime) {
            std::cout << "停留時間："
                      << result.stayTime->minMinutes
                      << "～"
                      << result.stayTime->maxMinutes
                      << " 分鐘\n";
        }
    }
}

// 控制整個 UI 的執行流程
void UserInterface::run() {

    while (true) {

        int choice = showMenu();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );

        switch (choice) {

            case 1: {

                int id;

                std::cout << "\n請輸入景點 ID：";

                if (!(std::cin >> id)) {

                    std::cout << "輸入錯誤，請輸入整數！\n";

                    std::cin.clear();
                    std::cin.ignore(
                        std::numeric_limits<std::streamsize>::max(),
                        '\n'
                    );

                    break;
                }

                if (id <= 0) {
                    std::cout << "ID 必須是正整數！\n";
                    break;
                }

                showAttraction(id);

                break;
            }

            case 2:
                showAllAttractions();
                break;

            case 3:
                searchAttractions();
                break;

            case 4:
                filterAttractions();
                break;

            case 0:
                std::cout << "\n感謝使用台中景點推薦系統！\n";
                return;

            default:
                std::cout << "\n無效的選項，請重新輸入！\n";
                break;
        }
    }
}
