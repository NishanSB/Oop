#pragma once
#include <string>
#include <vector>
using namespace std;

class AlertObserver
{
    public:
    virtual ~AlertObserver();
    virtual void onAlert(std::string message) = 0;
};

class DisplayNotification : public AlertObserver
{
    public:
    virtual void onAlert(std::string message);
};


class LogNotification : public AlertObserver
{
    private:
    std::vector<std::string> log;

    public:
    virtual void onAlert(std::string message);
    int getAlertCount() const;
    void showLog() const;
};

class EmailNotification : public AlertObserver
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
    std::vector<AlertObserver*> observers;

    public:
    void subscribe(AlertObserver* observer);
    void send(std::string message);
};