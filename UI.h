
#ifndef USER_INTERFACE_H
#define USER_INTERFACE_H

#include "AttractionRepository.h"

class UserInterface {
private:
    AttractionRepository& repository;

    int showMenu();
    void showAttraction(int id);
    void showAllAttractions();
    void searchAttractions();
    void filterAttractions();

public:
    UserInterface(AttractionRepository& repo);

    void run();
};

#endif
