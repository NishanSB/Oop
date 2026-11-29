#pragma once
#include "HealthStatus.h"
#include "Sensor.h"
#include <string>

using namespace std;

class Component //abstract parent class for the 3 components
{
    private:
    std::string id;
    double flightHours; // hours since maintenance
    Sensor* sensor; //pointer for this component's sensor which is deleted in destrcutor

    public:
    Component(std::string componentId, Sensor* componentSensor);
    virtual ~Component(); // virtual so the monitor can delete any component through a Component*

    std::string getId() const;
    double getFlightHours() const;
    Sensor* getSensor() const;

    virtual void recordFlight(double hours); //virtual so landing gear can count landings
    virtual void resetMaintenance();

    virtual std::string getType() const = 0;
    virtual HealthStatus healthStatus() const = 0;
};

class EngineComponent : public Component //engine checked against max temperature
{
    public:
    EngineComponent(std::string componentId);

    virtual std::string getType() const;
    virtual HealthStatus healthStatus() const;
};


class LandingGearComponent : public Component
{
    private:
    int landings; // one landing per flight

    public:
    LandingGearComponent(std::string componentId);

    int getLandings() const; // const added to prevent changing objects data

    virtual void recordFlight (double hours);
    virtual void resetMaintenance();
    virtual std::string getType() const;
    virtual HealthStatus healthStatus() const; 
};


class PumpComponent : public Component
{
    public:
    PumpComponent(std::string componentId);

    virtual std::string getType() const;
    virtual HealthStatus healthStatus() const;
};