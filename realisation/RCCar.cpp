#include "RCCar.h"
#include <cmath>
#include <sstream>
#include <iostream>
#include <iomanip>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

RCCar::RCCar() : Car() {
    command = "no command";
    set_start_time(0);
}

RCCar::RCCar(float speed, float speedup, float angle, float x_coord, float y_coord) : 
    Car(speed, speedup, angle, x_coord, y_coord) {
        command = "no command";
        set_start_time(0);
    }

RCCar::RCCar(const RCCar& other) : Car(other), start_time(other.start_time), command(other.command) {}

void RCCar::turn(float angle, int time) {
    float start_angle, norm_angle;
    start_angle = get_angle();
    norm_angle = std::fmod(start_angle + angle, 360.0);
    set_angle(norm_angle);
    set_start_time(time);
    set_command("turning");
}

void RCCar::accelerate(float acceleration, int time) {
    acceleration = std::fabs(acceleration);
    set_speedup(acceleration);
    set_start_time(time);
    set_command("accelerating");
}

void RCCar::brake(float acceleration, int time) {
    acceleration = (-1) * std::fabs(acceleration);
    set_speedup(acceleration);
    set_start_time(time);
    set_command("braking");
}

void RCCar::set_start_time(int time_to_set) {
    start_time = time_to_set;
}

void RCCar::set_command(std::string command_to_set) {
    command = command_to_set;
}

std::string RCCar::get_command() const {
    return command;
}

int RCCar::get_start_time() const {
    return start_time;
}

void RCCar::clear_queue() {
    while (!commands.empty()) {
        commands.pop();
    }
}

void RCCar::add_command(const std::string com, int time, float value) {
    commands.push({com, time, value});
}

void RCCar::calculate_x(int time) {
    float new_x = (get_speed() * time + get_speedup() * time * time / 2) * (std::cos(get_angle() * M_PI / 180.0));
    set_x(new_x + get_x());
}

void RCCar::calculate_y(int time) {
    float new_y = (get_speed() * time + get_speedup() * time * time / 2) * (std::sin(get_angle() * M_PI / 180.0));
    set_y(new_y + get_y());
    set_speed(get_speed() + time * get_speedup());
}

std::pair<float, float> RCCar::calculate_position(int time) {
    float initial_x = get_x();
    float initial_y = get_y();
    float initial_speed = get_speed();
    float initial_speedup = get_speedup();
    float initial_angle = get_angle();

    int cur_time_point = 0, next_time_point;
    auto commands_twin = commands;
    std::string cur_command;

    while (true) {
        if (!commands_twin.empty()) {
            next_time_point = std::get<1>(commands_twin.front());
            cur_command = std::get<0>(commands_twin.front());

            if (time > next_time_point) {
                calculate_x(next_time_point - cur_time_point);
                calculate_y(next_time_point - cur_time_point);
            } else {
                calculate_x(time - cur_time_point);
                calculate_y(time - cur_time_point);

                std::pair<float, float> res = std::make_pair(get_x(), get_y());
                set_x(initial_x);
                set_y(initial_y);
                set_speed(initial_speed);
                set_speedup(initial_speedup);
                set_angle(initial_angle);

                return res;
            }

            if (cur_command == "turning") {
                turn(std::get<2>(commands_twin.front()), std::get<1>(commands_twin.front()));
            } else if (cur_command == "accelerating") {
                accelerate(std::get<2>(commands_twin.front()), std::get<1>(commands_twin.front()));
            } else if (cur_command == "braking") {
                brake(std::get<2>(commands_twin.front()), std::get<1>(commands_twin.front()));
            }

            cur_time_point = next_time_point;
            commands_twin.pop();
        } else {
            calculate_x(time - cur_time_point);
            calculate_y(time - cur_time_point);

            std::pair<float, float> res = std::make_pair(get_x(), get_y());
            set_x(initial_x);
            set_y(initial_y);
            set_speed(initial_speed);
            set_speedup(initial_speedup);
            set_angle(initial_angle);

            return res;
        }
    }
}

bool RCCar::check_command_queue() const {
    if (commands.empty()) {
        return true;
    }

    auto commands_twin = commands;
    int start_time = std::get<1>(commands_twin.front());
    int cur_time;

    commands_twin.pop();

    while(!commands_twin.empty()) {
        cur_time = std::get<1>(commands_twin.front());

        if (cur_time < start_time) {
            return false;
        }

        start_time = cur_time;
        commands_twin.pop();
    }

    return true;
}

void RCCar::print_current_queue() const {
    std::cout << std::string(70, '-') << std::endl;
    std::cout << std::left << std::setw(20) << "Command" << std::setw(40) << "Start time" << std::setw(60) << "Value" << std::endl;
    std::cout << std::string(70, '-') << std::endl;

    auto commands_twin = commands;

    while (!commands_twin.empty()) {
        std::cout << std::setw(20) << std::get<0>(commands_twin.front()) << std::setw(40) << std::get<1>(commands_twin.front()) << std::setw(60) << std::get<2>(commands_twin.front()) << std::endl;
        commands_twin.pop();
    }
    std::cout << std::string(70, '-') << std::endl;
}

void RCCar::writeQueue(std::ostream& os) const {
    auto commands_twin = commands;

    while(!commands_twin.empty()) {
        auto comd = commands_twin.front();
        os << " [\"" << std::get<0>(comd) << "\", "
            << std::get<1>(comd) << ", "
            << std::get<2>(comd) << "]";
        commands_twin.pop();
    }
}

bool RCCar::operator==(const RCCar& other) {
    return Car::operator==(other) && command == other.command && start_time == other.start_time;
}

ClassType RCCar::identify() const {
    return ClassType::RCCar;
}
