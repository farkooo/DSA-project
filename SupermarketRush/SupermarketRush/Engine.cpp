#include "Engine.h"
using namespace std;

Engine::Engine(InputData& input) : data(input), sim(input.getSimulation())
{
    n = sim.getCounterCount();
    pending = new Transaction*[n]{};
    walking = new Customer*[n]{};
    arrival = new int[n]{};
    for (int i = 0; i < n; ++i)
        stats.recordCounter(sim.getCounter(i)->getType() == CounterType::Express);
}

Engine::~Engine()
{
    for (int i = 0; i < n; ++i) delete pending[i];
    delete[] pending;
    delete[] walking;
    delete[] arrival;
    for (auto p = customers.getHead(); p; p = p->next) delete p->value;
}

bool Engine::enqueueRegularCustomer(Customer* c)
{
    if (!c) return false;
    Counter* best = sim.selectRegularCounter();
    if (!best) {
        beforeOpening.enqueue(c);
        return true;
    }
    best->getRegularQueue().enqueue(c);
    return true;
}

bool Engine::enqueueExpressCustomer(Customer* c)
{
    if (!c) return false;
    c->setType(CustomerType::Express);
    express.enqueue(c);
    return true;
}

bool Engine::hasWaitingCustomers() const
{
    if (!beforeOpening.isEmpty() || !express.isEmpty()) return true;
    for (int i = 0; i < n; ++i)
        if (reserved(i) || !sim.getCounter(i)->getRegularQueue().isEmpty()) return true;
    return false;
}

void Engine::handleCustomer(Event* event)
{
    if (event->getType() == EventType::CheckIn) {
        auto e = static_cast<CheckInEvent*>(event);
        bool fast = e->getCustomerType() == 'E';
        auto type = fast ? CustomerType::Express : CustomerType::Regular;
        Customer* c = new Customer(e->getCustomerId(), type, e->getTimestamp());
        customers.append(c);
        for (auto p = e->getCart().getHead(); p; p = p->next)
            c->addCartLine(p->value.productId, p->value.quantity);
        stats.recordCheckIn(fast);
        if (fast) enqueueExpressCustomer(c);
        else enqueueRegularCustomer(c);
        return;
    }
    bool leave = event->getType() == EventType::Leave;
    int id = leave ? static_cast<LeaveEvent*>(event)->getCustomerId()
                   : static_cast<UrgentEvent*>(event)->getCustomerId();
    for (auto p = customers.getHead(); p; p = p->next) {
        Customer* c = p->value;
        if (c->getId() != id || c->getStatus() != CustomerStatus::Waiting) continue;
        if (c->getType() == CustomerType::Express) {
            if (!leave) return;
            express.removeById(id);
        } else {
            beforeOpening.removeById(id);
            for (int i = 0; i < n; ++i) {
                if (walking[i] == c) {
                    walking[i] = nullptr;
                    sim.getCounter(i)->reserveForWalk(false);
                }
                sim.getCounter(i)->getRegularQueue().removeById(id);
            }
        }
        if (leave) {
            c->setStatus(CustomerStatus::Left);
            stats.recordLeft();
        } else enqueueExpressCustomer(c);
        return;
    }
}

void Engine::autoEscalate()
{
    for (int i = 0; i < n; ++i) {
        Customer* c = walking[i];
        if (c && sim.getCurrentTime() - c->getCheckInTime() > sim.getAutoEscalationTime()) {
            walking[i] = nullptr;
            sim.getCounter(i)->reserveForWalk(false);
            c->setIsAutoEscalated(true);
            stats.recordAutoEscalation();
            enqueueExpressCustomer(c);
        }
    }
    // FIFO arrival order means only a prefix can be overdue.
    for (int i = -1; i < n; ++i) {
        RegularQueue& q = i < 0 ? beforeOpening : sim.getCounter(i)->getRegularQueue();
        while (!q.isEmpty()) {
            Customer* c = q.peek();
            if (sim.getCurrentTime() - c->getCheckInTime() <= sim.getAutoEscalationTime()) break;
            c->setIsAutoEscalated(true);
            stats.recordAutoEscalation();
            enqueueExpressCustomer(q.dequeue());
        }
    }
}

