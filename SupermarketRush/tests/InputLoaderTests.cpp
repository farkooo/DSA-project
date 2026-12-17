#include "InputLoader.h"
#include "EventTypes.h"
#include <cstdlib>
#include <iostream>
#include <sstream>

namespace {
    void require(bool condition, const char* message) {
        if (!condition) {
            std::cerr << "FAILED: " << message << '\n';
            std::exit(1);
        }
    }

    template <typename T>
    T* takeEvent(InputData& data, EventType type, int timestamp) {
        Event* event = nullptr;
        require(data.getEvents().dequeue(event), "missing event");
        require(event->getType() == type && event->getTimestamp() == timestamp,
            "event type, timestamp, or FIFO order changed");
        T* result = dynamic_cast<T*>(event);
        require(result != nullptr, "wrong derived event class");
        return result;
    }

    void testQueue() {
        Queue<int> queue;
        int value = -1;
        require(!queue.peek(value) && !queue.dequeue(value) && value == -1,
            "empty queue must leave output unchanged");
        queue.enqueue(10);
        queue.enqueue(20);
        require(queue.getSize() == 2 && queue.peek(value) && value == 10,
            "peek must preserve the front");
        require(queue.dequeue(value) && value == 10, "FIFO first value");
        require(queue.dequeue(value) && value == 20 && queue.isEmpty(), "FIFO second value");
        queue.enqueue(30);
        require(queue.dequeue(value) && value == 30 && queue.isEmpty(), "reuse emptied queue");
    }

    class TrackedEvent : public Event {
    private:
        int& deletions;
    public:
        explicit TrackedEvent(int& count) : Event(EventType::Undo, 0), deletions(count) {}
        ~TrackedEvent() override { ++deletions; }
    };

    void testOwnership() {
        int deletions = 0;
        InputData* data = new InputData(1, 0, 0, 1, 2, 0);
        data->getEvents().enqueue(new TrackedEvent(deletions));
        data->getEvents().enqueue(new TrackedEvent(deletions));
        Event* transferred = nullptr;
        require(data->getEvents().dequeue(transferred), "transfer event ownership");
        delete data;
        require(deletions == 1, "InputData must delete only events still queued");
        delete transferred;
        require(deletions == 2, "dequeued event is owned by its caller");
    }

