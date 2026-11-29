#include "Component.h"
#include "ComponentMonitor.h"
#include "MaintenanceChecker.h"
#include "Sensor.h"
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;

//Automated unit tests for normal, boundary and erroneous data inputs

int passed = 0; 
int failed = 0;

void check(string testId, string description, string expected, string actual) // compares expected and actual results to determine a PASS or FAIL
{
    if (expected == actual)
    {
        cout << "PASS " << testId << ": " << description << endl;
        passed = passed + 1; 
    }
    else{
        cout << "FAIL " << testId << ": " << description << "(expected " << expected << ", recieved" << actual << ")" << endl;
        failed = failed + 1;
    }
}

void check(string testId, string description, double expected, double actual) //C++ can pick between this and the first one as this one is used for number results
{
    if (expected == actual)
    {
        cout << "PASS " << testId << ": " << description << endl;
        passed = passed + 1; 
    }
    else{
        cout << "FAIL " << testId << ": " << description << "(expected " << expected << ", recieved" << actual << ")" << endl;
        failed = failed + 1;
    }
}

string statusAfter(Component& component, double reading) // sets reading then returns status
{
    try
    {
        component.getSensor()->setValue(reading);
        return healthStatusToText(component.healthStatus());
    }
    catch (invalid_argument& error)
    {
        return "rejected";
    }
}

string testFlight(Component& component, double hours)
{
    try
    {
        component.recordFlight(hours); // records flight and returns wheter it was accpeted or not
        return "accepted";
    }
    catch (invalid_argument& error)
    {
        return "rejected";
    }
}

class TestObserver : public AlertObserver //test observer that counts all the alerts instead of printing them
{
    public:
    int alertsReceived;
    string lastMessage;

    TestObserver()
    {
        alertsReceived = 0;
        lastMessage = "";
    }

    virtual void onAlert(string message)
    {
        alertsReceived = alertsReceived + 1;
        lastMessage = message;
    }
};

int main()
{
    EngineComponent engine("Engine1");
    LandingGearComponent gear("LandingGear1");
    PumpComponent pump("Pump1");

    check("Normal1", "New engine is GOOD", "GOOD", healthStatusToText(engine.healthStatus())); //normal tests
    check("Normal2", "Engine is at 999C", "MAINTENANCE NEEDED", statusAfter(engine, 999));
    check("Normal3", "Pump at 1500psi", "GOOD", statusAfter(pump, 1500));

    LandingGearComponent gear2("LandingGear2");
    gear2.recordFlight(2.5);
    check("Normal4", "Landing gear flight adds hours", 2.5, gear2.getFlightHours());
    check("Normal5", "Landing gear flight adds a landing", 1, gear2.getLandings());

    vector<Component*> list; //each component should run its own getType() through polymorphism
    list.push_back(new EngineComponent("A"));
    list.push_back(new LandingGearComponent("B"));
    list.push_back(new PumpComponent("C"));

    string types = "";
    for (unsigned int i = 0; i < list.size(); i++)
    {
        types = types + list[i]->getType() + ",";
        delete list[i];
    }
    check("Normal6", "getType() through Component pointers", "Engine,Landing gear,Pump,", types); //each component should return its own type through polymorphism, even when stored as a component pointer

    TestObserver test; //using a test observer for the observer pattern                             
    AlertSender sender;
    sender.subscribe(&test);
    ComponentMonitor monitor(500, &sender);
    monitor.addComponent(new EngineComponent("Engine2"));
    monitor.addComponent(new PumpComponent("Pump2"));
    monitor.findComponent("Engine2")->getSensor()->setValue(980); //Only faults the engine   
    monitor.checkAll();
    check("Normal7", "checkAll is sending 1 alert to the observer", 1, test.alertsReceived);

    check("Boundary1", "Engine is exactly 950 C", "GOOD", statusAfter(engine, 950)); // boundary tests
    check("Boundary2", "Engine  is 950.1 C", "MAINTENANCE NEEDED", statusAfter(engine, 950.1));
    check("Boundary3", "Tyre is exactly 150psi", "GOOD", statusAfter(gear, 150));
    check("Boundary4", "Tyre is 250.1 psi", "MAINTENANCE NEEDED", statusAfter(gear, 250.1));
    check("Boundary5", "Pump is exactly 1000psi", "GOOD", statusAfter(pump, 1000));
    check("Boundary6", "Pump is 2000.1 psi", "MAINTENANCE NEEDED", statusAfter(pump, 2000.1));

    LandingGearComponent gear3("LandingGear3");
    for (int i = 0; i < 1999; i++)
    {
        gear3.recordFlight(0.1);
    }
    check("Boundary7", "1999 landings", "GOOD", healthStatusToText(gear3.healthStatus()));


    check("Erroneous1", "Engine is reading 1001 C which is above sensor limit", "rejected", statusAfter(engine, 1001)); //erroneous test cases
    check("Erroneous2", "Flight is 0 hours", "rejected", testFlight(engine, 0));
    check("Erroneous3", "Flight is 20.1 hours", "rejected", testFlight(engine, 20.1));

    string result = "accepted";
    try { EngineComponent badEngine(""); }
    catch (invalid_argument& error) { result = "rejected"; }
    check("Erroneous4", "Component has an empty ID", "rejected", result);

    result = "accepted";
    try { monitor.addComponent(new EngineComponent("Engine2")); }
    catch (invalid_argument& error) { result = "rejected"; }
    check("Erroneous5", "Duplicate ID", "rejected", result);

    result = "accepted";
    try { MaintenanceChecker badChecker(0); }
    catch (invalid_argument& error) { result = "rejected"; }
    check("Erroneous6", "Service interval as 0", "rejected", result);

    cout << endl << passed << " passed, " << failed << " failed" << endl;
    return 0; // finshing exit code signals a correct run
}

