CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g -O2
CPPFLAGS = -Iinclude

APP_DIR = app
SRC_DIR = src
OBJ_DIR = obj
BIN_DIR = bin

APPS := $(notdir $(wildcard $(APP_DIR)/*.cpp))
APPS := $(APPS:.cpp=)
TARGETS := $(addprefix $(BIN_DIR)/, $(APPS))

SOURCES := $(wildcard $(SRC_DIR)/*.cpp)
COMMON_OBJECTS := $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SOURCES))

ALL_OBJECTS := $(COMMON_OBJECTS) $(patsubst %, $(OBJ_DIR)/%.o, $(APPS))
DEPS := $(ALL_OBJECTS:.o=.d)

.PHONY: all clean

all: $(TARGETS)

$(BIN_DIR)/%: $(OBJ_DIR)/%.o $(COMMON_OBJECTS)
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(OBJ_DIR)/%.o: $(APP_DIR)/%.cpp
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@ -MMD -MP

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@ -MMD -MP

clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

-include $(DEPS)
