#pragma once
#include <string>
using namespace std;

class Sensor
{
    private:
    std::string name;
    double minValue;
    double maxValue;
    
    protected:
    double value;

    public:
    Sensor(std::string sensorName, double lowest, double highest, double startingValue);
    virtual ~Sensor(); //needs to be destructor to delete through sensor

    std::string getName() const;

    void setValue(double newValue);

    virtual double read() const = 0;
    virtual std::string getUnit() const = 0;
};

class TemperatureSensor : public Sensor
{
    public:
    TemperatureSensor(std::string sensorName, double startValue);

    virtual double read() const;
    virtual std::string getUnit() const;
};

class PressureSensor : public Sensor
{
    public:
    PressureSensor(std::string sensorName, double highest, double startValue);

    virtual double read() const;
    virtual std::string getUnit() const;
};