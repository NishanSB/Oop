#pragma once
#include "Alerts.h"
#include "Component.h"
#include "MaintenanceChecker.h"
#include <string>
#include <vector>
using namespace std;

class ComponentMonitor //holds all components, records flights and sends alerts
{
    private:
    std::vector<Component*> components; //pointers so the childs overrides are used and managed
    MaintenanceChecker checker;
    AlertSender* sender; //created in main

    public:
    ComponentMonitor(double serviceIntervalHours, AlertSender* alertSender);
    ~ComponentMonitor();

    void addComponent(Component* newComponent);
    Component* findComponent(std::string id) const; //returns null pointer is ID is not found
    int getCount() const;
    void checkComponent(Component* component); //checks component and sends alert if needed

    void recordFlight(double hours);
    int checkAll(); //shows how many components need maintenance
    void showAll() const;
};