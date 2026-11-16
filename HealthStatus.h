#pragma once
#include <string>
using namespace std;

enum HealthStatus
{
    GOOD,
    MAINTENANCE_NEEDED
};

inline std::string healthStatusToText(HealthStatus status)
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
