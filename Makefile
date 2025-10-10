CXX = g++
CXX_FLAGS = -Wall -Wextra -std=c++11 -g
SFML_LIBS = -lsfml-graphics -lsfml-window -lsfml-system

# Directorios
SRC_DIR = src
APP_DIR = app
INCLUDE_DIR = include
BIN_DIR = bin
OUTPUT_DIR = output

# Fuentes
SOURCES = $(wildcard $(SRC_DIR)/*.cpp) $(APP_DIR)/visualizer.cpp
OBJECTS = $(SOURCES:.cpp=.o)
TARGET = $(BIN_DIR)/visualizer

# Regla principal
all: $(TARGET)

$(TARGET): $(OBJECTS)
	@mkdir -p $(BIN_DIR)
	$(CXX) $(OBJECTS) -o $(TARGET) $(SFML_LIBS)

%.o: %.cpp
	$(CXX) $(CXX_FLAGS) -I$(INCLUDE_DIR) -c $< -o $@

# Crear directorio de salida
$(OUTPUT_DIR)/files/grid.json:
	@mkdir -p $(OUTPUT_DIR)/files
	@echo "Se debe crear manualmente grid.json en $(OUTPUT_DIR)/files/"

# Copiar fuentes necesarias
copy-font:
	cp /usr/share/fonts/truetype/msttcorefonts/arial.ttf . || echo "Fuente no encontrada, usar arial.ttf local"

# Ejecutar
run: $(TARGET) copy-font
	./$(TARGET)

# Limpiar
clean:
	rm -f $(OBJECTS) $(TARGET)

.PHONY: all run clean copy-font