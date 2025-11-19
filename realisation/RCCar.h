#ifndef LAB3
#define LAB3

#include "Car.h"
#include <string>
#include <queue>
#include <tuple>

class RCCar : public Car {

    private:
        int start_time;
        std::string command;
        std::queue<std::tuple<std::string, int, float>> commands;
    public:
        RCCar();
        RCCar(float speed, float speedup, float angle, float x_coord, float y_coord);
        RCCar(const RCCar& other);

        void turn(float angle, int time);
        void accelerate(float acceleration, int time);
        void brake(float acceleration, int time);

        int get_start_time() const;
        std::string get_command() const;

        void set_start_time(int time_to_set);
        void set_command(std::string command_to_set);

        void clear_queue();
        void add_command(const std::string com, int time, float value);

        std::pair<float, float> calculate_position(int time);

        void print_current_queue() const;

        void calculate_x(int time);
        void calculate_y(int time);

        void writeQueue(std::ostream& os) const;

        bool check_command_queue() const;
        bool operator==(const RCCar& other);

        ClassType identify() const override;
};

#endif