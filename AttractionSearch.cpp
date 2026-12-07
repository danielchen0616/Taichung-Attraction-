
#include "AttractionSearch.h"

#include <cmath>
#include <algorithm>
#include <cctype>
#include <regex>
#include <limits>

// =====================================================
// 1. 輔助函式：英文轉小寫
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
// 2. 判斷文字是否包含關鍵字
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
// 3. 關鍵字搜尋
// =====================================================

static bool matchesKeyword(
    const Attraction& attraction,
    const std::string& keyword
) {
    if (keyword.empty()) {
        return true;
    }

    if (containsText(attraction.Name, keyword))
        return true;

    if (attraction.Introduction &&
        containsText(*attraction.Introduction, keyword))
        return true;

    if (containsText(attraction.town, keyword))
        return true;

    if (attraction.address &&
        containsText(*attraction.address, keyword))
        return true;

    if (attraction.category &&
        containsText(*attraction.category, keyword))
        return true;

    return false;
}

// =====================================================
// 4. 分類偏好比對
// =====================================================

static bool matchesCategory(
    const Attraction& attraction,
    const std::optional<std::string>& preferredCategory
) {
    if (!preferredCategory || preferredCategory->empty()) {
        return true;
    }

    if (!attraction.category) {
        return false;
    }

    return containsText(
        *attraction.category,
        *preferredCategory
    );
}

// =====================================================
// 5. Haversine 距離計算
// =====================================================

double AttractionSearch::calculateDistance(
    double lat1,
    double lon1,
    double lat2,
    double lon2
) {
    constexpr double R = 6371.0;
    constexpr double PI = 3.14159265358979323846;

    double dLat = (lat2 - lat1) * PI / 180.0;
    double dLon = (lon2 - lon1) * PI / 180.0;

    lat1 *= PI / 180.0;
    lat2 *= PI / 180.0;

    double a =
        std::pow(std::sin(dLat / 2), 2) +
        std::cos(lat1) *
        std::cos(lat2) *
        std::pow(std::sin(dLon / 2), 2);

    a = std::clamp(a, 0.0, 1.0);

    double c = 2.0 * std::atan2(
        std::sqrt(a),
        std::sqrt(1.0 - a)
    );

    return R * c;
}

// =====================================================
// 6. 停留時間解析
// 支援：0.5小時、1-2小時、2.5hr、30分鐘
// =====================================================

std::optional<StayTimeRange>
AttractionSearch::parseStayTime(
    const std::optional<std::string>& staytime
) {
    if (!staytime || staytime->empty()) {
        return std::nullopt;
    }

    std::string text = toLowerCase(*staytime);

    double multiplier = 0.0;

    if (text.find("小時") != std::string::npos ||
        text.find("hour") != std::string::npos ||
        text.find("hr") != std::string::npos) {
        multiplier = 60.0;
    }
    else if (text.find("分鐘") != std::string::npos ||
             text.find("minute") != std::string::npos ||
             text.find("min") != std::string::npos) {
        multiplier = 1.0;
    }
    else {
        return std::nullopt;
    }

    std::regex numberPattern(
        R"(([0-9]+(?:\.[0-9]*)?|\.[0-9]+))"
    );

    std::vector<double> numbers;

    for (std::sregex_iterator it(
             text.begin(), text.end(), numberPattern), end;
         it != end; ++it) {

        numbers.push_back(std::stod((*it)[1].str()));
    }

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

    double minMinutes = minTime * multiplier;
    double maxMinutes = maxTime * multiplier;

    if (!std::isfinite(minMinutes) ||
        !std::isfinite(maxMinutes) ||
        minMinutes < 0 ||
        maxMinutes > std::numeric_limits<int>::max()) {
        return std::nullopt;
    }

    return StayTimeRange{
        static_cast<int>(std::round(minMinutes)),
        static_cast<int>(std::round(maxMinutes))
    };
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

    bool hasLocation =
        criteria.userLatitude.has_value() &&
        criteria.userLongitude.has_value();

    // 檢查座標是否成對提供
    if (criteria.userLatitude.has_value() !=
        criteria.userLongitude.has_value()) {
        return results;
    }

    // 檢查最大距離
    if (criteria.maxDistanceKm &&
        (!hasLocation ||
         !std::isfinite(*criteria.maxDistanceKm) ||
         *criteria.maxDistanceKm < 0)) {
        return results;
    }

    // 檢查使用者座標
    if (hasLocation) {
        if (!std::isfinite(*criteria.userLatitude) ||
            !std::isfinite(*criteria.userLongitude) ||
            *criteria.userLatitude < -90 ||
            *criteria.userLatitude > 90 ||
            *criteria.userLongitude < -180 ||
            *criteria.userLongitude > 180) {
            return results;
        }
    }

    // 檢查停留時間條件
    if ((criteria.minStayTime && *criteria.minStayTime < 0) ||
        (criteria.maxStayTime && *criteria.maxStayTime < 0)) {
        return results;
    }

    if (criteria.minStayTime &&
        criteria.maxStayTime &&
        *criteria.minStayTime > *criteria.maxStayTime) {
        return results;
    }

    int minTime = criteria.minStayTime.value_or(0);

    int maxTime = criteria.maxStayTime.value_or(
        std::numeric_limits<int>::max()
    );

    bool hasStayFilter =
        criteria.minStayTime.has_value() ||
        criteria.maxStayTime.has_value();

    // 開始逐筆搜尋
    for (const auto& attraction : attractions) {

        AttractionResult result;
        result.attraction = attraction;

        // A. 關鍵字
        if (!matchesKeyword(attraction, criteria.keyword)) {
            continue;
        }

        // B. 分類偏好
        if (!matchesCategory(
                attraction,
                criteria.preferredCategory)) {
            continue;
        }

        // C. 停留時間
        result.stayTime = parseStayTime(attraction.staytime);

        if (hasStayFilter) {
            if (!result.stayTime) {
                continue;
            }

            bool overlaps =
                result.stayTime->maxMinutes >= minTime &&
                result.stayTime->minMinutes <= maxTime;

            if (!overlaps) {
                continue;
            }
        }

        // D. 距離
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

            if (criteria.maxDistanceKm &&
                distance > *criteria.maxDistanceKm) {
                continue;
            }
        }
        else if (criteria.maxDistanceKm) {
            continue;
        }

        // E. 加入結果
        results.push_back(result);
    }

    // F. 依照距離由近到遠排序
    if (hasLocation) {
        std::stable_sort(
            results.begin(),
            results.end(),
            [](const AttractionResult& a,
               const AttractionResult& b) {

                if (a.distanceKm && !b.distanceKm)
                    return true;

                if (!a.distanceKm && b.distanceKm)
                    return false;

                if (a.distanceKm && b.distanceKm)
                    return *a.distanceKm < *b.distanceKm;

                return false;
            }
        );
    }

    return results;
}
