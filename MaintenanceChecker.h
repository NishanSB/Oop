#pragma once
#include "Component.h"
#include "HealthStatus.h"
#include <string>

class MaintenanceChecker
{
    private:
    double serviceIntervalHours;

    public:
    MaintenanceChecker(double intervalHours);
    HealthStatus check(Component* component, std::string& reason) const;
};