    void testAllEvents(const std::string& directory) {
        InputLoader loader;
        std::string error = "old error";
        InputData* data = loader.load(directory + "/all_events.txt", error);
        require(data != nullptr && error.empty(), "load all-events fixture");
        const Simulation& simulation = data->getSimulation();
        require(simulation.getCurrentTime() == 0 && simulation.getCounterCount() == 2,
            "simulation initialization");
        require(simulation.getPaymentDuration() == 2 && simulation.getBaggingDuration() == 4
            && simulation.getExpressPerItemDuration() == 1
            && simulation.getStandardPerItemDuration() == 2
            && simulation.getAutoEscalationTime() == 15, "load timing constants");
        const Counter* first = simulation.getCounter(0);
        const Counter* second = simulation.getCounter(1);
        require(first && second && first->getId() == 1 && second->getId() == 2,
            "counter numbering");
        require(first->getType() == CounterType::Express && first->getOpenTime() == 0
            && first->getBreakAfter() == 3 && first->getBreakDuration() == 2
            && second->getType() == CounterType::Standard && second->getOpenTime() == 2
            && second->getBreakAfter() == 4 && second->getBreakDuration() == 0,
            "load counter definitions");
        Product* milk = data->getCatalogue().findById(101);
        require(milk && milk->getName() == "Milk" && milk->getCategory() == "Dairy"
            && milk->getUnitPrice() == 25 && milk->getStock() == 40, "load initial products");
        require(data->getCatalogue().findById(103) == nullptr,
            "future add events must not execute while loading");
        require(data->getEvents().getSize() == 13, "declared event count");

        CheckInEvent* checkIn = takeEvent<CheckInEvent>(*data, EventType::CheckIn, 1);
        const auto* line = checkIn->getCart().getHead();
        require(checkIn->getCustomerType() == 'R' && checkIn->getCustomerId() == 1
            && checkIn->getItemCount() == 3 && checkIn->getCart().getSize() == 2,
            "regular check-in fields and total units");
        require(line && line->value.productId == 101 && line->value.quantity == 2
            && line->next && line->next->value.productId == 102
            && line->next->value.quantity == 1, "cart line contents and order");
        delete checkIn;
        checkIn = takeEvent<CheckInEvent>(*data, EventType::CheckIn, 1);
        require(checkIn->getCustomerType() == 'E' && checkIn->getCustomerId() == 2
            && checkIn->getItemCount() == 2, "express check-in fields");
        delete checkIn;

        UrgentEvent* urgent = takeEvent<UrgentEvent>(*data, EventType::Urgent, 2);
        require(urgent->getCustomerId() == 1, "urgent payload");
        delete urgent;
        LeaveEvent* leave = takeEvent<LeaveEvent>(*data, EventType::Leave, 3);
        require(leave->getCustomerId() == 1, "leave payload");
        delete leave;
        AddProductEvent* add = takeEvent<AddProductEvent>(*data, EventType::AddProduct, 3);
        require(add->getProductId() == 103 && add->getName() == "Rice"
            && add->getCategory() == "Grocery" && add->getUnitPrice() == 60
            && add->getStock() == 10, "add payload");
        delete add;
        DeleteProductEvent* remove = takeEvent<DeleteProductEvent>(*data, EventType::DeleteProduct, 4);
        require(remove->getProductId() == 102, "delete payload");
        delete remove;
        UpdateProductEvent* update = takeEvent<UpdateProductEvent>(*data, EventType::UpdateProduct, 5);
        require(update->getProductId() == 101 && update->getUnitPrice() == 28
            && update->getStock() == 35, "update payload");
        delete update;
        RestockEvent* restock = takeEvent<RestockEvent>(*data, EventType::Restock, 6);
        require(restock->getProductId() == 101 && restock->getQuantity() == 10, "restock payload");
        delete restock;
        FindByIdEvent* find = takeEvent<FindByIdEvent>(*data, EventType::FindById, 7);
        require(find->getProductId() == 101, "find-by-ID payload");
        delete find;
        FindByNameEvent* name = takeEvent<FindByNameEvent>(*data, EventType::FindByName, 7);
        require(name->getName() == "Milk", "find-by-name payload");
        delete name;
        SortEvent* sort = takeEvent<SortEvent>(*data, EventType::Sort, 8);
        require(sort->getKey() == 'P' && sort->getOrder() == 'A', "price ascending sort");
        delete sort;
        sort = takeEvent<SortEvent>(*data, EventType::Sort, 8);
        require(sort->getKey() == 'S' && sort->getOrder() == 'D', "stock descending sort");
        delete sort;
        delete takeEvent<UndoEvent>(*data, EventType::Undo, 9);
        require(data->getEvents().isEmpty(), "no extra events");
        require(milk->getStock() == 40 && milk->getUnitPrice() == 25,
            "loading and dequeuing must not execute inventory operations");
        delete data;
    }

    void expectFailure(const std::string& text, const char* reason) {
        std::istringstream input(text);
        InputLoader loader;
        std::string error;
        InputData* data = loader.load(input, error);
        require(data == nullptr && error.find(reason) != std::string::npos, reason);
    }

