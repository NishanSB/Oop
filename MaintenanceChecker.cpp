#include "MaintenanceChecker.h"
#include <stdexcept>
using namespace std;

MaintenanceChecker::MaintenanceChecker(double intervalHours)
{
    if (intervalHours <= 0)
    {
        throw invalid_argument("Interval between service should be more than 0");
    }
    serviceIntervalHours = intervalHours;
}

HealthStatus MaintenanceChecker::check(Component* component, string& reason) const // service interval hours checked the same way for every component
{
    if (component->getFlightHours() >= serviceIntervalHours)
    {
        reason = "Max service interval reached";
        return MAINTENANCE_NEEDED;
    }

    if (component->healthStatus() == MAINTENANCE_NEEDED) // checks health status of any component through polymorphism
    {
        reason = component->getSensor()->getName() + " is not within limits";
        return MAINTENANCE_NEEDED;
    }

    reason = "";
    return GOOD;
}