#pragma once
#include <string>
#include <vector>
using namespace std;

class AlertObserver //interface for anything that receives alerts
{
    public:
    virtual ~AlertObserver();
    virtual void onAlert(std::string message) = 0;
};

class DisplayNotification : public AlertObserver 
{
    public:
    virtual void onAlert(std::string message); //prints alert on screen for user
};


class LogNotification : public AlertObserver
{
    private:
    std::vector<std::string> log; //logs notificaiton in logs

    public:
    virtual void onAlert(std::string message);
    int getAlertCount() const;
    void showLog() const;
};

class EmailNotification : public AlertObserver //prototype email sender to follow UML diagram. Prints what would be emailed for now
{
    private:
    std::string emailAddress;
    int emailsSent;

    public:
    EmailNotification(std::string address);
    virtual void onAlert(std::string message);
    int getEmailsSent() const;
};

class AlertSender
{
    private:
    std::vector<AlertObserver*> observers; //sends alerts to all subscribed observers

    public:
    void subscribe(AlertObserver* observer);
    void send(std::string message);
};