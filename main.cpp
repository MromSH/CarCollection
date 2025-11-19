#include <assert.h>
#include <windows.h>
#include <iostream>
#include <psapi.h>

#include "interface/mainwindow.h"
#include "interface/Console.h"
#include "realisation/CarCollection.h"
#include "realisation/RCCar.h"
#include <QApplication>


int main(int argc, char *argv[]) {

    if (AttachConsole(ATTACH_PARENT_PROCESS)) {
        freopen("CONOUT$", "w", stdout);
        freopen("CONOUT$", "w", stderr);
        freopen("CONIN$", "r", stdin);
    }

    if (argc > 1) {
        std::string arg = argv[1];

        if (arg == "-console" || arg == "-c") {
            Console console;
            console.run();
            return 0;
        } else if (arg == "-test" || arg == "-t") {

            CarCollection<std::string, std::shared_ptr<RCCar>> carCollection1, carCollection2;

            assert(carCollection1.size() == 0);
            assert(carCollection1.capacity() == 8);

            auto car1 = std::make_shared<RCCar>(), car2 = std::make_shared<RCCar>(), car3 = std::make_shared<RCCar>();
            std::vector<std::string> lst = {"Car2", "Car1"};
            carCollection1.insert("Car1", car1);
            assert(carCollection1.find("Car1") == true);
            carCollection1.insert("Car2", car2);
            assert(carCollection1.carList() == lst);

            carCollection2 = carCollection1;
            assert(carCollection1 == carCollection2);
            carCollection1.remove("Car1");
            assert(carCollection1.find("Car1") == false);
            carCollection1.clear();
            assert(carCollection1.size() == 0);

            carCollection1 << std::make_pair("Car1", car1) << std::make_pair("Car2", car2);
            assert(carCollection1.carList() == lst);
            assert(carCollection1["Car1"] == car1);

            carCollection1.insert("Car3", car3);
            auto carCollection3 = carCollection1 && carCollection2;
            assert(carCollection3 == carCollection2);

            std::cout << "The tests were carried out successfully" << std::endl;
            std::cout << "Memory usage: " << std::endl;

            PROCESS_MEMORY_COUNTERS pmc;

            if (GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof(pmc))) {
                std::cout << "WorkingSetSize: " << pmc.WorkingSetSize / 1024 << " KB" << std::endl;
                std::cout << "PeakWorkingSetSize: " << pmc.PeakWorkingSetSize / 1024 << " KB" << std::endl;
                std::cout << "PagefileUsage: " << pmc.PagefileUsage / 1024 << " KB" << std::endl;
                std::cout << "PeakPagefileUsage: " << pmc.PeakPagefileUsage / 1024 << " KB" << std::endl;
            }

            return 0;
        }
    }

    QApplication a(argc, argv);
    MainWindow w;
    w.show();

    return a.exec();
}
