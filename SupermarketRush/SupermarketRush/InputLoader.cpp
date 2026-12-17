#include "InputLoader.h"
#include "EventTypes.h"
#include <fstream>
#include <sstream>

namespace {
    struct CounterDefinition {
        CounterType type;
        int openTime;
        int breakAfter;
        int breakDuration;
    };

    bool fail(std::string& error, int lineNumber, const char* message) {
        error = "Line " + std::to_string(lineNumber) + ": " + message;
        return false;
    }

    Event* invalidEvent(std::string& error, int lineNumber, const char* message) {
        fail(error, lineNumber, message);
        return nullptr;
    }

    bool readRecord(std::istream& input, std::istringstream& record,
        int& lineNumber, std::string& error) {
        std::string text;
        while (std::getline(input, text)) {
            ++lineNumber;
            if (text.find_first_not_of(" \t\r\n") == std::string::npos)
                continue;
            record.clear();
            record.str(text);
            return true;
        }
        return fail(error, lineNumber + 1, "unexpected end of input or read failure.");
    }

    bool atEnd(std::istringstream& record) {
        record >> std::ws;
        return record.eof();
    }
}

InputData* InputLoader::load(const std::string& filename, std::string& error) const {
    std::ifstream input(filename);
    if (!input) {
        error = "Cannot open input file: " + filename;
        return nullptr;
    }
    return load(input, error);
}

InputData* InputLoader::load(std::istream& input, std::string& error) const {
    error.clear();
    int lineNumber = 0;
    std::istringstream record;
    int counterCount, pay, bag, pe, ps;

    if (!readRecord(input, record, lineNumber, error))
        return nullptr;
    if (!(record >> counterCount >> pay >> bag >> pe >> ps) || !atEnd(record)
        || counterCount <= 0 || pay < 0 || bag < 0 || pe <= 0 || ps <= pe) {
        fail(error, lineNumber, "expected N PAY BAG PE PS; N and PE must be positive, PAY/BAG nonnegative, and PS > PE.");
        return nullptr;
    }

    DoublyLinkedList<CounterDefinition> definitions;
    for (int i = 0; i < counterCount; ++i) {
        if (!readRecord(input, record, lineNumber, error))
            return nullptr;
        char type;
        CounterDefinition definition;
        if (!(record >> type >> definition.openTime >> definition.breakAfter >> definition.breakDuration)
            || !atEnd(record) || (type != 'E' && type != 'S')
            || definition.openTime < 0 || definition.breakAfter <= 0 || definition.breakDuration < 0) {
            fail(error, lineNumber, "expected counter E/S OT BA BD; OT/BD must be nonnegative and BA positive.");
            return nullptr;
        }
        definition.type = type == 'E' ? CounterType::Express : CounterType::Standard;
        definitions.append(definition);
    }

    int autoE;
    if (!readRecord(input, record, lineNumber, error))
        return nullptr;
    if (!(record >> autoE) || !atEnd(record) || autoE < 0) {
        fail(error, lineNumber, "expected a nonnegative AutoE value.");
        return nullptr;
    }

    InputData* data = new InputData(counterCount, pay, bag, pe, ps, autoE);
    int index = 0;
    for (const auto* node = definitions.getHead(); node != nullptr; node = node->next) {
        const CounterDefinition& definition = node->value;
        data->getSimulation().addCounter(index++, definition.type, definition.openTime,
            definition.breakAfter, definition.breakDuration);
    }

    if (!loadProductsAndEvents(input, *data, lineNumber, error)) {
        delete data;
        return nullptr;
    }
    return data;
}

