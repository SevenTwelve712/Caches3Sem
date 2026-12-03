DEBUG ?= 0
CXXFLAGS = -std=c++20 -MMD -MP
ifeq ($(DEBUG), 1)
	CXXFLAGS += -O0 -g
else
	CXXFLAGS += -O2
endif

# прочие флаги
BUILD_DIR = build

CXX = g++
WARN_FLAGS = -Wall -Wextra -Wpedantic -Wshadow -Wnon-virtual-dtor \
             -Wold-style-cast -Wcast-align -Wunused -Woverloaded-virtual \
             -Wconversion -Wsign-conversion -Wnull-dereference \
             -Wdouble-promotion -Wformat=2 

SOURCES = caches.cpp tests.cpp main.cpp
OBJECTS = $(SOURCES:%.cpp=$(BUILD_DIR)/%.o)
DEPS = $(SOURCES:%.cpp=$(BUILD_DIR)/%.d)
EXECUTABLE = caches.out

.PHONY: all clean run test

all: $(EXECUTABLE)

$(EXECUTABLE): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $(EXECUTABLE) $(LDFLAGS)

$(BUILD_DIR)/%.o: %.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(WARN_FLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

-include $(DEPS)

clean:
	rm -f $(EXECUTABLE) $(OBJECTS) $(DEPS)
	rm -r build

check_debug:
	echo $(DEBUG)
