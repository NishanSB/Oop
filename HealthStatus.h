#pragma once
#include <string>
using namespace std;

enum HealthStatus //Two possible states the component can be in health wise
{
    GOOD,
    MAINTENANCE_NEEDED
};

inline std::string healthStatusToText(HealthStatus status) // returns the text form of the enum for menu and tests
{
    if (status == GOOD)
    {
        return "GOOD";
    }
    else
    {
        return "MAINTENANCE NEEDED";
    }
}
