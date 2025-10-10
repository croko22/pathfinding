#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <iostream>
#include <fstream>
#include <vector>
#include <thread>
#include <chrono>
#include <string>
#include <sstream>
#include <mutex>
#include <cmath>

// Incluir los algoritmos de pathfinding
#include "pathfinding/dijkstra.hpp"
#include "pathfinding/a_star.hpp"
#include "pathfinding/d_start.hpp"
// #include "pathfinding/bmssp.hpp" // Descomentar cuando esté disponible

using namespace std;

// Constantes
const int CELL_SIZE = 40;
const int SIDEBAR_WIDTH = 200;

// Estructura para configuración del grid
struct GridConfig {
    int rows, cols;
    pair<int, int> start;
    pair<int, int> goal;
    vector<pair<int, int>> obstacles;
};

// Variables globales para visualización
vector<vector<int>> grid;
vector<pair<int, int>> pathDijkstra, pathAStar, pathDStar, pathBMSSP;
vector<pair<int, int>> exploredDijkstra, exploredAStar, exploredDStar, exploredBMSSP;
mutex gridMutex;

// Tiempos y longitudes
double timeDijkstra = 0, timeAStar = 0, timeDStar = 0, timeBMSSP = 0;
double lengthDijkstra = 0, lengthAStar = 0, lengthDStar = 0, lengthBMSSP = 0;

// Función para leer grid.json
GridConfig readGridConfig(const string& filename) {
    GridConfig config;
    ifstream file(filename);
    string line;
    
    if (!file.is_open()) {
        cerr << "Error: No se pudo abrir " << filename << endl;
        return config;
    }
    
    while (getline(file, line)) {
        // Buscar rows
        if (line.find("\"rows\"") != string::npos) {
            size_t pos = line.find(":");
            config.rows = stoi(line.substr(pos + 1));
        }
        // Buscar cols
        else if (line.find("\"cols\"") != string::npos) {
            size_t pos = line.find(":");
            config.cols = stoi(line.substr(pos + 1));
        }
        // Buscar start
        else if (line.find("\"start\"") != string::npos) {
            getline(file, line); // Leer línea con coordenadas
            size_t first = line.find("[");
            size_t comma = line.find(",");
            size_t last = line.find("]");
            int x = stoi(line.substr(first + 1, comma - first - 1));
            int y = stoi(line.substr(comma + 1, last - comma - 1));
            config.start = {x, y};
        }
        // Buscar goal
        else if (line.find("\"goal\"") != string::npos) {
            getline(file, line);
            size_t first = line.find("[");
            size_t comma = line.find(",");
            size_t last = line.find("]");
            int x = stoi(line.substr(first + 1, comma - first - 1));
            int y = stoi(line.substr(comma + 1, last - comma - 1));
            config.goal = {x, y};
        }
        // Buscar obstacles
        else if (line.find("\"obstacles\"") != string::npos) {
            while (getline(file, line) && line.find("]") == string::npos) {
                if (line.find("[") != string::npos) {
                    size_t first = line.find("[");
                    size_t comma = line.find(",");
                    size_t last = line.find("]");
                    if (first != string::npos && comma != string::npos && last != string::npos) {
                        int x = stoi(line.substr(first + 1, comma - first - 1));
                        int y = stoi(line.substr(comma + 1, last - comma - 1));
                        config.obstacles.push_back({x, y});
                    }
                }
            }
        }
    }
    
    file.close();
    return config;
}

// Función para inicializar el grid basado en la configuración
void initializeGrid(const GridConfig& config) {
    grid.clear();
    grid.resize(config.rows, vector<int>(config.cols, 1)); // 1 = libre
    
    // Marcar obstáculos
    for (const auto& obs : config.obstacles) {
        if (obs.first < config.rows && obs.second < config.cols) {
            grid[obs.first][obs.second] = 0; // 0 = obstáculo
        }
    }
}

