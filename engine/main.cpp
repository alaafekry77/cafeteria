// Campus Cafeteria - engine.
// Reads one command per line from stdin, answers with one JSON line on stdout.
// Patterns: Factory Method (Kitchen), Decorator (AddOns), Observer (Order + Observers).
#include "Kitchen.h"
#include "Observers.h"
#include <iostream>
#include <map>

// ---------- tiny JSON helpers ----------
static std::string esc(const std::string& s) {
    std::string o;
    for (char c : s) { if (c == '"' || c == '\\') o += '\\'; o += c; }
    return o;
}
static std::string q(const std::string& s) { return "\"" + esc(s) + "\""; }
static std::string stepsJson(const std::vector<std::string>& v) {
    std::string r = "[";
    for (size_t i = 0; i < v.size(); ++i) r += (i ? "," : "") + q(v[i]);
    return r + "]";
}
static std::vector<std::string> split(const std::string& s, char d) {
    std::vector<std::string> out; std::string cur;
    for (char c : s) { if (c == d) { out.push_back(cur); cur.clear(); } else cur += c; }
    out.push_back(cur);
    return out;
}
static std::string err(const std::string& m) { return "{\"ok\":false,\"error\":" + q(m) + "}"; }

// ---------- application state ----------
struct Channel { std::unique_ptr<Observer> obs; bool on; };

class Cafeteria {
    std::vector<std::unique_ptr<Kitchen>> kitchens;
    std::vector<Channel> channels;
    std::vector<std::unique_ptr<Order>> orders;
    int nextId = 1;

public:
    Cafeteria() {
        kitchens.emplace_back(new GrillStation());
        kitchens.emplace_back(new BreakfastStation());
        channels.push_back({std::unique_ptr<Observer>(new CustomerApp()),    true});
        channels.push_back({std::unique_ptr<Observer>(new KitchenDisplay()), true});
        channels.push_back({std::unique_ptr<Observer>(new CashierScreen()),  true});
        channels.push_back({std::unique_ptr<Observer>(new SmsNotifier()),    false});
    }

    std::string handle(const std::string& line) {
        auto p = split(line, '|');
        const std::string& cmd = p[0];
        if (cmd == "MENU")    return menu();
        if (cmd == "PREVIEW" && p.size() >= 3) return preview(p[1], p[2], p.size() > 3 ? p[3] : "");
        if (cmd == "ORDER"   && p.size() >= 3) return place(p[1], p[2], p.size() > 3 ? p[3] : "");
        if (cmd == "ADVANCE" && p.size() >= 2) return advance(std::atoi(p[1].c_str()));
        if (cmd == "TOGGLE"  && p.size() >= 3) return toggle(p[1], p[2] == "1");
        if (cmd == "LIST")    return list();
        return err("unknown command");
    }

private:
    Kitchen* findKitchen(const std::string& id) {
        for (auto& k : kitchens) if (k->id() == id) return k.get();
        return nullptr;
    }
    static std::vector<std::string> parseAddOns(const std::string& s) {
        std::vector<std::string> v;
        if (!s.empty()) v = split(s, ',');
        return v;
    }
    std::string channelsJson() {
        std::string r = "[";
        for (size_t i = 0; i < channels.size(); ++i)
            r += std::string(i ? "," : "") + "{\"id\":" + q(channels[i].obs->id()) + ",\"name\":" + q(channels[i].obs->name()) +
                 ",\"on\":" + (channels[i].on ? "true" : "false") + "}";
        return r + "]";
    }
    std::string notesJson() {
        std::string r = "[";
        auto& box = outbox();
        for (size_t i = 0; i < box.size(); ++i)
            r += std::string(i ? "," : "") + "{\"channel\":" + q(box[i].channel) + ",\"message\":" + q(box[i].message) + "}";
        box.clear();
        return r + "]";
    }
    static std::string orderJson(const Order& o) {
        return "{\"id\":" + std::to_string(o.id()) + ",\"description\":" + q(o.meal().getDescription()) +
               ",\"price\":" + fmtMoney(o.meal().cost()) + ",\"status\":" + q(toString(o.status())) +
               ",\"statusIndex\":" + std::to_string(static_cast<int>(o.status())) + ",\"steps\":" + stepsJson(o.meal().steps()) + "}";
    }

