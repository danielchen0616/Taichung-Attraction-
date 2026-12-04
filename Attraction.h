#ifndef ATTRACTION_H
#define ATTRACTION_H

#include <string>
#include<optional>

struct Attraction {

    int ID;

    std::string Name;

    std::optional<std::string> Introduction;

    std::optional<std::string> opentime;

    std::string town;

    std::optional<std::string> address;

    std::optional<std::string> phone;

    double latitude;

    double longitude;

    std::optional<std::string> staytime;

    std::optional<std::string> cost;

    std::optional<std::string> warning;

    std::optional<std::string> transportation;

    std::optional<std::string> publictransportation;

    std::optional<std::string> parking;

    std::optional<std::string> officialweb;

    std::optional<std::string> fanpage;

    std::optional<std::string> googleID;

    std::optional<std::string> facility;

    std::optional<std::string> category;

};

#endif