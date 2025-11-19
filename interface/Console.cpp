#include "Console.h"
#include <iostream>
#include <cmath>

void Console::run() {
    int input;
    showMenu();

    do {
        std::cout << "Select an action: " << std::endl;
        if (std::cin >> input) {
            switch(input) {
                case 1: 
                    addCar();
                    break;
                case 2: 
                    removeCar();
                    break;
                case 3: 
                    addCommand();
                    break;
                case 4: 
                    calculatePosition();
                    break;
                case 5: 
                    showCarList();
                    break;
                case 6: 
                    clearCarList();
                    break;
                case 7: 
                    clearCarCommandQueue();
                    break;
                case 8: 
                    saveToFile();
                    break;
                case 9: 
                    loadFromFile();
                    break;
                case 0: 
                    std::cout<< "You stopped the interraction" << std::endl;
                    break;
            }
            std::cin.clear();
        } else {
            std::cout << "Unknown command. Try again"<< std::endl;
            std::cin.clear();
        }
    } while (input != 0);
}

void Console::showMenu() {
    std::cout << "This is console UI. Here is a menu of available actions:" << std::endl;
    std::cout << std::string(40, '=') << std::endl;
    std::cout << "| Add new car (1)" << std::endl;
    std::cout << "| Remove existing car (2)" << std::endl;
    std::cout << "| Add a command for existing car (3)" << std::endl;
    std::cout << "| Calculate position of particular car at any time (4)" << std::endl;
    std::cout << "| Show car list (5)" << std::endl;
    std::cout << "| Clear car list (6)" << std::endl;
    std::cout << "| Clear command queue for particular car (7)" << std::endl;
    std::cout << "| Save current collection to file (8)" << std::endl;
    std::cout << "| Create new collection from file (9)" << std::endl;
    std::cout << "| Quit (0)" << std::endl;
    std::cout << std::string(40, '=') << std::endl;
}

void Console::addCar() {
    std::string input;

    std::cout << "Enter the name of the car you want to add:" << std::endl;
    std::cin >> input;

    if (carCollection.find(input)) {
        std::cout << "Car with such name is already exists" << std::endl;
    } else {
        auto car = std::make_shared<RCCar>();
        carCollection.insert(input, car);
        std::cout << "New car was created successfully" << std::endl;
    }
}

void Console::removeCar() {
    std::string input;

    std::cout << "Enter the name of car you want to remove:" << std::endl;
    std::cin >> input;

    if (carCollection.find(input)) {
        carCollection.remove(input);
        std::cout << "Car " << input << " was successfully removed" << std::endl;
    } else {
        std::cout << "No such car in collection" << std::endl;
        std::cin.clear();
    }
}

void Console::addCommand() {
    std::string input;
    int time, command;
    float value;

    std::cout << "Enter the name of car you want to add command to:" << std::endl;
    std::cin >> input;

    if (carCollection.find(input)) {
        auto car = carCollection[input];
        do {
            std::cout << "You could accelerate(1), brake(2) or change turning angle of car(3). Enter the appropriate number. To stop adding commands - enter(0)" << std::endl;
            if (std::cin >> command && command >= 0 && command <= 3) {
                switch(command) {
                    case 1: {
                        std::cout << "Enter the value:" << std::endl;
                        if (std::cin >> value) {
                            std::cout << "Now acceleration is " << std::fabs(value) << std::endl;
                            
                            while (true) {
                                std::cout << "Enter time of start for the command:" << std::endl;
                                if (std::cin >> time && time >= 0) {
                                    car->add_command("accelerating", time, value);
                                    break;
                                } else {
                                    std::cout << "Error: not a number or negative value" << std::endl;
                                    std::cin.clear();
                                }
                            }
                        } else {
                            std::cout << "Error: not a number" << std::endl;
                            std::cin.clear();
                        }
                        break;
                    };
                    case 2: {
                        std::cout << "Enter the value:" << std::endl;
                        if (std::cin >> value) {
                            std::cout << "Now acceleration is " << (std::fabs(value) * (-1)) << std::endl;

                            while (true) {
                                std::cout << "Enter time of start for the command:" << std::endl;
                                if (std::cin >> time && time >= 0) {
                                    car->add_command("braking", time, value);
                                    break;
                                } else {
                                    std::cout << "Error: not a number or negative value" << std::endl;
                                    std::cin.clear();
                                }
                            }
                        } else {
                            std::cout << "Error: not a number" << std::endl;
                            std::cin.clear();
                        }
                        break;
                    };
                    case 3: {
                        std::cout << "Enter the value:" << std::endl;
                        if (std::cin >> value) {
                            std::cout << "Angle to turn is " << value << std::endl;

                            while (true) {
                                std::cout << "Enter time of start for the command:" << std::endl;
                                if (std::cin >> time && time >= 0) {
                                    car->add_command("turning", time, value);
                                    break;
                                } else {
                                    std::cout << "Error: not a number or negative value" << std::endl;
                                    std::cin.clear();
                                }
                            }
                        } else {
                            std::cout << "Error: not a number" << std::endl;
                            std::cin.clear();
                        }
                        break;
                    };
                    default: break;
                }
            } else {
                std::cout << "Unknown command" << std::endl;
                std::cin.clear();
            }
        } while (command != 0);
        std::cout << "All commands were added successfully" << std::endl;
    } else {
        std::cout << "No such car in collection" << std::endl;
        std::cin.clear();
    }
}

