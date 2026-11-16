#include "Component.h"
#include <stdexcept>
using namespace std;

const double EngineMaxTemp = 950;
const double TyreMinPressure = 150;
const double TyreMaxPressure = 250;
const int MaxLandings = 2000;
const double PumpMinPressure = 1000;
const double PumpMaxPressure = 2000;

Component::Component(string componentId, Sensor* componentSensor)
{
    if (componentId == "")
    {
        delete componentSensor;
        throw invalid_argument("Comoponent Id can't be empty");
    }
    id = componentId;
    flightHours = 0;
    sensor = componentSensor; // was sensor - componentSensor which caused a crash
}

Component::~Component()
{
    delete sensor;
}

string Component::getId() const
{
    return id;
}

double Component::getFlightHours() const
{
    return flightHours;
}

Sensor* Component::getSensor() const
{
    return sensor;
}

void Component::recordFlight(double hours)
{
    if (hours <= 0 or hours > 20)
    {
        throw invalid_argument("Flight hours shoould be more than 0 and less than 21");
    }
    flightHours = flightHours + hours;
}

void Component::resetMaintenance()
{
    flightHours = 0;
}


EngineComponent::EngineComponent(string componentId)
:Component(componentId, new TemperatureSensor("Engine temperature", 200))
{
}

string EngineComponent::getType() const
{
    return "Engine";
}

HealthStatus EngineComponent::healthStatus() const
{
    if (getSensor()->read() > EngineMaxTemp)
    {
        return MAINTENANCE_NEEDED;
    }
    else
    {
        return GOOD;
    }
}

LandingGearComponent::LandingGearComponent(string componentId)
:Component(componentId, new PressureSensor("Tyre Pressure", 400, 200))
{
    landings = 0;
}

int LandingGearComponent::getLandings() const
{
    return landings;
}

void LandingGearComponent::recordFlight(double hours)
{
    Component::recordFlight(hours);
    landings = landings + 1;
}

void LandingGearComponent::resetMaintenance()
{
    Component::resetMaintenance();
    landings = 0;
}

string LandingGearComponent::getType() const
{
    return "Landing gear";
}

HealthStatus LandingGearComponent::healthStatus() const
{
    double pressure = getSensor()->read();
    if (pressure < TyreMinPressure or pressure > TyreMaxPressure or landings >= MaxLandings)
    {
        return MAINTENANCE_NEEDED;
    }
    else
    {
        return GOOD;
    }
}


PumpComponent::PumpComponent(string componentId)
:Component(componentId, new PressureSensor("Hydraulics pressure", 3000, 1000)) // had 2000 as max when that is the boundary. needed a value outside boundary so replaced with 3000
{
}

string PumpComponent::getType() const
{
    return "Pump";
}

HealthStatus PumpComponent::healthStatus() const
{
    double pressure = getSensor()->read();
    if (pressure < PumpMinPressure or pressure > PumpMaxPressure)
    {
        return MAINTENANCE_NEEDED;
    }
    else
    {
        return GOOD;
    }
}