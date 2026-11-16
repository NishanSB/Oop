#pragma once
#include "Alerts.h"
#include "Component.h"
#include "MaintenanceChecker.h"
#include <string>
#include <vector>
using namespace std;

class ComponentMonitor
{
    private:
    std::vector<Component*> components;
    MaintenanceChecker checker;
    AlertSender* sender;

    public:
    ComponentMonitor(double serviceIntervalHours, AlertSender* alertSender);
    ~ComponentMonitor();

    void addComponent(Component* newComponent);
    Component* findComponent(std::string id) const;
    int getCount() const;
    void checkComponent(Component* component);

    void recordFlight(double hours);
    int checkAll();
    void showAll() const;
};