void Console::calculatePosition() {
    std::string input;
    int time;

    std::cout << "Enter the name of car you want to calculate position of:" << std::endl;
    std::cin >> input;

    if (carCollection.find(input)) {
        auto car = carCollection[input];
        std::cout << "Enter time you want to calculate position at:" << std::endl;
        if (std::cin >> time && time >= 0) {
            auto position = car->calculate_position(time);

            std::cout << "For car " << input << " position at " << time << " is:" << std::endl;
            std::cout << "X:   " << position.first << std::endl;
            std::cout << "Y:   " << position.second << std::endl; 
        } else {
            std::cout << "Incorrect time format" << std::endl;
            std::cin.clear();
        }


    } else {
        std::cout << "No such car in collection" << std::endl;
        std::cin.clear();
    }

}

void Console::showCarList() {
    auto lst = carCollection.carList();

    std::cout << "==========================" << std::endl;

    for (size_t i = 0; i < lst.size(); i++) {
        std::cout << i + 1 << ". " << lst[i] << std::endl;
    }

    std::cout << "==========================" << std::endl;
}

void Console::clearCarList() {
    std::string input;

    std::cout << "You are about to clear collection. Are you sure(y/n)" << std::endl;
    std::cin >> input;
    
    if (input == "y" || input == "Y") {
        carCollection.clear();
        std::cout << "Collection is empty now" << std::endl;
    } else {
        std::cout << "Deleting was denied" << std::endl;
        std::cin.clear();
    }
}

void Console::clearCarCommandQueue() {
    std::string input;

    std::cout << "Enter the name of the car you want to clear command queue of:" << std::endl;
    std::cin >> input;

    if (carCollection.find(input)) {
        auto car = carCollection[input];
        car->clear_queue();

        std::cout << "Command queue of " << input << " is empty now" << std::endl;
    } else {
        std::cout << "No such car in collection" << std::endl;
        std::cin.clear();
    }
}

void Console::saveToFile() {
    std::string input;

    std::cout << "Enter file path: " << std::endl;
    std::cin >> input;

    if (carCollection.saveToFile(input)) {
        std::cout << "Data was saved successfully" << std::endl;
    } else {
        std::cout << "Error occured during process of saving. Make sure your file path is written in right way" << std::endl;
        std::cin.clear();
    }
}

void Console::loadFromFile() {
    std::string input;

    std::cout << "To download collection from file you should know:" << std::endl;
    std::cout << "1. The format for each car(example): CarName [\"turn\", 13, 13.15] [\"brake\", 10, 9.134]" << std::endl;
    std::cout << "You should write name of the car firstly, then commands in [] separating them with space" << std::endl;
    std::cout << "Each command consit of: command name in \" \", integer value - time, float value - value for command" << std::endl;
    std::cout << "2. That after downloading collection from file your current collection would be replaced with it." << std::endl
        << "As consequence you would lost it" << std::endl << "Enter file path: " << std::endl;

    std::cin >> input;
    if (carCollection.loadFromFile(input)) {
        std::cout << "Collection was downloaded successfully" << std::endl;
    } else {
        std::cout << "Error occured during downloading collection from your file" << std::endl;
        std::cin.clear();
    }
    
}