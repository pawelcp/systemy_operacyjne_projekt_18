CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -Isrc

BUILD_DIR = build

TARGET = $(BUILD_DIR)/montownia
SUPPLIER = $(BUILD_DIR)/supplier

SOURCES = src/main.cpp src/config/config.cpp src/processes/processes.cpp
HEADERS = src/config/config.h src/processes/processes.h

all: $(TARGET) $(SUPPLIER)

# Tworzenie katalogu na pliki wykonywalne
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Kompilacja programu glownego
$(TARGET): $(SOURCES) $(HEADERS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

# Kompilacja programu dostawcy
$(SUPPLIER): src/processes/supplier.cpp src/warehouse/component.h | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) src/processes/supplier.cpp -o $(SUPPLIER)

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET) $(SUPPLIER)

.PHONY: all run clean