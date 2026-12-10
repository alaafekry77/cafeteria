#pragma once
// ===== FACTORY METHOD PATTERN : Creator + Concrete Creators =====
#include "AddOns.h"
#include "Meal.h"

// Creator: owns the fixed workflow (takeOrder) and leaves ONE step to subclasses: createMeal().
class Kitchen {
public:
    virtual ~Kitchen() = default;
    virtual std::string id() const = 0;
    virtual std::string name() const = 0;
    virtual std::vector<std::string> menu() const = 0;           // item ids this station can cook

    // Fixed workflow: create the base meal (subclass decides which one), then decorate it.
    // It never mentions Burger, Foul, ... only the Meal abstraction.
    Meal* takeOrder(const std::string& item, const std::vector<std::string>& addOns) const {
        Meal* meal = createMeal(item);                            // <-- the factory method
        if (!meal) return nullptr;
        for (const auto& a : addOns) {
            Meal* wrapped = AddOnCatalog::wrap(a, meal);
            if (!wrapped) { delete meal; return nullptr; }
            meal = wrapped;
        }
        return meal;
    }
protected:
    virtual Meal* createMeal(const std::string& item) const = 0;  // factory method
};

// Concrete Creator #1
class GrillStation : public Kitchen {
public:
    std::string id() const override { return "grill"; }
    std::string name() const override { return "Grill Station"; }
    std::vector<std::string> menu() const override { return {"burger", "shawarma", "kofta"}; }
protected:
    Meal* createMeal(const std::string& item) const override {
        if (item == "burger")   return new Burger();
        if (item == "shawarma") return new Shawarma();
        if (item == "kofta")    return new Kofta();
        return nullptr;
    }
};

// Concrete Creator #2
class BreakfastStation : public Kitchen {
public:
    std::string id() const override { return "breakfast"; }
    std::string name() const override { return "Breakfast Station"; }
    std::vector<std::string> menu() const override { return {"foul", "taamiya", "omelette"}; }
protected:
    Meal* createMeal(const std::string& item) const override {
        if (item == "foul")     return new Foul();
        if (item == "taamiya")  return new Taamiya();
        if (item == "omelette") return new Omelette();
        return nullptr;
    }
};
