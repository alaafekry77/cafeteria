#pragma once
// ===== DECORATOR PATTERN : Decorator + Concrete Decorators =====
#include "Meal.h"
#include <functional>

// Abstract Decorator: IS-A Meal (same supertype) and HAS-A Meal (the one it wraps).
class AddOnDecorator : public Meal {
protected:
    Meal* meal;                                   // the wrapped meal
public:
    explicit AddOnDecorator(Meal* m) : meal(m) {}
    ~AddOnDecorator() override { delete meal; }   // wrapper owns the inner object
    AddOnDecorator(const AddOnDecorator&) = delete;
    AddOnDecorator& operator=(const AddOnDecorator&) = delete;
    std::string getDescription() const override = 0;
};

// Each add-on: delegate to the wrapped meal, then add its own behaviour.
class ExtraCheese : public AddOnDecorator {
public:
    static constexpr const char* kId = "cheese";
    static constexpr const char* kName = "Extra Cheese";
    static constexpr double kPrice = 15;
    explicit ExtraCheese(Meal* m) : AddOnDecorator(m) {}
    std::string getDescription() const override { return meal->getDescription() + ", " + kName; }
    double cost() const override { return meal->cost() + kPrice; }
    std::vector<std::string> steps() const override { auto s = meal->steps(); s.push_back("Add extra cheese"); return s; }
};

class Fries : public AddOnDecorator {
public:
    static constexpr const char* kId = "fries";
    static constexpr const char* kName = "Fries";
    static constexpr double kPrice = 20;
    explicit Fries(Meal* m) : AddOnDecorator(m) {}
    std::string getDescription() const override { return meal->getDescription() + ", " + kName; }
    double cost() const override { return meal->cost() + kPrice; }
    std::vector<std::string> steps() const override { auto s = meal->steps(); s.push_back("Fry and add a portion of fries"); return s; }
};

class Tahini : public AddOnDecorator {
public:
    static constexpr const char* kId = "tahini";
    static constexpr const char* kName = "Tahini";
    static constexpr double kPrice = 5;
    explicit Tahini(Meal* m) : AddOnDecorator(m) {}
    std::string getDescription() const override { return meal->getDescription() + ", " + kName; }
    double cost() const override { return meal->cost() + kPrice; }
    std::vector<std::string> steps() const override { auto s = meal->steps(); s.push_back("Drizzle tahini"); return s; }
};

class HotSauce : public AddOnDecorator {
public:
    static constexpr const char* kId = "hot";
    static constexpr const char* kName = "Hot Sauce";
    static constexpr double kPrice = 5;
    explicit HotSauce(Meal* m) : AddOnDecorator(m) {}
    std::string getDescription() const override { return meal->getDescription() + ", " + kName; }
    double cost() const override { return meal->cost() + kPrice; }
    std::vector<std::string> steps() const override { auto s = meal->steps(); s.push_back("Add hot sauce"); return s; }
};

class SoftDrink : public AddOnDecorator {
public:
    static constexpr const char* kId = "drink";
    static constexpr const char* kName = "Soft Drink";
    static constexpr double kPrice = 15;
    explicit SoftDrink(Meal* m) : AddOnDecorator(m) {}
    std::string getDescription() const override { return meal->getDescription() + ", " + kName; }
    double cost() const override { return meal->cost() + kPrice; }
    std::vector<std::string> steps() const override { auto s = meal->steps(); s.push_back("Pour a cold drink"); return s; }
};

// Menu of add-ons (lets the UI list them and wrap a meal by id).
struct AddOnInfo {
    std::string id, name;
    double price;
    std::function<Meal*(Meal*)> make;
};

class AddOnCatalog {
public:
    static const std::vector<AddOnInfo>& all() {
        static const std::vector<AddOnInfo> list = {
            {ExtraCheese::kId, ExtraCheese::kName, ExtraCheese::kPrice, [](Meal* m) { return new ExtraCheese(m); }},
            {Fries::kId,       Fries::kName,       Fries::kPrice,       [](Meal* m) { return new Fries(m); }},
            {Tahini::kId,      Tahini::kName,      Tahini::kPrice,      [](Meal* m) { return new Tahini(m); }},
            {HotSauce::kId,    HotSauce::kName,    HotSauce::kPrice,    [](Meal* m) { return new HotSauce(m); }},
            {SoftDrink::kId,   SoftDrink::kName,   SoftDrink::kPrice,   [](Meal* m) { return new SoftDrink(m); }},
        };
        return list;
    }
    // Wrap `m` with the add-on called `id`; nullptr if the id is unknown.
    static Meal* wrap(const std::string& id, Meal* m) {
        for (const auto& a : all()) if (a.id == id) return a.make(m);
        return nullptr;
    }
};
