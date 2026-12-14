CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17
TARGET = montownia
SOURCES = src/main.cpp src/config.cpp
HEADERS = src/config.h

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean