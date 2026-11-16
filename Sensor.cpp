#include "Sensor.h"
#include <stdexcept>
#include <string>
using namespace std;

Sensor::Sensor(string sensorName, double lowest, double highest, double startingValue)
{
    name = sensorName;
    minValue = lowest;
    maxValue = highest;
    value = 0;
    setValue(startingValue);
}

Sensor::~Sensor()
{
} //needs curly brackets as it is virtual

string Sensor::getName() const
{
    return name;
}

void Sensor::setValue(double newValue)
{
    if (newValue < minValue or newValue > maxValue)
    {
        throw invalid_argument(name + "value is out of range");
    }
    value = newValue;
}


TemperatureSensor::TemperatureSensor(string sensorName, double startingValue)
: Sensor(sensorName, -50, 1000, startingValue)
{
}

double TemperatureSensor::read() const
{
    return value;
}

string TemperatureSensor::getUnit() const
{
    return "C";
}


PressureSensor::PressureSensor(string sensorName, double highest, double startingValue)
: Sensor(sensorName, 0, highest, startingValue)
{
}

double PressureSensor::read() const
{
    return value;
}

string PressureSensor::getUnit() const 
{
    return "psi";
}