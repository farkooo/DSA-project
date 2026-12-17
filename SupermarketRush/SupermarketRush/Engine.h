#pragma once
#include "InputData.h"
#include "EventTypes.h"
#include "PriorityQueue.h"
#include "TransactionHistory.h"
#include "DoneCustomers.h"
#include <sstream>

class Engine
{
    InputData& data;
    Simulation& sim;
    PriorityQueue<Customer*> express;
    DoublyLinkedList<Customer*> customers;
    RegularQueue beforeOpening;
    TransactionHistory history;
    Statistics stats;
    DoneCustomers done;
    Transaction** pending;
    Customer** walking;
    int* arrival;
    int n;
    std::ostringstream log, reports;

    std::string transactionPanelText() const;
    std::string statisticsPanelText() const;
    void handleCustomer(Event* event);
    void handleProduct(Event* event);
    void undo();
    void switchLanes();
    void sortReport(SortEvent* event);
    bool reserved(int i) const { return walking[i] != nullptr; }

public:
    explicit Engine(InputData& input);
    ~Engine();
    bool enqueueRegularCustomer(Customer* c);
    bool enqueueExpressCustomer(Customer* c);
    bool hasWaitingCustomers() const;
    void autoEscalate();
    void beginCheckout(int index, Customer* customer);
    void assignCustomers();
    void finishServices();
    void processEventsAt(int time);
    bool isFinished() const;
    void step();
    void run(bool interactive);
    void writeOutput(std::ostream& out);
    std::string snapshot() const;
    void showWindow();
};