// Funciones de los algoritmos (placeholders - integrar con tus implementaciones)
void runDijkstra(const GridConfig& config) {
    lock_guard<mutex> lock(gridMutex);
    
    // Limpiar resultados anteriores
    exploredDijkstra.clear();
    pathDijkstra.clear();
    
    // SIMULACIÓN - Reemplazar con algoritmo real
    auto start = chrono::high_resolution_clock::now();
    
    // Aquí integrar con tu implementación de Dijkstra
    // Por ahora simulamos con un delay
    this_thread::sleep_for(chrono::milliseconds(500));
    
    // Simular exploración
    for (int i = 0; i < config.rows; i++) {
        for (int j = 0; j < config.cols; j++) {
            if (grid[i][j] == 1 && rand() % 3 == 0) {
                exploredDijkstra.push_back({i, j});
                this_thread::sleep_for(chrono::milliseconds(10));
            }
        }
    }
    
    // Simular camino (solo para demo)
    int currentX = config.start.first, currentY = config.start.second;
    while (currentX != config.goal.first || currentY != config.goal.second) {
        pathDijkstra.push_back({currentX, currentY});
        if (currentX < config.goal.first) currentX++;
        else if (currentX > config.goal.first) currentX--;
        if (currentY < config.goal.second) currentY++;
        else if (currentY > config.goal.second) currentY--;
        this_thread::sleep_for(chrono::milliseconds(50));
    }
    pathDijkstra.push_back(config.goal);
    
    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double> duration = end - start;
    timeDijkstra = duration.count();
    lengthDijkstra = pathDijkstra.size();
}

void runAStar(const GridConfig& config) {
    // Implementación similar a runDijkstra
    // Integrar con tu A*
}

void runDStarLite(const GridConfig& config) {
    // Implementación similar a runDijkstra  
    // Integrar con tu D*-Lite
}

void runBMSSP(const GridConfig& config) {
    // Implementación similar a runDijkstra
    // Integrar con tu BMSSP
}

