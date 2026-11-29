#include "Sensor.h"
#include <stdexcept>
#include <string>
using namespace std;

Sensor::Sensor(string sensorName, double lowest, double highest, double startingValue)// validation for sensor readings and units for each sensor type
{
    name = sensorName;
    minValue = lowest;
    maxValue = highest;
    value = 0;
    setValue(startingValue); //starting value goes through check
}

Sensor::~Sensor()
{
} //needs curly brackets as it is virtual

string Sensor::getName() const
{
    return name;
}

void Sensor::setValue(double newValue) //the check for starting value
{
    if (newValue < minValue or newValue > maxValue)
    {
        throw invalid_argument(name + "value is out of range");
    }
    value = newValue;
}


TemperatureSensor::TemperatureSensor(string sensorName, double startingValue)
: Sensor(sensorName, -50, 1000, startingValue) // -50 to 1000 degrees celsius is range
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
: Sensor(sensorName, 0, highest, startingValue) //pressure cannot go below 0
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