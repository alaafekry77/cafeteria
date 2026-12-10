// The "BEFORE" design (what the report compares against). Compiles, but it is a bad design.
#include <iostream>
#include <string>

// Problem 1 (-> Factory Method): the order code knows every concrete meal.
// Problem 2 (-> Decorator): one class per meal+add-on combination => class explosion.
class Meal { public: virtual ~Meal() = default; virtual double cost() const = 0; };
class Burger : public Meal { public: double cost() const override { return 120; } };
class BurgerWithCheese : public Meal { public: double cost() const override { return 135; } };
class BurgerWithCheeseAndFries : public Meal { public: double cost() const override { return 155; } };
class BurgerWithDoubleCheese : public Meal { public: double cost() const override { return 150; } };
// ... and the same again for Shawarma, Kofta, Foul, Taamiya, Omelette x every add-on combination ...

// Problem 3 (-> Observer): the order calls every screen by hand.
class CustomerApp { public: void show(const std::string& m) { std::cout << "[App] " << m << "\n"; } };
class KitchenScreen { public: void show(const std::string& m) { std::cout << "[Kitchen] " << m << "\n"; } };

class OrderManager {
    CustomerApp app; KitchenScreen kitchen;          // hard-wired to concrete classes
public:
    Meal* createMeal(const std::string& type) {      // must be edited for EVERY new meal
        if (type == "burger") return new Burger();
        else if (type == "burger+cheese") return new BurgerWithCheese();
        else if (type == "burger+cheese+fries") return new BurgerWithCheeseAndFries();
        else if (type == "burger+double cheese") return new BurgerWithDoubleCheese();
        return nullptr;
    }
    void changeStatus(const std::string& status) {   // must be edited for EVERY new channel (SMS, ...)
        app.show("Order is " + status);
        kitchen.show("Order is " + status);
    }
};

int main() {
    OrderManager m;
    Meal* meal = m.createMeal("burger+cheese");
    std::cout << meal->cost() << "\n";
    m.changeStatus("Preparing");
    delete meal;
}
