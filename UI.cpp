
#include "UI.h"
#include "AttractionRepository.h"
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

        std::cout << "1. 查詢景點詳細資訊\n";
        std::cout << "2. 查看所有景點\n";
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

    std::cout << "景點 ID：" << attraction.ID << "\n";
    std::cout << "景點名稱：" << attraction->name << "\n";
    std::cout << "行政區：" << attraction->district << "\n";
    std::cout << "景點類型：" << attraction->category << "\n";

    // 處理可能為 NULL 的票價
    std::cout << "票價：";

    if (attraction->price.has_value()) {
        std::cout << attraction->price.value() << "\n";
    }
    else {
        std::cout << "暫無資料\n";
    }

    std::cout << "景點介紹：\n";
    std::cout << attraction->description << "\n";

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

// 控制整個 UI 的執行流程
void UserInterface::run() {

    while (true) {

        int choice = showMenu();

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

            case 0:
                std::cout << "\n感謝使用台中景點推薦系統！\n";
                return;

            default:
                std::cout << "\n無效的選項，請重新輸入！\n";
                break;
        }
    }
}
