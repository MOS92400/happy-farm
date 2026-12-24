# Happy Farm

A farm simulation in C++17. It is a small example of object-oriented programming: animals and people share base classes, and the farm works with them without knowing their exact type.

Each month the vet heals animals, healthy animals produce, crops grow, field workers harvest, engineers cultivate land or build animal houses, everything is sold and wages are paid.

## Run it

```
make
./farm        # one year, random sickness with seed 1
./farm 42     # another seed
make test
```

The report is printed and saved in `farm_report.txt`.

## Rules

- A cow gives 15 liters of milk a day, a chicken one egg a day, a sheep 5 kg of wool a month. A month has 30 days.
- A sick animal gives nothing and dies if it stays sick for more than two months. A vet heals 3 animals a month.
- Rice takes 3 months to grow, wheat 4, corn 6. Ten square feet give 5 kg.
- A field worker harvests 10 square feet a month.
- An engineer cultivates 10 square feet a month. A house takes 4 engineers and 2 months, and they don't cultivate during that time.
- A house holds 10 animals.

Prices and wages are made up. Change them in `farm.hpp`.

## Where the OOP ideas are

- Abstraction: `Animal` and `Person` say what every animal or person can do.
- Inheritance: `Cow`, `Sheep`, `Chicken`, `Vet`, `FieldWorker`, `Engineer`.
- Polymorphism: `Farm` calls `monthlyOutput()` and `monthlyPay()` on base class pointers.
- Encapsulation: only `Farm` can change its capital, land and houses.

The project started from an exercise in an object-oriented programming course.

MIT license.
