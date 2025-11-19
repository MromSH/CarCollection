#include "Car.h"

Car::Car() {
    car_speed = 0;
    car_speedup = 0;
    car_angle = 0;
    car_x_coord = 0;
    car_y_coord = 0;
}

Car::Car(float speed, float speedup, float angle, float x_coord, float y_coord) {
    set_speed(speed);
    set_speedup(speedup);
    set_angle(angle);
    set_x(x_coord);
    set_y(y_coord);
}

Car::Car(const Car& other) {
    car_speed = other.car_speed;
    car_speedup = other.car_speedup;
    car_angle = other.car_angle;
    car_x_coord = other.car_x_coord;
    car_y_coord = other.car_y_coord;
}

void Car::set_speed(float speed) {
    car_speed = speed;
}

void Car::set_speedup(float speedup) {
    car_speedup = speedup;
}

void Car::set_angle(float angle) {
    car_angle = angle;
}

void Car::set_x(float x_coord) {
    car_x_coord = x_coord;
}

void Car::set_y(float y_coord) {
    car_y_coord = y_coord;
}

float Car::get_speed() const {
    return car_speed;
}

float Car::get_speedup() const {
    return car_speedup;
}

float Car::get_angle() const {
    return car_angle;
}

float Car::get_x() const {
    return car_x_coord;
}

float Car::get_y() const {
    return car_y_coord;
}

bool Car::operator==(const Car& other) {
    return car_speed == other.car_speed &&
        car_speedup == other.car_speedup &&
        car_angle == other.car_angle &&
        car_x_coord == other.car_x_coord &&
        car_y_coord == other.car_y_coord;
}

ClassType Car::identify() const {
    return ClassType::Car;
}