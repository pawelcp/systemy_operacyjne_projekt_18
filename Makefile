CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -Isrc

BUILD_DIR = build

TARGET = $(BUILD_DIR)/montownia
SUPPLIER = $(BUILD_DIR)/supplier
STATION = $(BUILD_DIR)/station
RECEIVER = $(BUILD_DIR)/receiver

SOURCES = src/main.cpp src/config/config.cpp src/processes/processes.cpp
HEADERS = src/config/config.h src/processes/processes.h

IPC_SOURCES = src/ipc/sharedMemory.cpp src/ipc/semaphores.cpp
IPC_HEADERS = src/ipc/sharedMemory.h src/ipc/semaphores.h

WAREHOUSE_SOURCES = src/warehouse/warehouse.cpp
WAREHOUSE_HEADERS = src/warehouse/warehouse.h src/warehouse/component.h src/warehouse/station.h

CONVEYOR_SOURCES = src/conveyor/conveyor.cpp
CONVEYOR_HEADERS = src/conveyor/conveyor.h src/conveyor/product.h

TRUCK_SOURCES = src/truck/truck.cpp
TRUCK_HEADERS = src/truck/truck.h

COMMON_HEADERS = $(IPC_HEADERS) $(WAREHOUSE_HEADERS) $(CONVEYOR_HEADERS)

all: $(TARGET) $(SUPPLIER) $(STATION) $(RECEIVER)

# Tworzenie katalogu na pliki wykonywalne
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Kompilacja programu glownego
$(TARGET): $(SOURCES) $(HEADERS) $(IPC_SOURCES) $(COMMON_HEADERS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(SOURCES) $(IPC_SOURCES) -o $@

# Kompilacja dostawcy
$(SUPPLIER): src/processes/supplier.cpp $(IPC_SOURCES) $(WAREHOUSE_SOURCES) $(COMMON_HEADERS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) src/processes/supplier.cpp $(IPC_SOURCES) $(WAREHOUSE_SOURCES) -o $@

# Kompilacja stanowiska produkcyjnego
$(STATION): src/processes/station.cpp $(IPC_SOURCES) $(WAREHOUSE_SOURCES) $(CONVEYOR_SOURCES) $(COMMON_HEADERS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) src/processes/station.cpp $(IPC_SOURCES) $(WAREHOUSE_SOURCES) $(CONVEYOR_SOURCES) -o $@

# Kompilacja odbiorcy
$(RECEIVER): src/processes/receiver.cpp $(TRUCK_SOURCES) $(TRUCK_HEADERS) $(IPC_SOURCES) $(CONVEYOR_SOURCES) $(COMMON_HEADERS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) src/processes/receiver.cpp $(TRUCK_SOURCES) $(IPC_SOURCES) $(CONVEYOR_SOURCES) -o $@

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET) $(SUPPLIER) $(STATION) $(RECEIVER)

.PHONY: all run clean