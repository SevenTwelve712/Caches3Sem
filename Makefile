DEBUG ?= 0
CXXFLAGS = -std=c++20 -MMD -MP -Iinclude -Isrc
ifeq ($(DEBUG), 1)
	CXXFLAGS += -O0 -g
else
	CXXFLAGS += -O2
endif

BUILD_DIR = build
CXX = g++
WARN_FLAGS = -Wall -Wextra -Wpedantic -Wshadow -Wnon-virtual-dtor \
             -Wold-style-cast -Wcast-align -Wunused -Woverloaded-virtual \
             -Wconversion -Wsign-conversion -Wnull-dereference \
             -Wdouble-promotion -Wformat=2

SOURCES = src/caches.cpp tests/tests.cpp main.cpp
OBJECTS = $(SOURCES:%.cpp=$(BUILD_DIR)/%.o)
DEPS = $(SOURCES:%.cpp=$(BUILD_DIR)/%.d)
EXECUTABLE = caches.out

.PHONY: all clean check_debug

all: $(EXECUTABLE)

$(EXECUTABLE): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $@ $(LDFLAGS)

# Создаём нужную подпапку перед записью .o и .d
$(BUILD_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(WARN_FLAGS) -c $< -o $@

-include $(DEPS)

clean:
	rm -f $(EXECUTABLE)
	rm -rf $(BUILD_DIR)

check_debug:
	@echo $(DEBUG)
