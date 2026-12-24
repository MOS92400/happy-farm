// Runs one year on a small farm. The report goes to the screen and to farm_report.txt.
#include "farm.hpp"
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <random>

int main(int argc, char** argv) {
    unsigned seed = argc > 1 ? (unsigned)std::strtoul(argv[1], nullptr, 10) : 1;
    std::mt19937 rng(seed);
    std::bernoulli_distribution fallsSick(0.08);

    Farm farm(20000, 1, 60);
    farm.hire(std::make_unique<Vet>("Vet"));
    for (int i = 0; i < 2; ++i) farm.hire(std::make_unique<FieldWorker>("Field worker"));
    for (int i = 0; i < 4; ++i) farm.hire(std::make_unique<Engineer>("Engineer"));
    for (int i = 0; i < 6; ++i) farm.buy(std::make_unique<Cow>());
    for (int i = 0; i < 4; ++i) farm.buy(std::make_unique<Sheep>());
    farm.plant(Rice, 20);
    farm.plant(Wheat, 20);
    farm.plant(Corn, 20);

    std::ofstream file("farm_report.txt");
    if (!file) { std::cerr << "Can't write farm_report.txt\n"; return 1; }
    for (int m = 1; m <= 12; ++m) {
        if (m == 3) farm.startHouse();
        std::vector<std::size_t> sick;
        for (std::size_t i = 0; i < farm.animalCount(); ++i) if (fallsSick(rng)) sick.push_back(i);
        farm.runMonth(sick);
        farm.report(std::cout);
        farm.report(file);
    }
}
