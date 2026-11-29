#pragma once
#include "Component.h"
#include "HealthStatus.h"
#include <string>

class MaintenanceChecker // decides if component needs maintenance. Kept sepearate from component for single responsibility
{
    private:
    double serviceIntervalHours; //flight hours allowed between services

    public:
    MaintenanceChecker(double intervalHours);
    HealthStatus check(Component* component, std::string& reason) const; //reason is filled in by the variable directly and not a copy so the same place in memory
};