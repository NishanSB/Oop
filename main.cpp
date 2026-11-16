#include "Alerts.h"
#include "Component.h"
#include "ComponentMonitor.h"
#include "MaintenanceChecker.h"
#include "Sensor.h"
#include <iostream>
#include <stdexcept>
#include <string>
using namespace std;

double readNumber(string question)
{
    double number;
    string restOfLine;

    while (true)
    {
        cout << question;
        cin >> number;

        if (cin.eof())
        {
            throw runtime_error("Input ended");
        }

        bool gotNumber = true;
        if (cin.fail())
        {
            gotNumber = false;
            cin.clear();
        }

        getline(cin, restOfLine);
        if (gotNumber == true && restOfLine == "")
        {
            return number;
        }
        cout << "Enter a number" << endl;
    }
}

string readText(string question)
{
    string text = "";
    while (text == "")
    {
        cout << question;
        if (!getline(cin,text))
        {
            throw runtime_error("Input ended");
        }
    }
    return text;
}

Component* askForComponent(ComponentMonitor& monitor)
{
    string id = readText("Component ID: ");
    Component* component = monitor.findComponent(id);
    if (component == nullptr)
    {
        throw invalid_argument("No component with ID (" + id + ").");
    }
    return component;
}

void showMenu()
{
    cout << endl;
    cout << "1. Add component" << endl;
    cout << "2. Update sensor reading" << endl;
    cout << "3. Record flight" << endl;
    cout << "4. Record maintenance" << endl;
    cout << "5. Show all components to check" << endl;
    cout << "6. Show alerts log" << endl;
    cout << "7. Exit" << endl;
}

int main()
{
    DisplayNotification display;
    EmailNotification email("acms@gmail.com");
    LogNotification log;

    AlertSender sender;
    sender.subscribe(&display);
    sender.subscribe(&email);
    sender.subscribe(&log);

    ComponentMonitor monitor(500, &sender);

    bool running = true;
    while (running == true)
    {
        showMenu(); // forgot brackets so it was never called
        try
        {
            double option = readNumber("Choose Option 1-7: ");

            if (option == 1)
            {
                double type = readNumber("Type (1 = Engine, 2 = Landing Gear, 3 = Pump): ");
                if (type != 1 && type != 2 && type != 3) // had a semi colon at the end so didnt crashed but caused incorrect funcitonality
                {
                    throw invalid_argument("Type must be either 1, 2 or 3");
                }

                string id = readText("Component ID: ");

                if (type == 1)
                {
                    monitor.addComponent(new EngineComponent(id));
                }
                else if (type == 2)
                {
                    monitor.addComponent(new LandingGearComponent(id));
                }
                else
                {
                    monitor.addComponent(new PumpComponent(id));
                }
                cout << "Component " << id << " added" << endl;
            }
            else if (option == 2)
            {
                Component* component = askForComponent(monitor);
                Sensor* sensor = component->getSensor();
                monitor.checkComponent(component);

                double newValue = readNumber("New " + sensor->getName() + " (" + sensor->getUnit() + "): ");
                sensor->setValue(newValue);
                cout << "reading updated" << endl;
            }
            else if (option == 3)
            {
                double hours = readNumber("Flight length (hours): ");
                monitor.recordFlight(hours);
                cout << "Flight recorded for " << monitor.getCount() << "components" << endl;
            }
            else if (option == 4)
            {
                Component* component = askForComponent(monitor);
                component->resetMaintenance();
                cout << "Maintenance recorded for " << component->getId() << "." << endl;
            }
            else if (option == 5)
            {
                monitor.showAll();
                int needMaintenance = monitor.checkAll();
                cout << needMaintenance << " of " << monitor.getCount() << " components need maintenance" << endl;
            }
            else if (option == 6)
            {
                log.showLog();
            }
            else if (option == 7)
            {
                running = false;
            }
            else
            {
                cout << "Choose between 1 and 7" << endl;
            }
        }
        catch (invalid_argument& error)
        {
            cout << "Error: " << error.what() << endl;
        }
        catch (runtime_error& error)
        {
            running = false;
        }
    }
    cout << "closing" << endl;
    return 0;
}