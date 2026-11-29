#pragma once

enum class EventType {
    CheckIn = 'C',
    Leave = 'L',
    Urgent = 'U',
    AddProduct = 'A',
    DeleteProduct = 'D',
    UpdateProduct = 'M',
    Restock = 'R',
    FindById = 'F',
    FindByName = 'G',
    Sort = 'O',
    Undo = 'Z'
};

// Events store input instructions. The engine will dispatch them in Checkpoint 2.
class Event {
private:
    EventType type;
    int timestamp;

protected:
    Event(EventType eventType, int time) : type(eventType), timestamp(time) {}

public:
    virtual ~Event() = default;
    Event(const Event&) = delete;
    Event& operator=(const Event&) = delete;

    EventType getType() const { return type; }
    int getTimestamp() const { return timestamp; }
};