    void testOtherInputs(const std::string& directory) {
        InputLoader loader;
        std::string error;
        InputData* data = loader.load(directory + "/same_timestamp.txt", error);
        require(data != nullptr && data->getEvents().getSize() == 4, "same-timestamp fixture");
        delete takeEvent<AddProductEvent>(*data, EventType::AddProduct, 0);
        delete takeEvent<RestockEvent>(*data, EventType::Restock, 0);
        delete takeEvent<CheckInEvent>(*data, EventType::CheckIn, 0);
        delete takeEvent<UndoEvent>(*data, EventType::Undo, 0);
        delete data;
        data = loader.load(directory + "/requirements_sample.txt", error);
        require(data != nullptr && data->getSimulation().getCounterCount() == 3
            && data->getEvents().getSize() == 12, "requirements sample");
        delete data; // Also exercises cleanup of queued carts and events.

        const std::string prefix = "1 0 0 1 2\nS 0 1 0\n0\n0\n";
        std::istringstream empty("\n" + prefix + "0\n\n");
        data = loader.load(empty, error);
        require(data != nullptr && error.empty() && data->getEvents().isEmpty(),
            "empty catalogue/events, zero durations, and blank lines");
        delete data;

        // Business-invalid operations are instructions to reject later, not parse errors.
        std::istringstream business(prefix + "4\nA 0 1 Milk Dairy -1 -2\nM 0 99 0 -3\nR 0 99 -1\nD 0 999\n");
        data = loader.load(business, error);
        require(data != nullptr && data->getEvents().getSize() == 4,
            "retain rejected operations for execution-time logging");
        delete data;

        require(loader.load(directory + "/missing-file.txt", error) == nullptr
            && error.find("Cannot open") != std::string::npos, "missing file error");
        expectFailure("", "Line 1");
        expectFailure("0 0 0 1 2\n", "N PAY BAG PE PS");
        expectFailure("1 0 0 2 1\n", "PS > PE");
        expectFailure("1 0 0 1 2\nX 0 1 0\n", "counter E/S");
        expectFailure("1 0 0 1 2\nS 0 0 0\n", "BA positive");
        expectFailure("1 0 0 1 2\nS 0 1 0\n-1\n", "AutoE");
        expectFailure("1 0 0 1 2\nS 0 1 0\n0\n-1\n", "product count");
        expectFailure("1 0 0 1 2\nS 0 1 0\n0\n2\n1 Milk Dairy 25 3\n1 Rice Food 10 2\n", "duplicate ID");
        expectFailure("1 0 0 1 2\nS 0 1 0\n0\n1\n1 Milk Dairy 0 3\n", "nonpositive price");
        expectFailure("1 0 0 1 2\nS 0 1 0\n0\n1\n1 Milk Dairy 25 -1\n", "negative stock");
        expectFailure(prefix + "-1\n", "event count");
        expectFailure(prefix + "1\n", "end of input");
        expectFailure(prefix + "1\nX 0\n", "unknown event");
        expectFailure(prefix + "1\nZ -1\n", "nonnegative event timestamp");
        expectFailure(prefix + "1\nZ 0 extra\n", "extra fields");
        expectFailure(prefix + "1\nR 0 101\n", "invalid or extra fields");
        expectFailure(prefix + "1\nO 0 X A\n", "invalid or extra fields");
        expectFailure(prefix + "1\nC X 0 1 0\n", "C R/E");
        expectFailure(prefix + "2\nC R 0 7 0\nC E 1 7 0\n", "Line 7: duplicate customer ID");
        expectFailure(prefix + "1\nC R 0 1 2 101 1\n", "match K");
        expectFailure(prefix + "1\nC R 0 1 1 101 0\n", "positive");
        expectFailure(prefix + "1\nC R 0 1 2 101 2147483647 102 1\n", "int total");
        expectFailure(prefix + "2\nZ 2\nZ 1\n", "nondecreasing");
        expectFailure(prefix + "0\nZ 0\n", "unexpected data");
    }
}

// Pass the tests/data directory as the only argument.
int main(int argc, char* argv[]) {
    require(argc == 2, "usage: InputLoaderTests <tests/data directory>");
    testQueue();
    testOwnership();
    testAllEvents(argv[1]);
    testOtherInputs(argv[1]);
    std::cout << "Queue, ownership, all event types, fixtures, and invalid-input tests passed.\n";
}