void Engine::beginCheckout(int index, Customer* c)
{
    Counter* counter = sim.getCounter(index);
    if (!counter || !counter->isAvailable() || !c || reserved(index)) return;
    int accepted = 0;
    // Keep accepted prices and quantities until the transaction is committed.
    Transaction* bill = new Transaction(c->getId(), c, counter->getId());
    for (auto p = c->getCart().getHead(); p; p = p->next) {
        Product* product = data.getCatalogue().findById(p->value.productId);
        if (!product) continue;
        int units = p->value.quantity;
        if (units > product->getStock()) units = product->getStock();
        if (units == 0) continue;
        product->setStock(product->getStock() - units);
        bill->addLine(product->getId(), units, product->getUnitPrice());
        accepted += units;
    }
    stats.addRejectedUnits(c->getTotalRequestedItems() - accepted);
    if (accepted == 0) {
        c->setStatus(CustomerStatus::Unserved);
        stats.recordUnserved();
        delete bill;
        return;
    }
    int time = sim.getCurrentTime();
    int duration = sim.calculateServiceTime(accepted, counter->getType());
    counter->startService(c, time, duration);
    pending[index] = bill;
    c->setAssignedCounterId(counter->getId());
    c->setWaitTime(time - c->getCheckInTime());
    c->setServiceTime(duration);
    c->setFinishTime(counter->getFinishTime());
    c->setAcceptedItems(accepted);
    c->setBillTotal(bill->getBillTotal());
    c->setStatus(CustomerStatus::InService);
}

void Engine::finishServices()
{
    for (int i = 0; i < n; ++i) {
        Customer* c = sim.finishServiceAtCounter(i, sim.getCurrentTime());
        if (!c) continue;
        c->setStatus(CustomerStatus::Done);
        history.commit(pending[i], sim.getCurrentTime(), stats);
        pending[i] = nullptr;
        done.add(c);
        stats.recordServed(c->getWaitTime(), c->getServiceTime());
    }
}

void Engine::assignCustomers()
{
    int time = sim.getCurrentTime();
    for (int i = 0; i < n; ++i) {
        if (reserved(i) && arrival[i] <= time) {
            Customer* c = walking[i];
            sim.getCounter(i)->reserveForWalk(false);
            walking[i] = nullptr;
            beginCheckout(i, c);
        }
    }
    for (auto type : {CounterType::Express, CounterType::Standard}) {
        for (int i = 0; i < n; ++i) {
            Counter* counter = sim.getCounter(i);
            if (reserved(i) || counter->getType() != type) continue;
            while (counter->isAvailable() && !express.isEmpty())
                beginCheckout(i, express.dequeue());
        }
    }
    for (int i = 0; i < n; ++i) {
        Counter* counter = sim.getCounter(i);
        RegularQueue& q = counter->getRegularQueue();
        while (!reserved(i) && counter->isAvailable() && !q.isEmpty())
            beginCheckout(i, q.dequeue());
    }
    if (data.getDistances()) switchLanes();
}

void Engine::switchLanes()
{
    int time = sim.getCurrentTime();
    for (int i = 0; i < n; ++i) {
        RegularQueue& q = sim.getCounter(i)->getRegularQueue();
        while (!q.isEmpty() && time - q.peek()->getCheckInTime() > 2) {
            int best = -1, distance = 0;
            for (int j = 0; j < n; ++j) {
                auto target = sim.getCounter(j);
                if (i == j || reserved(j) || !target->isAvailable()) continue;
                int d = data.getDistances()[size_t(i) * n + j];
                bool prefer = best >= 0 && target->getType() == CounterType::Standard
                    && sim.getCounter(best)->getType() == CounterType::Express;
                if (best < 0 || d < distance || (d == distance && prefer)) {
                    best = j;
                    distance = d;
                }
            }
            if (best < 0) break;
            Customer* c = q.dequeue();
            log << "[t=" << time << "] SWITCH " << c->getId() << " -> C" << best+1
                << " walk " << distance << '\n';
            if (distance == 0) beginCheckout(best, c);
            else {
                walking[best] = c;
                sim.getCounter(best)->reserveForWalk(true);
                arrival[best] = time + distance;
            }
        }
    }
}

void Engine::undo()
{
    Transaction* t = history.undoLast(stats);
    if (!t) { log << "UNDO ignored: empty history\n"; return; }
    log << "UNDO T" << t->getNumber() << " customer " << t->getCustomerID();
    for (auto p = t->getFirstLine(); p; p = p->next) {
        auto& line = p->value;
        if (!data.getCatalogue().restock(line.productID, line.acceptedQuantity))
            log << " discarded " << line.acceptedQuantity << " of missing product " << line.productID;
    }
    log << " OK\n";
    delete t;
}

void Engine::processEventsAt(int time)
{
    auto& events = data.getEvents();
    Event* event = nullptr;
    while (events.peek(event) && event->getTimestamp() == time) {
        events.dequeue(event);
        auto type = event->getType();
        if (type == EventType::CheckIn || type == EventType::Leave || type == EventType::Urgent)
            handleCustomer(event);
        else {
            log << "[t=" << time << "] ";
            if (type == EventType::Undo) undo();
            else handleProduct(event);
        }
        delete event;
    }
}

bool Engine::isFinished() const
{
    return data.getEvents().isEmpty() && !hasWaitingCustomers() && !sim.hasInServiceCustomers();
}

