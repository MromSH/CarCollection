#ifndef LAB1
#define LAB1

enum class ClassType {
    Car, RCCar
};

class Car {
    protected:
        float car_speed, car_speedup, car_angle, car_x_coord, car_y_coord;
        
    public: 
        Car();
        Car(float speed, float speedup, float angle, float x_coord, float y_coord);
        Car(const Car& other);

        void set_speed(float speed);
        void set_speedup(float speedup);
        void set_angle(float angle);
        void set_x(float x_coord);
        void set_y(float y_coord);

        float get_speed() const;
        float get_speedup() const;
        float get_angle() const;
        float get_x() const;
        float get_y() const;

        bool operator==(const Car& other);
    
        virtual ClassType identify() const;
};

#endif 