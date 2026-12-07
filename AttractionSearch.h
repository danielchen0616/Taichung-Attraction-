
#include "AttractionSearch.h"

#include <cmath>
#include <algorithm>
#include <cctype>
#include <regex>
#include <limits>

// =====================================================
// 1. 輔助函式：將英文轉成小寫
// =====================================================

static std::string toLowerCase(std::string text) {

    std::transform(
        text.begin(),
        text.end(),
        text.begin(),
        [](unsigned char c) {
            return static_cast<char>(std::tolower(c));
        }
    );

    return text;
}


// =====================================================
// 2. 輔助函式：判斷文字是否包含關鍵字
// =====================================================

static bool containsText(
    const std::string& text,
    const std::string& keyword
) {

    return toLowerCase(text).find(
        toLowerCase(keyword)
    ) != std::string::npos;
}


// =====================================================
// 3. 輔助函式：搜尋景點相關文字
// =====================================================

static bool matchesKeyword(
    const Attraction& attraction,
    const std::string& keyword
) {

    if (keyword.empty()) {
        return true;
    }

    // 搜尋景點名稱
    if (containsText(attraction.Name, keyword)) {
        return true;
    }

    // 搜尋景點介紹
    if (attraction.Introduction &&
        containsText(*attraction.Introduction, keyword)) {
        return true;
    }

    // 搜尋行政區
    if (containsText(attraction.town, keyword)) {
        return true;
    }

    // 搜尋地址
    if (attraction.address &&
        containsText(*attraction.address, keyword)) {
        return true;
    }

    // 搜尋景點分類
    if (attraction.category &&
        containsText(*attraction.category, keyword)) {
        return true;
    }

    return false;
}


// =====================================================
// 4. 輔助函式：偏好分類比對
// =====================================================

static bool matchesCategory(
    const Attraction& attraction,
    const std::optional<std::string>& preferredCategory
) {

    // 沒有設定偏好，不進行分類過濾
    if (!preferredCategory ||
        preferredCategory->empty()) {
        return true;
    }

    // 景點沒有分類資料
    if (!attraction.category) {
        return false;
    }

    // 使用包含比對，支援複合分類
    return containsText(
        *attraction.category,
        *preferredCategory
    );
}


// =====================================================
// 5. 距離計算：Haversine 公式
// =====================================================

double AttractionSearch::calculateDistance(
    double lat1,
    double lon1,
    double lat2,
    double lon2
) {

    const double R = 6371.0;

    // 角度轉弧度
    double dLat = (lat2 - lat1) * M_PI / 180.0;
    double dLon = (lon2 - lon1) * M_PI / 180.0;

    lat1 = lat1 * M_PI / 180.0;
    lat2 = lat2 * M_PI / 180.0;

    double a =
        std::pow(std::sin(dLat / 2), 2) +
        std::cos(lat1) *
        std::cos(lat2) *
        std::pow(std::sin(dLon / 2), 2);

    double c = 2 * std::atan2(
        std::sqrt(a),
        std::sqrt(1 - a)
    );

    return R * c;
}


// =====================================================
// 6. 停留時間轉換
// =====================================================

std::optional<StayTimeRange>
AttractionSearch::parseStayTime(
    const std::optional<std::string>& staytime
) {

    // 沒有停留時間資料
    if (!staytime || staytime->empty()) {
        return std::nullopt;
    }

    std::string text = toLowerCase(*staytime);

    // 判斷時間單位
    double multiplier;

    if (text.find("小時") != std::string::npos ||
        text.find("hr") != std::string::npos ||
        text.find("hour") != std::string::npos) {

        multiplier = 60.0;

    }
    else if (text.find("分鐘") != std::string::npos ||
             text.find("min") != std::string::npos) {

        multiplier = 1.0;

    }
    else {

        return std::nullopt;
    }

    // 擷取數字，支援整數與小數
    std::regex numberPattern(
        R"(([0-9]+(\.[0-9]*)?|\.[0-9]+))"
    );

    std::sregex_iterator it(
        text.begin(),
        text.end(),
        numberPattern
    );

    std::sregex_iterator end;

    std::vector<double> numbers;

    while (it != end) {

        numbers.push_back(
            std::stod((*it)[1].str())
        );

        ++it;
    }

    // 沒有找到數字
    if (numbers.empty() || numbers.size() > 2) {
        return std::nullopt;
    }

    double minTime;
    double maxTime;

    if (numbers.size() == 1) {

        minTime = numbers[0];
        maxTime = numbers[0];

    }
    else {

        minTime = std::min(numbers[0], numbers[1]);
        maxTime = std::max(numbers[0], numbers[1]);

    }

    StayTimeRange result;

    result.minMinutes =
        static_cast<int>(std::round(minTime * multiplier));

    result.maxMinutes =
        static_cast<int>(std::round(maxTime * multiplier));

    return result;
}


