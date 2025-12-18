CXX = g++
CXXFLAGS = -std=c++17 -O2 -DNDEBUG -Wall -Wextra
LDLIBS = -pthread

TARGET = bank_operations

all: $(TARGET)

$(TARGET): src/bank_operations.cpp
	$(CXX) $(CXXFLAGS) src/bank_operations.cpp $(LDLIBS) -o $@

clean:
	rm -f $(TARGET)

.PHONY: all clean
