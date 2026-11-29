#pragma once
#include <string>
using namespace std;

class Sensor //abstract base class
{
    private: //name and lowest and highest possible values
    std::string name;
    double minValue; 
    double maxValue;
    
    protected:
    double value;

    public:
    Sensor(std::string sensorName, double lowest, double highest, double startingValue);
    virtual ~Sensor(); //virutal so deleting through a Sensor* also runs the child destructor

    std::string getName() const;

    void setValue(double newValue); // only way to change the value

    virtual double read() const = 0;
    virtual std::string getUnit() const = 0;
};

class TemperatureSensor : public Sensor //first child sender
{
    public:
    TemperatureSensor(std::string sensorName, double startValue);

    virtual double read() const;
    virtual std::string getUnit() const;
};

class PressureSensor : public Sensor //second child sensor
{
    public:
    PressureSensor(std::string sensorName, double highest, double startValue);

    virtual double read() const;
    virtual std::string getUnit() const;
};