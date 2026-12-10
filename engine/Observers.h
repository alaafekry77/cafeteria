#pragma once
// ===== OBSERVER PATTERN : Concrete Observers =====
// Each channel decides by itself which status changes it cares about and what to say.
#include "Order.h"
#include <cstdio>
#include <sstream>

struct Notification { std::string channel, message; };

// Shared "outbox" so the UI can display what each channel produced.
inline std::vector<Notification>& outbox() {
    static std::vector<Notification> box;
    return box;
}

inline std::string fmtMoney(double v) {
    char buf[32];
    std::snprintf(buf, sizeof buf, "%.2f", v);
    return buf;
}

class CustomerApp : public Observer {
public:
    std::string id() const override { return "customer"; }
    std::string name() const override { return "Customer App"; }
    void update(const Order& o) override {
        std::string n = "#" + std::to_string(o.id());
        switch (o.status()) {
            case Status::Received:  outbox().push_back({name(), "Order " + n + " received: " + o.meal().getDescription()}); break;
            case Status::Preparing: outbox().push_back({name(), "Your order " + n + " is being prepared"}); break;
            case Status::Ready:     outbox().push_back({name(), "Your order " + n + " is ready for pickup!"}); break;
            case Status::PickedUp:  outbox().push_back({name(), "Enjoy your meal! (order " + n + ")"}); break;
        }
    }
};

class KitchenDisplay : public Observer {
public:
    std::string id() const override { return "kitchen"; }
    std::string name() const override { return "Kitchen Display"; }
    void update(const Order& o) override {
        std::string n = "#" + std::to_string(o.id());
        if (o.status() == Status::Received) {
            std::ostringstream ss;
            ss << "NEW TICKET " << n << ": ";
            auto steps = o.meal().steps();
            for (size_t i = 0; i < steps.size(); ++i) ss << (i ? " > " : "") << steps[i];
            outbox().push_back({name(), ss.str()});
        } else if (o.status() == Status::Preparing) {
            outbox().push_back({name(), "Ticket " + n + " is in progress"});
        }
    }
};

class CashierScreen : public Observer {
public:
    std::string id() const override { return "cashier"; }
    std::string name() const override { return "Cashier Screen"; }
    void update(const Order& o) override {
        std::string n = "#" + std::to_string(o.id());
        if (o.status() == Status::Ready)
            outbox().push_back({name(), "Order " + n + " is ready - collect EGP " + fmtMoney(o.meal().cost())});
        else if (o.status() == Status::PickedUp)
            outbox().push_back({name(), "Order " + n + " paid and closed"});
    }
};

// Adding a brand-new channel = one new class. Order, Kitchen and Meal stay untouched.
class SmsNotifier : public Observer {
public:
    std::string id() const override { return "sms"; }
    std::string name() const override { return "SMS"; }
    void update(const Order& o) override {
        if (o.status() == Status::Ready)
            outbox().push_back({name(), "SMS sent: order #" + std::to_string(o.id()) + " is ready for pickup"});
    }
};
