// Happy Farm: a month-by-month farm simulation.
#pragma once
#include <memory>
#include <ostream>
#include <stdexcept>
#include <string>
#include <vector>

// ---------- Products and animals ----------
struct Product { std::string name; std::string unit; double price; };

class Animal {
public:
    virtual ~Animal() = default;
    virtual std::string kind() const = 0;
    virtual double price() const = 0;
    virtual Product product() const = 0;
    virtual double monthlyOutput() const = 0;   // for a healthy animal, 30-day month

    bool sick() const { return sickMonths_ > 0; }
    bool dead() const { return sickMonths_ > 2; } // dies after more than two months
    void fallSick() { if (!sick()) sickMonths_ = 1; }
    void heal() { sickMonths_ = 0; }
    void endMonth() { if (sick()) ++sickMonths_; }
private:
    int sickMonths_ = 0;
};
class Cow : public Animal {
public:
    std::string kind() const override { return "Cow"; }
    double price() const override { return 1500; }
    Product product() const override { return {"Milk", "liters", 1.0}; }
    double monthlyOutput() const override { return 15 * 30; }
};
class Sheep : public Animal {
public:
    std::string kind() const override { return "Sheep"; }
    double price() const override { return 300; }
    Product product() const override { return {"Wool", "kg", 6.0}; }
    double monthlyOutput() const override { return 5; }
};
class Chicken : public Animal {
public:
    std::string kind() const override { return "Chicken"; }
    double price() const override { return 10; }
    Product product() const override { return {"Eggs", "eggs", 0.15}; }
    double monthlyOutput() const override { return 30; }
};

// ---------- Crops ----------
struct CropType { std::string name; int monthsToGrow; double pricePerKg; };
inline const CropType Rice{"Rice", 3, 1.2}, Wheat{"Wheat", 4, 0.9}, Corn{"Corn", 6, 1.6};

class Field {
public:
    Field(CropType crop, int squareFeet) : crop_(std::move(crop)), sqft_(squareFeet) {
        if (squareFeet <= 0) throw std::invalid_argument("A field needs a positive size");
    }
    const CropType& crop() const { return crop_; }
    int sqft() const { return sqft_; }
    void grow() { if (!ripe()) ++age_; }
    bool ripe() const { return age_ >= crop_.monthsToGrow; }
    // Takes up to `limit` square feet. 10 square feet give 5 kg.
    // The crop is replanted once the whole field is harvested.
    double harvest(int limit) {
        if (!ripe()) return 0;
        int take = std::min(limit, sqft_ - taken_);
        taken_ += take;
        if (taken_ == sqft_) { taken_ = 0; age_ = 0; }
        lastTaken_ = take;
        return take * 0.5;
    }
    int lastTaken() const { return lastTaken_; }
private:
    CropType crop_;
    int sqft_, age_ = 0, taken_ = 0, lastTaken_ = 0;
};

// ---------- People ----------
class Person {
public:
    explicit Person(std::string name) : name_(std::move(name)) {}
    virtual ~Person() = default;
    const std::string& name() const { return name_; }
    virtual std::string job() const = 0;
    virtual double monthlyPay() const = 0;
    virtual void startMonth() {}
private:
    std::string name_;
};
class Vet : public Person {
public:
    using Person::Person;
    static constexpr int MaxHealed = 3;
    std::string job() const override { return "Vet"; }
    double monthlyPay() const override { return 400 + 50 * healed_; }
    void startMonth() override { healed_ = 0; }
    bool heal(Animal& a) {
        if (healed_ == MaxHealed || !a.sick() || a.dead()) return false;
        a.heal(); ++healed_; return true;
    }
private:
    int healed_ = 0;
};
class FieldWorker : public Person {
public:
    using Person::Person;
    static constexpr int SqftPerMonth = 10;
    std::string job() const override { return "Field worker"; }
    double monthlyPay() const override { return 250; }
};
class Engineer : public Person {
public:
    using Person::Person;
    static constexpr int SqftPerMonth = 10;
    std::string job() const override { return "Engineer"; }
    double monthlyPay() const override { return 500; }
};

// ---------- The farm ----------
struct Stock { Product product; double amount; };

class Farm {
public:
    static constexpr int HouseCapacity = 10, EngineersPerHouse = 4, MonthsPerHouse = 2;

    Farm(double capital, int houses, int land);
    void hire(std::unique_ptr<Person> p) { people_.push_back(std::move(p)); }
    void buy(std::unique_ptr<Animal> a);          // throws if there is no room or money
    void plant(const CropType& crop, int sqft);   // throws if there is no free land
    void startHouse();                            // needs 4 engineers, who then stop cultivating
    void runMonth(const std::vector<std::size_t>& newlySick = {});
    void report(std::ostream& out) const;

    double capital() const { return capital_; }
    int month() const { return month_; }
    int houses() const { return houses_; }
    int land() const { return land_; }
    int freeLand() const;
    Animal& animal(std::size_t i) { return *animals_.at(i); }
    std::size_t animalCount() const { return animals_.size(); }
    double lastSales() const { return sales_; }
    double lastWages() const { return wages_; }
private:
    template <class T> std::vector<T*> staff() const;
    void addStock(const Product& p, double amount);

    double capital_; int houses_, land_, month_ = 0, buildMonths_ = 0;
    double sales_ = 0, wages_ = 0;
    std::vector<std::unique_ptr<Person>> people_;
    std::vector<std::unique_ptr<Animal>> animals_;
    std::vector<Field> fields_;
    std::vector<Stock> stock_;
};