// =====================================================
// 7. 綜合搜尋
// =====================================================

std::vector<AttractionResult>
AttractionSearch::search(
    const std::vector<Attraction>& attractions,
    const SearchCriteria& criteria
) const {

    std::vector<AttractionResult> results;

    // 檢查距離條件
    bool hasLocation =
        criteria.userLatitude.has_value() &&
        criteria.userLongitude.has_value();

    if (criteria.userLatitude.has_value() !=
        criteria.userLongitude.has_value()) {
        return results;
    }

    if (criteria.maxDistanceKm) {

        if (!hasLocation ||
            *criteria.maxDistanceKm < 0) {
            return results;
        }
    }

    // 檢查使用者座標
    if (hasLocation) {

        if (*criteria.userLatitude < -90 ||
            *criteria.userLatitude > 90 ||
            *criteria.userLongitude < -180 ||
            *criteria.userLongitude > 180) {

            return results;
        }
    }

    // 檢查停留時間條件
    if (criteria.minStayTime &&
        criteria.maxStayTime &&
        *criteria.minStayTime > *criteria.maxStayTime) {

        return results;
    }

    // 設定搜尋時間範圍
    int minTime = criteria.minStayTime.value_or(0);

    int maxTime = criteria.maxStayTime.value_or(
        std::numeric_limits<int>::max()
    );

    for (const auto& attraction : attractions) {

        AttractionResult result;

        result.attraction = attraction;

        // ---------------------------------------------
        // A. 關鍵字篩選
        // ---------------------------------------------

        if (!matchesKeyword(
            attraction,
            criteria.keyword
        )) {
            continue;
        }


        // ---------------------------------------------
        // B. 偏好分類篩選
        // ---------------------------------------------

        if (!matchesCategory(
            attraction,
            criteria.preferredCategory
        )) {
            continue;
        }


        // ---------------------------------------------
        // C. 停留時間篩選
        // ---------------------------------------------

        result.stayTime = parseStayTime(
            attraction.staytime
        );

        bool hasStayFilter =
            criteria.minStayTime.has_value() ||
            criteria.maxStayTime.has_value();

        if (hasStayFilter) {

            // 沒有可辨識的時間資料，不符合時間篩選
            if (!result.stayTime) {
                continue;
            }

            // 使用區間重疊判斷
            bool overlaps =
                result.stayTime->maxMinutes >= minTime &&
                result.stayTime->minMinutes <= maxTime;

            if (!overlaps) {
                continue;
            }
        }


        // ---------------------------------------------
        // D. 距離計算與篩選
        // ---------------------------------------------

        bool validCoordinates =
            std::isfinite(attraction.latitude) &&
            std::isfinite(attraction.longitude) &&
            attraction.latitude >= -90 &&
            attraction.latitude <= 90 &&
            attraction.longitude >= -180 &&
            attraction.longitude <= 180 &&
            !(attraction.latitude == 0 &&
              attraction.longitude == 0);

        if (hasLocation && validCoordinates) {

            double distance = calculateDistance(
                *criteria.userLatitude,
                *criteria.userLongitude,
                attraction.latitude,
                attraction.longitude
            );

            result.distanceKm = distance;

            // 最大距離過濾
            if (criteria.maxDistanceKm &&
                distance > *criteria.maxDistanceKm) {

                continue;
            }

        }
        else if (criteria.maxDistanceKm) {

            // 沒有座標，不能符合距離限制
            continue;
        }


        // ---------------------------------------------
        // E. 加入搜尋結果
        // ---------------------------------------------

        results.push_back(result);
    }


    // ---------------------------------------------
    // F. 根據距離排序
    // ---------------------------------------------

    if (hasLocation) {

        std::stable_sort(
            results.begin(),
            results.end(),
            [](const AttractionResult& a,
               const AttractionResult& b) {

                // 有距離資料的排在前面
                if (a.distanceKm && !b.distanceKm) {
                    return true;
                }

                if (!a.distanceKm && b.distanceKm) {
                    return false;
                }

                if (a.distanceKm && b.distanceKm) {
                    return *a.distanceKm < *b.distanceKm;
                }

                return false;
            }
        );
    }

    return results;
}
