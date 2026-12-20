CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -Isrc

BUILD_DIR = build

TARGET = $(BUILD_DIR)/montownia
SUPPLIER = $(BUILD_DIR)/supplier

SOURCES = src/main.cpp src/config/config.cpp src/processes/processes.cpp
HEADERS = src/config/config.h src/processes/processes.h

IPC_SOURCES = src/ipc/sharedMemory.cpp src/ipc/semaphores.cpp
IPC_HEADERS = src/ipc/sharedMemory.h src/ipc/semaphores.h src/warehouse/warehouse.h

all: $(TARGET) $(SUPPLIER)

# Tworzenie katalogu na pliki wykonywalne
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Kompilacja programu glownego
$(TARGET): $(SOURCES) $(HEADERS) $(IPC_SOURCES) $(IPC_HEADERS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(SOURCES) $(IPC_SOURCES) -o $(TARGET)

# Kompilacja programu dostawcy
$(SUPPLIER): src/processes/supplier.cpp src/warehouse/component.h $(IPC_SOURCES) $(IPC_HEADERS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) src/processes/supplier.cpp $(IPC_SOURCES) -o $(SUPPLIER)

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET) $(SUPPLIER)

.PHONY: all run clean