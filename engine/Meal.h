#pragma once
// ===== DECORATOR PATTERN : Component + Concrete Components =====
#include <string>
#include <utility>
#include <vector>

// Component: every meal (plain or decorated) looks like this to the outside world.
class Meal {
public:
    virtual ~Meal() = default;
    virtual std::string getDescription() const = 0;
    virtual double cost() const = 0;
    virtual std::vector<std::string> steps() const = 0;   // what the kitchen must do
};

// Small helper so each concrete meal is only a few lines.
class BaseMeal : public Meal {
    std::string name_;
    double price_;
    std::vector<std::string> steps_;
public:
    BaseMeal(std::string name, double price, std::vector<std::string> steps)
        : name_(std::move(name)), price_(price), steps_(std::move(steps)) {}
    std::string getDescription() const override { return name_; }
    double cost() const override { return price_; }
    std::vector<std::string> steps() const override { return steps_; }
};

// ---- Concrete Components (Grill station) ----
class Burger  : public BaseMeal { public: Burger()  : BaseMeal("Beef Burger", 120, {"Grill beef patty", "Toast the bun", "Assemble burger"}) {} };
class Shawarma: public BaseMeal { public: Shawarma(): BaseMeal("Chicken Shawarma", 95, {"Slice chicken", "Wrap in bread", "Press on grill"}) {} };
class Kofta   : public BaseMeal { public: Kofta()   : BaseMeal("Kofta Sandwich", 110, {"Grill kofta", "Warm the bread", "Add salad"}) {} };

// ---- Concrete Components (Breakfast station) ----
class Foul    : public BaseMeal { public: Foul()    : BaseMeal("Foul Sandwich", 25, {"Heat foul", "Season with oil and lemon", "Fill the bread"}) {} };
class Taamiya : public BaseMeal { public: Taamiya() : BaseMeal("Taamiya Sandwich", 20, {"Fry taamiya", "Add salad", "Fill the bread"}) {} };
class Omelette: public BaseMeal { public: Omelette(): BaseMeal("Cheese Omelette", 35, {"Beat eggs", "Cook with cheese", "Fold and plate"}) {} };
