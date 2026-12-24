#include "farm.hpp"
#include <cmath>
#include <iostream>
static int failed = 0;
#define CHECK(x) do { if (!(x)) { ++failed; std::cerr << "line " << __LINE__ << ": " #x "\n"; } } while (0)
template <class F> bool throws(F f) { try { f(); } catch (const std::exception&) { return true; } return false; }

int main() {
    { // a healthy cow gives 450 liters a month
        Farm f(2000, 1, 0); f.buy(std::make_unique<Cow>()); f.runMonth();
        CHECK(std::abs(f.lastSales() - 450) < 1e-9); CHECK(std::abs(f.capital() - 950) < 1e-9);
    }
    { // without a vet, a sick animal dies after more than two months
        Farm f(2000, 1, 0); f.buy(std::make_unique<Sheep>());
        f.runMonth({0}); CHECK(f.animalCount() == 1); CHECK(f.lastSales() == 0);
        f.runMonth(); CHECK(f.animalCount() == 0);
    }
    { // a vet heals three animals a month, not four
        Farm f(2000, 1, 0); f.hire(std::make_unique<Vet>("V"));
        for (int i = 0; i < 4; ++i) f.buy(std::make_unique<Chicken>());
        f.runMonth({0, 1, 2, 3});
        CHECK(!f.animal(2).sick()); CHECK(f.animal(3).sick()); CHECK(f.lastWages() == 550);
    }
    { // four engineers build a house in two months and cultivate nothing meanwhile
        Farm f(0, 0, 0); for (int i = 0; i < 4; ++i) f.hire(std::make_unique<Engineer>("E"));
        f.startHouse(); f.runMonth(); CHECK(f.houses() == 0); f.runMonth(); CHECK(f.houses() == 1); CHECK(f.land() == 0);
        f.runMonth(); CHECK(f.land() == 40);
    }
    { // rice is ripe after 3 months and one worker collects 10 square feet (5 kg)
        Farm f(0, 0, 20); f.hire(std::make_unique<FieldWorker>("W")); f.plant(Rice, 20);
        f.runMonth(); f.runMonth(); CHECK(f.lastSales() == 0);
        f.runMonth(); CHECK(std::abs(f.lastSales() - 6) < 1e-9);
        f.runMonth(); CHECK(std::abs(f.lastSales() - 6) < 1e-9);
        f.runMonth(); CHECK(f.lastSales() == 0);
    }
    { // limits
        Farm f(100, 1, 10);
        CHECK(throws([&] { f.buy(std::make_unique<Cow>()); }));
        CHECK(throws([&] { f.plant(Corn, 11); }));
        CHECK(throws([&] { f.startHouse(); }));
        Farm full(1000, 1, 0); for (int i = 0; i < 10; ++i) full.buy(std::make_unique<Chicken>());
        CHECK(throws([&] { full.buy(std::make_unique<Chicken>()); }));
    }
    std::cout << (failed ? "FAILED\n" : "All tests passed\n");
    return failed != 0;
}
