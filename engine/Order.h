#pragma once
// ===== OBSERVER PATTERN : Subject + Observer interfaces + ConcreteSubject (Order) =====
#include "Meal.h"
#include <algorithm>
#include <memory>
#include <string>
#include <vector>

enum class Status { Received, Preparing, Ready, PickedUp };

inline std::string toString(Status s) {
    switch (s) {
        case Status::Received:  return "Received";
        case Status::Preparing: return "Preparing";
        case Status::Ready:     return "Ready";
        case Status::PickedUp:  return "Picked up";
    }
    return "?";
}

class Order;

// Observer interface: anyone who wants to hear about order changes implements this.
class Observer {
public:
    virtual ~Observer() = default;
    virtual std::string id() const = 0;
    virtual std::string name() const = 0;
    virtual void update(const Order& order) = 0;
};

// Subject interface
class Subject {
public:
    virtual ~Subject() = default;
    virtual void registerObserver(Observer* o) = 0;
    virtual void removeObserver(Observer* o) = 0;
    virtual void notifyObservers() const = 0;
};

// ConcreteSubject: the Order knows nothing about who is listening.
class Order : public Subject {
    int id_;
    std::unique_ptr<Meal> meal_;
    Status status_ = Status::Received;
    std::vector<Observer*> observers_;
public:
    Order(int id, Meal* meal) : id_(id), meal_(meal) {}

    int id() const { return id_; }
    const Meal& meal() const { return *meal_; }
    Status status() const { return status_; }

    // Move to the next stage and tell everybody.
    bool advance() {
        if (status_ == Status::PickedUp) return false;
        status_ = static_cast<Status>(static_cast<int>(status_) + 1);
        notifyObservers();
        return true;
    }

    void registerObserver(Observer* o) override {
        if (std::find(observers_.begin(), observers_.end(), o) == observers_.end()) observers_.push_back(o);
    }
    void removeObserver(Observer* o) override {
        observers_.erase(std::remove(observers_.begin(), observers_.end(), o), observers_.end());
    }
    void notifyObservers() const override {
        for (auto* o : observers_) o->update(*this);
    }
};
