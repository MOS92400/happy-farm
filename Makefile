CXXFLAGS = -std=c++17 -Wall -Wextra -O2

farm: main.cpp farm.cpp farm.hpp
	$(CXX) $(CXXFLAGS) main.cpp farm.cpp -o farm

test: test.cpp farm.cpp farm.hpp
	$(CXX) $(CXXFLAGS) test.cpp farm.cpp -o farm_test && ./farm_test

clean:
	rm -f farm farm_test farm_report.txt

.PHONY: test clean