bool InputLoader::loadProductsAndEvents(std::istream& input, InputData& data,
    int& lineNumber, std::string& error) const {
    std::istringstream record;
    int productCount;
    if (!readRecord(input, record, lineNumber, error))
        return false;
    if (!(record >> productCount) || !atEnd(record) || productCount < 0)
        return fail(error, lineNumber, "expected a nonnegative initial product count.");

    for (int i = 0; i < productCount; ++i) {
        if (!readRecord(input, record, lineNumber, error))
            return false;
        int id, price, stock;
        std::string name, category;
        if (!(record >> id >> name >> category >> price >> stock) || !atEnd(record))
            return fail(error, lineNumber, "expected product PID NAME CATEGORY PRICE STOCK.");
        if (!data.getCatalogue().addProduct(id, name, category, price, stock))
            return fail(error, lineNumber, "initial product has a duplicate ID, nonpositive price, or negative stock.");
    }

    int eventCount;
    if (!readRecord(input, record, lineNumber, error))
        return false;
    if (!(record >> eventCount) || !atEnd(record) || eventCount < 0)
        return fail(error, lineNumber, "expected a nonnegative event count.");

    int previousTimestamp = -1;
    DoublyLinkedList<int> customerIds;
    for (int i = 0; i < eventCount; ++i) {
        if (!readRecord(input, record, lineNumber, error))
            return false;
        Event* event = readEvent(record.str(), lineNumber, error);
        if (event == nullptr)
            return false;
        if (event->getTimestamp() < previousTimestamp) {
            delete event;
            return fail(error, lineNumber, "event timestamps must be in nondecreasing order.");
        }
        if (event->getType() == EventType::CheckIn) {
            const int customerId = static_cast<const CheckInEvent*>(event)->getCustomerId();
            const auto* existing = customerIds.getHead();
            while (existing != nullptr && existing->value != customerId)
                existing = existing->next;
            if (existing != nullptr) {
                delete event;
                return fail(error, lineNumber, "duplicate customer ID in check-in.");
            }
            customerIds.append(customerId);
        }
        previousTimestamp = event->getTimestamp();
        data.getEvents().enqueue(event);
    }

    if (switchMode) {
        int n = data.getSimulation().getCounterCount();
        data.allocateDistances(n);
        for (int i = 0; i < n; ++i) {
            if (!readRecord(input, record, lineNumber, error)) return false;
            for (int j = 0; j < n; ++j) {
                int distance;
                if (!(record >> distance) || distance < 0 || (i == j && distance != 0))
                    return fail(error, lineNumber, "invalid distance.");
                data.setDistance(size_t(i) * n + j, distance);
            }
            if (!atEnd(record)) return fail(error, lineNumber, "extra distance.");
        }
    }
    std::string extra;
    while (std::getline(input, extra)) {
        ++lineNumber;
        if (extra.find_first_not_of(" \t\r\n") != std::string::npos)
            return fail(error, lineNumber, "unexpected data after the declared events.");
    }
    if (input.bad())
        return fail(error, lineNumber, "could not finish reading the input.");
    return true;
}

Event* InputLoader::readEvent(const std::string& text, int lineNumber, std::string& error) const {
    std::istringstream record(text);
    char code;
    if (!(record >> code))
        return invalidEvent(error, lineNumber, "expected an event code.");

    int timestamp;
    if (code == 'C') {
        char type;
        int customerId, lineCount;
        if (!(record >> type >> timestamp >> customerId >> lineCount)
            || (type != 'R' && type != 'E') || timestamp < 0 || lineCount < 0)
            return invalidEvent(error, lineNumber, "expected C R/E TS ID K followed by K product/quantity pairs.");

        CheckInEvent* event = new CheckInEvent(timestamp, type, customerId);
        for (int i = 0; i < lineCount; ++i) {
            int productId, quantity;
            if (!(record >> productId >> quantity) || !event->addCartLine(productId, quantity)) {
                delete event;
                return invalidEvent(error, lineNumber, "cart quantities must be positive, fit in an int total, and match K.");
            }
        }
        if (!atEnd(record)) {
            delete event;
            return invalidEvent(error, lineNumber, "extra fields after the check-in cart.");
        }
        return event;
    }

    if (!(record >> timestamp) || timestamp < 0)
        return invalidEvent(error, lineNumber, "expected a nonnegative event timestamp.");

    int id, price, stock, quantity;
    std::string name, category;
    char key, order;
    switch (code) {
    case 'L':
        if ((record >> id) && atEnd(record))
            return new LeaveEvent(timestamp, id);
        break;
    case 'U':
        if ((record >> id) && atEnd(record))
            return new UrgentEvent(timestamp, id);
        break;
    case 'A':
        if ((record >> id >> name >> category >> price >> stock) && atEnd(record))
            return new AddProductEvent(timestamp, id, name, category, price, stock);
        break;
    case 'D':
        if ((record >> id) && atEnd(record))
            return new DeleteProductEvent(timestamp, id);
        break;
    case 'M':
        if ((record >> id >> price >> stock) && atEnd(record))
            return new UpdateProductEvent(timestamp, id, price, stock);
        break;
    case 'R':
        if ((record >> id >> quantity) && atEnd(record))
            return new RestockEvent(timestamp, id, quantity);
        break;
    case 'F':
        if ((record >> id) && atEnd(record))
            return new FindByIdEvent(timestamp, id);
        break;
    case 'G':
        if ((record >> name) && atEnd(record))
            return new FindByNameEvent(timestamp, name);
        break;
    case 'O':
        if ((record >> key >> order) && atEnd(record)
            && (key == 'P' || key == 'S') && (order == 'A' || order == 'D'))
            return new SortEvent(timestamp, key, order);
        break;
    case 'Z':
        if (atEnd(record))
            return new UndoEvent(timestamp);
        break;
    default:
        return invalidEvent(error, lineNumber, "unknown event code.");
    }
    return invalidEvent(error, lineNumber, "invalid or extra fields for this event type.");
}