void Engine::step()
{
    if (isFinished()) return;
    int time = sim.getCurrentTime();
    finishServices();
    sim.updateCounters(time);
    while (!beforeOpening.isEmpty() && sim.selectRegularCounter())
        enqueueRegularCustomer(beforeOpening.dequeue());
    processEventsAt(time);
    autoEscalate();
    assignCustomers();
    sim.advanceClock();
}

void Engine::run(bool interactive)
{
    while (!isFinished()) {
        step();
        if (interactive) {
            cout << snapshot() << "\nPress Enter to continue...\n";
            string line;
            getline(cin, line);
        }
    }
}

void Engine::writeOutput(ostream& out)
{
    out << "FT ID CT WT ST ITEMS TOTAL STATUS\n";
    done.writeLines(out);
    out << "\n--- Operations Log ---\n" << log.str() << '\n' << reports.str() << '\n';
    DoublyLinkedList<Product*> empty;
    for (auto p = data.getCatalogue().getHead(); p; p = p->next)
        if (p->value->getStock() == 0) empty.append(p->value);
    stats.writeReport(out, empty);
}
 
void Engine::sortReport(SortEvent* e)
{
    int count = 0;
    auto head = data.getCatalogue().getHead();
    for (auto p = head; p; p = p->next) ++count;
    Product** items = new Product*[count];
    int i = 0;
    bool price = e->getKey() == 'P';
    bool ascending = e->getOrder() == 'A';
    // Insertion sort on pointers keeps the catalogue order unchanged.
    for (auto p = head; p; p = p->next) {
        Product* item = p->value;
        int j = i++;
        while (j > 0) {
            Product* prev = items[j-1];
            int a = price ? item->getUnitPrice() : item->getStock();
            int b = price ? prev->getUnitPrice() : prev->getStock();
            bool before = a == b ? item->getId() < prev->getId() : (ascending ? a < b : a > b);
            if (!before) break;
            items[j] = items[j-1];
            --j;
        }
        items[j] = item;
    }
    reports << "--- Sort Report (t=" << e->getTimestamp() << "): "
            << (price ? "price" : "stock") << (ascending ? ", ascending" : ", descending") << " ---\n";
    for (i = 0; i < count; ++i)
        reports << items[i]->getId() << ' ' << items[i]->getName() << ' '
                << items[i]->getUnitPrice() << ' ' << items[i]->getStock() << '\n';
    delete[] items;
}

void Engine::handleProduct(Event* event)
{
    auto& catalogue = data.getCatalogue();
    bool ok = false;
    string reason = "missing product";
    switch (event->getType()) {
    case EventType::AddProduct: {
        auto e = static_cast<AddProductEvent*>(event);
        log << "ADD " << e->getProductId() << ' ' << e->getName();
        reason = catalogue.findById(e->getProductId()) ? "duplicate ID" : "invalid price or stock";
        ok = catalogue.addProduct(e->getProductId(),e->getName(),e->getCategory(),e->getUnitPrice(),e->getStock());
        break;
    }
    case EventType::DeleteProduct: {
        int id = static_cast<DeleteProductEvent*>(event)->getProductId();
        log << "DELETE " << id;
        ok = catalogue.removeById(id);
        break;
    }
    case EventType::UpdateProduct: {
        auto e = static_cast<UpdateProductEvent*>(event);
        log << "UPDATE " << e->getProductId() << " price=" << e->getUnitPrice() << " stock=" << e->getStock();
        if (e->getUnitPrice() <= 0 || e->getStock() < 0) reason = "invalid price or stock";
        ok = catalogue.updatePriceAndStock(e->getProductId(),e->getUnitPrice(),e->getStock());
        break;
    }
    case EventType::Restock: {
        auto e = static_cast<RestockEvent*>(event);
        log << "RESTOCK " << e->getProductId() << " +" << e->getQuantity();
        if (e->getQuantity() <= 0) reason = "invalid quantity";
        ok = catalogue.restock(e->getProductId(),e->getQuantity());
        break;
    }
    case EventType::FindById:
    case EventType::FindByName: {
        Product* p;
        if (event->getType() == EventType::FindById) {
            int id = static_cast<FindByIdEvent*>(event)->getProductId();
            log << "FIND " << id;
            p = catalogue.findById(id);
        } else {
            auto& name = static_cast<FindByNameEvent*>(event)->getName();
            log << "FIND " << name;
            p = catalogue.findByExactName(name);
        }
        if (p) log << " -> " << p->getId() << ' ' << p->getName() << ' ' << p->getCategory()
                   << " price=" << p->getUnitPrice() << " stock=" << p->getStock() << '\n';
        else log << " -> not found\n";
        return;
    }
    case EventType::Sort: {
        auto e = static_cast<SortEvent*>(event);
        log << "SORT " << e->getKey() << ' ' << e->getOrder();
        sortReport(e);
        ok = true;
        break;
    }
    default: return;
    }
    if (ok) log << " -> OK\n";
    else log << " -> rejected: " << reason << '\n';
}