int main() {
    // Leer configuración
    GridConfig config = readGridConfig("output/files/grid.json");
    if (config.rows == 0 || config.cols == 0) {
        cerr << "Error: Configuración del grid inválida" << endl;
        return -1;
    }
    
    initializeGrid(config);
    
    // Crear ventana
    int windowWidth = config.cols * CELL_SIZE + SIDEBAR_WIDTH;
    int windowHeight = config.rows * CELL_SIZE;
    sf::RenderWindow window(sf::VideoMode(windowWidth, windowHeight), "Pathfinding Visualizer");
    
    // Cargar fuente
    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        cerr << "Error: No se pudo cargar arial.ttf" << endl;
        // Continuar sin fuente
    }
    
    // Crear botones
    vector<sf::RectangleShape> buttons;
    vector<sf::Text> buttonTexts;
    vector<string> algorithmNames = {"Dijkstra", "A*", "D*-Lite", "BMSSP"};
    vector<sf::Color> buttonColors = {sf::Color::Green, sf::Color::Red, sf::Color::Blue, sf::Color::Magenta};
    
    for (int i = 0; i < 4; i++) {
        sf::RectangleShape button(sf::Vector2f(150, 30));
        button.setPosition(windowWidth - 170, 50 + i * 50);
        button.setFillColor(buttonColors[i]);
        button.setOutlineThickness(2);
        button.setOutlineColor(sf::Color::White);
        buttons.push_back(button);
        
        sf::Text text(algorithmNames[i], font, 16);
        text.setPosition(windowWidth - 165, 55 + i * 50);
        text.setFillColor(sf::Color::White);
        buttonTexts.push_back(text);
    }
    
    // Texto para métricas
    sf::Text metricsText("", font, 14);
    metricsText.setPosition(windowWidth - 170, 250);
    metricsText.setFillColor(sf::Color::Black);
    
    // Formas para celdas
    sf::RectangleShape cell(sf::Vector2f(CELL_SIZE - 1, CELL_SIZE - 1));
    sf::RectangleShape obstacle(sf::Vector2f(CELL_SIZE - 1, CELL_SIZE - 1));
    obstacle.setFillColor(sf::Color::Black);
    
    sf::RectangleShape startCell(sf::Vector2f(CELL_SIZE - 1, CELL_SIZE - 1));
    startCell.setFillColor(sf::Color::Blue);
    
    sf::RectangleShape goalCell(sf::Vector2f(CELL_SIZE - 1, CELL_SIZE - 1));
    goalCell.setFillColor(sf::Color::Red);
    
    sf::RectangleShape exploredCell(sf::Vector2f(CELL_SIZE - 1, CELL_SIZE - 1));
    exploredCell.setFillColor(sf::Color(255, 182, 193)); // Rosa
    
    // Colores para caminos
    vector<sf::Color> pathColors = {
        sf::Color::Green,   // Dijkstra
        sf::Color::Yellow,  // A*
        sf::Color::Cyan,    // D*-Lite  
        sf::Color::Magenta  // BMSSP
    };
    
    // Bucle principal
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            
            if (event.type == sf::Event::MouseButtonPressed) {
                if (event.mouseButton.button == sf::Mouse::Left) {
                    sf::Vector2i mousePos = sf::Mouse::getPosition(window);
                    
                    // Verificar clics en botones
                    for (int i = 0; i < buttons.size(); i++) {
                        if (buttons[i].getGlobalBounds().contains(mousePos.x, mousePos.y)) {
                            switch (i) {
                                case 0: thread(runDijkstra, config).detach(); break;
                                case 1: thread(runAStar, config).detach(); break;
                                case 2: thread(runDStarLite, config).detach(); break;
                                case 3: thread(runBMSSP, config).detach(); break;
                            }
                        }
                    }
                }
            }
        }
        
        window.clear(sf::Color::White);
        
        // Dibujar grid
        for (int i = 0; i < config.rows; i++) {
            for (int j = 0; j < config.cols; j++) {
                if (grid[i][j] == 0) { // Obstáculo
                    obstacle.setPosition(j * CELL_SIZE, i * CELL_SIZE);
                    window.draw(obstacle);
                } else {
                    cell.setPosition(j * CELL_SIZE, i * CELL_SIZE);
                    cell.setFillColor(sf::Color::White);
                    cell.setOutlineThickness(1);
                    cell.setOutlineColor(sf::Color(200, 200, 200));
                    window.draw(cell);
                }
            }
        }
        
        // Dibujar celdas exploradas
        lock_guard<mutex> lock(gridMutex);
        
        // Dijkstra
        for (const auto& pos : exploredDijkstra) {
            exploredCell.setPosition(pos.second * CELL_SIZE, pos.first * CELL_SIZE);
            exploredCell.setFillColor(sf::Color(255, 182, 193)); // Rosa
            window.draw(exploredCell);
        }
        
        // A* (similar para los otros)
        
        // Dibujar caminos
        for (int i = 0; i < pathDijkstra.size(); i++) {
            cell.setPosition(pathDijkstra[i].second * CELL_SIZE, pathDijkstra[i].first * CELL_SIZE);
            cell.setFillColor(pathColors[0]);
            cell.setOutlineThickness(0);
            window.draw(cell);
        }
        
        // Dibujar inicio y meta
        startCell.setPosition(config.start.second * CELL_SIZE, config.start.first * CELL_SIZE);
        window.draw(startCell);
        
        goalCell.setPosition(config.goal.second * CELL_SIZE, config.goal.first * CELL_SIZE);
        window.draw(goalCell);
        
        // Dibujar botones
        for (int i = 0; i < buttons.size(); i++) {
            window.draw(buttons[i]);
            window.draw(buttonTexts[i]);
        }
        
        // Actualizar y mostrar métricas
        stringstream metrics;
        metrics << "MÉTRICAS:\n\n";
        metrics << "Dijkstra:\n";
        metrics << "Tiempo: " << timeDijkstra << "s\n";
        metrics << "Longitud: " << lengthDijkstra << "\n\n";
        
        metrics << "A*:\n"; 
        metrics << "Tiempo: " << timeAStar << "s\n";
        metrics << "Longitud: " << lengthAStar << "\n\n";
        
        metrics << "D*-Lite:\n";
        metrics << "Tiempo: " << timeDStar << "s\n";  
        metrics << "Longitud: " << lengthDStar << "\n\n";
        
        metrics << "BMSSP:\n";
        metrics << "Tiempo: " << timeBMSSP << "s\n";
        metrics << "Longitud: " << lengthBMSSP;
        
        metricsText.setString(metrics.str());
        window.draw(metricsText);
        
        window.display();
    }
    
    return 0;
}