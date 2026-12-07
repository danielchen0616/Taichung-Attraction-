
#ifndef ATTRACTION_SEARCH_H
#define ATTRACTION_SEARCH_H

#include "Attraction.h"

#include <vector>
#include <string>
#include <optional>

// 停留時間範圍（分鐘）
struct StayTimeRange {
    int minMinutes;
    int maxMinutes;
};

// 搜尋條件
struct SearchCriteria {

    // 距離條件
    std::optional<double> userLatitude;
    std::optional<double> userLongitude;
    std::optional<double> maxDistanceKm;

    // 停留時間條件
    std::optional<int> minStayTime;
    std::optional<int> maxStayTime;

    // 景點偏好
    std::optional<std::string> preferredCategory;

    // 關鍵字
    std::string keyword;
};

// 搜尋結果
struct AttractionResult {

    Attraction attraction;

    // 與使用者位置的距離
    std::optional<double> distanceKm;

    // 景點建議停留時間
    std::optional<StayTimeRange> stayTime;
};

// 景點搜尋類別
class AttractionSearch {

public:

    // 綜合搜尋
    std::vector<AttractionResult> search(
        const std::vector<Attraction>& attractions,
        const SearchCriteria& criteria
    ) const;

private:

    // 計算兩點之間的距離
    static double calculateDistance(
        double lat1,
        double lon1,
        double lat2,
        double lon2
    );

    // 將停留時間字串轉換成分鐘範圍
    static std::optional<StayTimeRange> parseStayTime(
        const std::optional<std::string>& staytime
    );

};

#endif
