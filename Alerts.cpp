#include "Alerts.h"
#include <iostream>
#include <stdexcept>
using namespace std;

AlertObserver::~AlertObserver()
{
}

void DisplayNotification::onAlert(string message)
{
    cout << "Alert: " << message << endl;
}

void LogNotification::onAlert(string message)
{
    log.push_back(message);
}

int LogNotification::getAlertCount() const
{
    return log.size();
}

void LogNotification::showLog() const
{
    if (log.size() == 0)
    {
        cout << "No alerts recorded" << endl;
    }
    for (unsigned int i = 0; i < log.size(); i++)
    {
        cout << i + 1 << ". " <<log[i] << endl;
    }
}


EmailNotification::EmailNotification(string address)
{
    emailAddress = address;
    emailsSent = 0;
}

void EmailNotification::onAlert(string message)
{
    cout << "email to " << emailAddress <<" :" << message << endl;
    emailsSent = emailsSent + 1;
}

int EmailNotification::getEmailsSent() const
{
    return emailsSent;
}


void AlertSender::subscribe(AlertObserver* observer)
{
    if (observer == nullptr)
    {
        throw invalid_argument("Observer cant be empty");
    }
    observers.push_back(observer);
}

void AlertSender::send(string message)
{
    for (unsigned int i = 0; i < observers.size(); i++) //observers are sent messages in the order that they subscribed
    {
        observers[i]->onAlert(message);
    }
}



