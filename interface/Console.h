#ifndef CONSOLE_M
#define CONSOLE_M

#include "../realisation/CarCollection.h"
#include "../realisation/RCCar.h"
#include <string>

class Console {
    private:
        CarCollection<std::string, std::shared_ptr<RCCar>> carCollection;

        void showMenu();
        void addCar();
        void removeCar();
        void addCommand();
        void calculatePosition();
        void showCarList();
        void clearCarList();
        void clearCarCommandQueue();
        void saveToFile();
        void loadFromFile();

    public:
        void run();
};

#endif