    std::string menu() {
        std::string r = "{\"ok\":true,\"stations\":[";
        for (size_t i = 0; i < kitchens.size(); ++i) {
            r += std::string(i ? "," : "") + "{\"id\":" + q(kitchens[i]->id()) + ",\"name\":" + q(kitchens[i]->name()) + ",\"items\":[";
            auto ids = kitchens[i]->menu();
            for (size_t j = 0; j < ids.size(); ++j) {
                std::unique_ptr<Meal> m(kitchens[i]->takeOrder(ids[j], {}));
                r += std::string(j ? "," : "") + "{\"id\":" + q(ids[j]) + ",\"name\":" + q(m->getDescription()) + ",\"price\":" + fmtMoney(m->cost()) + "}";
            }
            r += "]}";
        }
        r += "],\"addons\":[";
        const auto& a = AddOnCatalog::all();
        for (size_t i = 0; i < a.size(); ++i)
            r += std::string(i ? "," : "") + "{\"id\":" + q(a[i].id) + ",\"name\":" + q(a[i].name) + ",\"price\":" + fmtMoney(a[i].price) + "}";
        return r + "],\"channels\":" + channelsJson() + "}";
    }

    std::string preview(const std::string& st, const std::string& item, const std::string& addons) {
        Kitchen* k = findKitchen(st);
        if (!k) return err("unknown station");
        std::unique_ptr<Meal> m(k->takeOrder(item, parseAddOns(addons)));
        if (!m) return err("unknown item or add-on");
        return "{\"ok\":true,\"description\":" + q(m->getDescription()) + ",\"price\":" + fmtMoney(m->cost()) +
               ",\"steps\":" + stepsJson(m->steps()) + "}";
    }

    std::string place(const std::string& st, const std::string& item, const std::string& addons) {
        Kitchen* k = findKitchen(st);
        if (!k) return err("unknown station");
        Meal* m = k->takeOrder(item, parseAddOns(addons));
        if (!m) return err("unknown item or add-on");
        orders.emplace_back(new Order(nextId++, m));
        Order& o = *orders.back();
        for (auto& c : channels) if (c.on) o.registerObserver(c.obs.get());
        o.notifyObservers();                                   // announce "Received"
        return "{\"ok\":true,\"order\":" + orderJson(o) + ",\"notifications\":" + notesJson() + "}";
    }

    std::string advance(int id) {
        for (auto& o : orders) if (o->id() == id) {
            if (!o->advance()) return err("order already completed");
            return "{\"ok\":true,\"order\":" + orderJson(*o) + ",\"notifications\":" + notesJson() + "}";
        }
        return err("order not found");
    }

    std::string toggle(const std::string& id, bool on) {
        for (auto& c : channels) if (c.obs->id() == id) {
            c.on = on;
            for (auto& o : orders) { if (on) o->registerObserver(c.obs.get()); else o->removeObserver(c.obs.get()); }
            return "{\"ok\":true,\"channels\":" + channelsJson() + "}";
        }
        return err("unknown channel");
    }

    std::string list() {
        std::string r = "{\"ok\":true,\"orders\":[";
        for (size_t i = 0; i < orders.size(); ++i) r += std::string(i ? "," : "") + orderJson(*orders[i]);
        return r + "]}";
    }
};

int main() {
    Cafeteria cafe;
    std::string line;
    while (std::getline(std::cin, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        std::cout << cafe.handle(line) << "\n" << std::flush;
    }
    return 0;
}
