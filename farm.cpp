#include "farm.hpp"
#include <algorithm>
#include <iomanip>

Farm::Farm(double capital, int houses, int land) : capital_(capital), houses_(houses), land_(land) {
    if (capital < 0 || houses < 0 || land < 0) throw std::invalid_argument("Start values can't be negative");
}

template <class T> std::vector<T*> Farm::staff() const {
    std::vector<T*> found;
    for (auto& p : people_) if (auto* t = dynamic_cast<T*>(p.get())) found.push_back(t);
    return found;
}

int Farm::freeLand() const {
    int used = 0;
    for (auto& f : fields_) used += f.sqft();
    return land_ - used;
}

void Farm::buy(std::unique_ptr<Animal> a) {
    if ((int)animals_.size() >= houses_ * HouseCapacity) throw std::runtime_error("No room: build an animal house first");
    if (a->price() > capital_) throw std::runtime_error("Not enough money for a " + a->kind());
    capital_ -= a->price();
    animals_.push_back(std::move(a));
}

void Farm::plant(const CropType& crop, int sqft) {
    if (sqft > freeLand()) throw std::runtime_error("Not enough free land for " + crop.name);
    fields_.emplace_back(crop, sqft);
}

void Farm::startHouse() {
    if (buildMonths_ > 0) throw std::runtime_error("A house is already being built");
    if ((int)staff<Engineer>().size() < EngineersPerHouse) throw std::runtime_error("A house needs 4 engineers");
    buildMonths_ = MonthsPerHouse;
}

void Farm::addStock(const Product& p, double amount) {
    if (amount <= 0) return;
    for (auto& s : stock_) if (s.product.name == p.name) { s.amount += amount; return; }
    stock_.push_back({p, amount});
}

void Farm::runMonth(const std::vector<std::size_t>& newlySick) {
    ++month_;
    stock_.clear();
    for (auto& p : people_) p->startMonth();

    // Health first: a sick animal gives nothing until a vet heals it.
    for (auto i : newlySick) animals_.at(i)->fallSick();
    for (auto* v : staff<Vet>()) for (auto& a : animals_) v->heal(*a);
    for (auto& a : animals_) if (!a->sick()) addStock(a->product(), a->monthlyOutput());
    for (auto& a : animals_) a->endMonth();
    animals_.erase(std::remove_if(animals_.begin(), animals_.end(), [](auto& a) { return a->dead(); }), animals_.end());

    // An engineer builds or cultivates, never both in the same month.
    int engineers = (int)staff<Engineer>().size();
    if (buildMonths_ > 0) {
        engineers -= EngineersPerHouse;
        if (--buildMonths_ == 0) ++houses_;
    }
    land_ += std::max(0, engineers) * Engineer::SqftPerMonth;

    // Crops grow, then field workers collect what is ripe.
    int hands = (int)staff<FieldWorker>().size() * FieldWorker::SqftPerMonth;
    for (auto& f : fields_) {
        f.grow();
        if (hands > 0 && f.ripe()) {
            double kg = f.harvest(hands);
            hands -= f.lastTaken();
            addStock({f.crop().name, "kg", f.crop().pricePerKg}, kg);
        }
    }

    sales_ = wages_ = 0;
    for (auto& s : stock_) sales_ += s.amount * s.product.price;
    for (auto& p : people_) wages_ += p->monthlyPay();
    capital_ += sales_ - wages_;
}

void Farm::report(std::ostream& out) const {
    out << std::fixed << std::setprecision(2)
        << "Month " << month_ << " | capital " << capital_ << " | sales " << sales_ << " | wages " << wages_ << '\n'
        << "  animals " << animals_.size() << "/" << houses_ * HouseCapacity
        << ", land " << land_ << " sq ft (" << freeLand() << " free)\n";
    for (auto& s : stock_) out << "  sold " << s.amount << ' ' << s.product.unit << " of " << s.product.name << '\n';
}
