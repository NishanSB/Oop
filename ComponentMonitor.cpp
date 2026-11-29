#include "ComponentMonitor.h"
#include <iostream>
#include <stdexcept>
using namespace std;

ComponentMonitor::ComponentMonitor(double serviceIntervalHours, AlertSender* alertSender)
:checker(serviceIntervalHours) //checker has no constructor so its is set here
{
    sender = alertSender;
}

ComponentMonitor::~ComponentMonitor() //monitor has components so it to free up memory
{
    for (unsigned int i = 0; i < components.size(); i++)
    {
        delete components[i];
    }
}

void ComponentMonitor::addComponent(Component* newComponent)
{
    if (newComponent == nullptr)
    {
        throw invalid_argument("Component can't be empty");
    }
    if (findComponent(newComponent->getId()) != nullptr)
    {
        string id = newComponent->getId(); // copies ID before deleting to use for message to user
        delete newComponent; // waste of memory so deleted
        throw invalid_argument("ID (" + id+ ") is already being used");
    }
    components.push_back(newComponent);
}

Component* ComponentMonitor::findComponent(string id) const
{
    for (unsigned int i = 0; i < components.size(); i++)
    {
        if (components[i]->getId() == id)
        {
            return components[i];
        }
    }
    return nullptr;
}

int ComponentMonitor::getCount() const
{
    return components.size();
}

void ComponentMonitor::recordFlight(double hours) // flight applies to all components
{
    for (unsigned int i = 0; i < components.size(); i++)
    {
        components[i]->recordFlight(hours);
    }
}

int ComponentMonitor::checkAll()
{
    int count = 0;
    for (unsigned int i = 0; i < components.size(); i++)
    {
        string reason;
        if (checker.check(components[i], reason) == MAINTENANCE_NEEDED)
        {
            string message = components[i]->getId() + " (" + components[i]->getType() + ") needs maintenance: " + reason;
            sender->send(message);
            count = count + 1;
        }
    }
    return count;
}

void ComponentMonitor::showAll() const // only displays and does not send alerts
{
    if (components.size() == 0)
    {
        cout << "No components added yet" << endl;
    }
    for (unsigned int i = 0; i < components.size(); i++)
    {
        Component* c = components[i];
        Sensor* s = c->getSensor();
        string reason;
        HealthStatus status = checker.check(c, reason);

        cout << c->getId() << " . " << c->getType() << " . " << s->getName() << ": " << s->read() << " " << s->getUnit() << " . " << "Flight Hours: "
        << c->getFlightHours() << " . " << healthStatusToText(status) << endl;
    }
}

void ComponentMonitor::checkComponent(Component* component)
{
    string reason;
    if (checker.check(component, reason) == MAINTENANCE_NEEDED)
    {
        string message = component->getId() + " (" + component->getType() + ") needs maintenance: " + reason;
        sender->send(message);
    }
}