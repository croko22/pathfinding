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
#include <queue>
#include <algorithm>

// Incluir los algoritmos de pathfinding
#include "pathfinding/a_star.hpp"
#include "pathfinding/d_start.hpp"
#include "components/grid.hpp"

using namespace std;

// Constantes
const int CELL_SIZE = 40;
const int SIDEBAR_WIDTH = 250;

// Estructura para configuración del grid
struct GridConfig {
    int rows, cols;
    pair<int, int> start;
    pair<int, int> goal;
    vector<pair<int, int>> obstacles;
};

// Variables globales para visualización
vector<vector<int>> gridVisualization;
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
    
    std::cout << "DEBUG: Intentando abrir " << filename << std::endl;
    
    if (!file.is_open()) {
        std::cerr << "ERROR: No se pudo abrir el archivo: " << filename << std::endl;
        return config;
    }
    
    std::cout << "DEBUG: Archivo abierto exitosamente" << std::endl;
    
    string line;
    string jsonContent;
    
    // Leer todo el contenido
    while (getline(file, line)) {
        jsonContent += line;
    }
    file.close();
    
    std::cout << "DEBUG: Contenido JSON leído: " << jsonContent.length() << " caracteres" << std::endl;
    
    // Eliminar espacios y newlines para simplificar el parsing
    string cleanContent;
    for (char c : jsonContent) {
        if (!isspace(c)) {
            cleanContent += c;
        }
    }
    
    std::cout << "DEBUG: Contenido limpio: " << cleanContent << std::endl;
    
    try {
        // Parsear rows
        size_t rowsPos = cleanContent.find("\"rows\":");
        if (rowsPos != string::npos) {
            size_t start = cleanContent.find(":", rowsPos) + 1;
            size_t end = cleanContent.find(",", start);
            if (end == string::npos) end = cleanContent.find("}", start);
            string rowsStr = cleanContent.substr(start, end - start);
            config.rows = stoi(rowsStr);
            std::cout << "DEBUG: rows = " << config.rows << std::endl;
        }
        
        // Parsear cols
        size_t colsPos = cleanContent.find("\"cols\":");
        if (colsPos != string::npos) {
            size_t start = cleanContent.find(":", colsPos) + 1;
            size_t end = cleanContent.find(",", start);
            if (end == string::npos) end = cleanContent.find("}", start);
            string colsStr = cleanContent.substr(start, end - start);
            config.cols = stoi(colsStr);
            std::cout << "DEBUG: cols = " << config.cols << std::endl;
        }
        
        // Parsear start
        size_t startPos = cleanContent.find("\"start\":[");
        if (startPos != string::npos) {
            size_t bracketStart = cleanContent.find("[", startPos) + 1;
            size_t bracketEnd = cleanContent.find("]", bracketStart);
            string startStr = cleanContent.substr(bracketStart, bracketEnd - bracketStart);
            size_t comma = startStr.find(",");
            int startX = stoi(startStr.substr(0, comma));
            int startY = stoi(startStr.substr(comma + 1));
            config.start = {startX, startY};
            std::cout << "DEBUG: start = [" << startX << ", " << startY << "]" << std::endl;
        }
        
        // Parsear goal
        size_t goalPos = cleanContent.find("\"goal\":[");
        if (goalPos != string::npos) {
            size_t bracketStart = cleanContent.find("[", goalPos) + 1;
            size_t bracketEnd = cleanContent.find("]", bracketStart);
            string goalStr = cleanContent.substr(bracketStart, bracketEnd - bracketStart);
            size_t comma = goalStr.find(",");
            int goalX = stoi(goalStr.substr(0, comma));
            int goalY = stoi(goalStr.substr(comma + 1));
            config.goal = {goalX, goalY};
            std::cout << "DEBUG: goal = [" << goalX << ", " << goalY << "]" << std::endl;
        }
        
                // Parsear obstacles - VERSIÓN CORREGIDA
        size_t obstaclesPos = cleanContent.find("\"obstacles\":[");
        if (obstaclesPos != string::npos) {
            std::cout << "DEBUG: Encontrado array de obstáculos" << std::endl;
            
            size_t arrayStart = obstaclesPos + 13; // después de "\"obstacles\":["
            size_t arrayEnd = cleanContent.find("]]", arrayStart);
            if (arrayEnd == string::npos) {
                arrayEnd = cleanContent.find("]", arrayStart);
            } else {
                arrayEnd += 1; // incluir el último ]
            }
            
            if (arrayEnd != string::npos) {
                string obstaclesArray = cleanContent.substr(arrayStart, arrayEnd - arrayStart);
                std::cout << "DEBUG: Array de obstáculos: " << obstaclesArray << std::endl;
                
                size_t pos = 0;
                int obstacleCount = 0;
                
                while ((pos = obstaclesArray.find("[", pos)) != string::npos) {
                    size_t endPos = obstaclesArray.find("]", pos);
                    if (endPos == string::npos) break;
                    
                    string obstacleStr = obstaclesArray.substr(pos + 1, endPos - pos - 1);
                    size_t comma = obstacleStr.find(",");
                    
                    if (comma != string::npos) {
                        string xStr = obstacleStr.substr(0, comma);
                        string yStr = obstacleStr.substr(comma + 1);
                        
                        // Limpiar y verificar que no estén vacías
                        xStr.erase(remove_if(xStr.begin(), xStr.end(), ::isspace), xStr.end());
                        yStr.erase(remove_if(yStr.begin(), yStr.end(), ::isspace), yStr.end());
                        
                        if (!xStr.empty() && !yStr.empty()) {
                            try {
                                int obsX = stoi(xStr);
                                int obsY = stoi(yStr);
                                config.obstacles.push_back({obsX, obsY});
                                obstacleCount++;
                            } catch (const exception& e) {
                                std::cerr << "ERROR convirtiendo obstáculo: " << obstacleStr << " - " << e.what() << std::endl;
                            }
                        }
                    }
                    pos = endPos + 1;
                }
                std::cout << "DEBUG: obstacles count = " << obstacleCount << std::endl;
            }
        }
        
    } catch (const exception& e) {
        std::cerr << "ERROR en parsing JSON: " << e.what() << std::endl;
        return GridConfig(); // Retorna config vacía
    }
    
    std::cout << "DEBUG: JSON parsing completado exitosamente" << std::endl;
    return config;
}


// Función para inicializar el grid basado en la configuración
void initializeGrid(const GridConfig& config) {
    std::cout << "DEBUG: Inicializando grid de " << config.rows << "x" << config.cols << std::endl;
    
    gridVisualization.clear();
    gridVisualization.resize(config.rows, vector<int>(config.cols, 1)); // 1 = libre
    
    std::cout << "DEBUG: Grid base creado, marcando obstáculos..." << std::endl;
    
    // Marcar obstáculos
    for (const auto& obs : config.obstacles) {
        if (obs.first < config.rows && obs.second < config.cols) {
            gridVisualization[obs.first][obs.second] = 0; // 0 = obstáculo
        }
    }
    
    std::cout << "DEBUG: Grid inicializado con " << config.obstacles.size() << " obstáculos" << std::endl;
}

// Funciones de los algoritmos 
void runDijkstra(const GridConfig& config) {
    lock_guard<mutex> lock(gridMutex);
    
    // Limpiar resultados anteriores
    exploredDijkstra.clear();
    pathDijkstra.clear();
    
    // SIMULACIÓN - Reemplazar con algoritmo real
    auto start = chrono::high_resolution_clock::now();
    
    // Por ahora simulamos con un delay
    this_thread::sleep_for(chrono::milliseconds(300));
    
    // Simular exploración
    for (int i = 0; i < config.rows; i++) {
        for (int j = 0; j < config.cols; j++) {
            if (gridVisualization[i][j] == 1 && rand() % 4 == 0) {
                exploredDijkstra.push_back({i, j});
                this_thread::sleep_for(chrono::milliseconds(5));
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
        this_thread::sleep_for(chrono::milliseconds(30));
    }
    pathDijkstra.push_back(config.goal);
    
    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double> duration = end - start;
    timeDijkstra = duration.count();
    lengthDijkstra = pathDijkstra.size();
}

void runAStar(const GridConfig& config) {
    lock_guard<mutex> lock(gridMutex);
    
    exploredAStar.clear();
    pathAStar.clear();
    
    auto start = chrono::high_resolution_clock::now();
    
    // Crear grid para A*
    Grid grid(config.rows, config.cols, config.start, config.goal);
    for (const auto& obs : config.obstacles) {
        grid.addObstacle(obs.first, obs.second);
    }
    
    // Ejecutar A*
    AStar astar(&grid);
    pathAStar = astar.findPath();
    
    // Simular exploración para visualización
    for (int i = 0; i < config.rows; i++) {
        for (int j = 0; j < config.cols; j++) {
            if (gridVisualization[i][j] == 1 && rand() % 3 == 0) {
                exploredAStar.push_back({i, j});
                this_thread::sleep_for(chrono::milliseconds(3));
            }
        }
    }
    
    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double> duration = end - start;
    timeAStar = duration.count();
    lengthAStar = pathAStar.size();
}

void runDStarLite(const GridConfig& config) {
    lock_guard<mutex> lock(gridMutex);
    
    exploredDStar.clear();
    pathDStar.clear();
    
    auto start = chrono::high_resolution_clock::now();
    
    // Crear grid para D*-Lite
    Grid grid(config.rows, config.cols, config.start, config.goal);
    for (const auto& obs : config.obstacles) {
        grid.addObstacle(obs.first, obs.second);
    }
    
    // Ejecutar D*-Lite
    D_star dstar(grid);
    dstar.iniciarDStar();
    pathDStar = dstar.encontrarCamino();
    
    // Simular exploración
    for (int i = 0; i < config.rows; i++) {
        for (int j = 0; j < config.cols; j++) {
            if (gridVisualization[i][j] == 1 && rand() % 2 == 0) {
                exploredDStar.push_back({i, j});
                this_thread::sleep_for(chrono::milliseconds(4));
            }
        }
    }
    
    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double> duration = end - start;
    timeDStar = duration.count();
    lengthDStar = pathDStar.size();
}

void runBMSSP(const GridConfig& config) {
    lock_guard<mutex> lock(gridMutex);
    
    exploredBMSSP.clear();
    pathBMSSP.clear();
    
    auto start = chrono::high_resolution_clock::now();
    
    // SIMULACIÓN para BMSSP (no implementado aún)
    this_thread::sleep_for(chrono::milliseconds(400));
    
    // Simular exploración
    for (int i = 0; i < config.rows; i++) {
        for (int j = 0; j < config.cols; j++) {
            if (gridVisualization[i][j] == 1 && rand() % 5 == 0) {
                exploredBMSSP.push_back({i, j});
                this_thread::sleep_for(chrono::milliseconds(6));
            }
        }
    }
    
    // Simular camino
    int currentX = config.start.first, currentY = config.start.second;
    while (currentX != config.goal.first || currentY != config.goal.second) {
        pathBMSSP.push_back({currentX, currentY});
        int dir = rand() % 4;
        if (dir == 0 && currentX < config.goal.first) currentX++;
        else if (dir == 1 && currentX > config.goal.first) currentX--;
        else if (dir == 2 && currentY < config.goal.second) currentY++;
        else if (dir == 3 && currentY > config.goal.second) currentY--;
        this_thread::sleep_for(chrono::milliseconds(35));
    }
    pathBMSSP.push_back(config.goal);
    
    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double> duration = end - start;
    timeBMSSP = duration.count();
    lengthBMSSP = pathBMSSP.size();
}

int main() {
    std::cout << "=== INICIANDO VISUALIZADOR ===" << std::endl;
    
    // Leer configuración
    GridConfig config = readGridConfig("output/files/grid.json");
    
    if (config.rows == 0 || config.cols == 0) {
        std::cerr << "ERROR: Configuración del grid inválida - rows: " << config.rows << ", cols: " << config.cols << std::endl;
        std::cout << "Presiona Enter para salir...";
        std::cin.get();
        return -1;
    }
    
    std::cout << "DEBUG: Configuración válida obtenida" << std::endl;
    initializeGrid(config);
    
    // Resto del código sin cambios...
    int windowWidth = config.cols * CELL_SIZE + SIDEBAR_WIDTH;
    int windowHeight = config.rows * CELL_SIZE;
    
    std::cout << "DEBUG: Creando ventana " << windowWidth << "x" << windowHeight << std::endl;
    
    sf::RenderWindow window(sf::VideoMode(windowWidth, windowHeight), "Pathfinding Algorithms Visualizer");
    
    std::cout << "DEBUG: Ventana creada - INICIANDO INTERFAZ GRÁFICA" << std::endl;
    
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
    
    for (size_t i = 0; i < algorithmNames.size(); i++) {
        sf::RectangleShape button(sf::Vector2f(180, 35));
        button.setPosition(windowWidth - 190, 50 + static_cast<int>(i) * 50);
        button.setFillColor(buttonColors[i]);
        button.setOutlineThickness(2);
        button.setOutlineColor(sf::Color::White);
        buttons.push_back(button);
        
        sf::Text text(algorithmNames[i], font, 16);
        text.setPosition(windowWidth - 185, 55 + static_cast<int>(i) * 50);
        text.setFillColor(sf::Color::White);
        buttonTexts.push_back(text);
    }
    
    // Texto para métricas
    sf::Text metricsText("", font, 12);
    metricsText.setPosition(windowWidth - 185, 250);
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
                    for (size_t i = 0; i < buttons.size(); i++) {
                        if (buttons[i].getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))) {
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
                if (gridVisualization[i][j] == 0) { // Obstáculo
                    obstacle.setPosition(static_cast<float>(j * CELL_SIZE), static_cast<float>(i * CELL_SIZE));
                    window.draw(obstacle);
                } else {
                    cell.setPosition(static_cast<float>(j * CELL_SIZE), static_cast<float>(i * CELL_SIZE));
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
            exploredCell.setPosition(static_cast<float>(pos.second * CELL_SIZE), static_cast<float>(pos.first * CELL_SIZE));
            exploredCell.setFillColor(sf::Color(200, 255, 200)); // Verde claro
            window.draw(exploredCell);
        }
        
        // A*
        for (const auto& pos : exploredAStar) {
            exploredCell.setPosition(static_cast<float>(pos.second * CELL_SIZE), static_cast<float>(pos.first * CELL_SIZE));
            exploredCell.setFillColor(sf::Color(255, 200, 200)); // Rojo claro
            window.draw(exploredCell);
        }
        
        // D*-Lite
        for (const auto& pos : exploredDStar) {
            exploredCell.setPosition(static_cast<float>(pos.second * CELL_SIZE), static_cast<float>(pos.first * CELL_SIZE));
            exploredCell.setFillColor(sf::Color(200, 200, 255)); // Azul claro
            window.draw(exploredCell);
        }
        
        // Dibujar caminos
        for (size_t i = 0; i < pathDijkstra.size(); i++) {
            cell.setPosition(static_cast<float>(pathDijkstra[i].second * CELL_SIZE), static_cast<float>(pathDijkstra[i].first * CELL_SIZE));
            cell.setFillColor(pathColors[0]);
            cell.setOutlineThickness(0);
            window.draw(cell);
        }
        
        for (size_t i = 0; i < pathAStar.size(); i++) {
            cell.setPosition(static_cast<float>(pathAStar[i].second * CELL_SIZE), static_cast<float>(pathAStar[i].first * CELL_SIZE));
            cell.setFillColor(pathColors[1]);
            cell.setOutlineThickness(0);
            window.draw(cell);
        }
        
        for (size_t i = 0; i < pathDStar.size(); i++) {
            cell.setPosition(static_cast<float>(pathDStar[i].second * CELL_SIZE), static_cast<float>(pathDStar[i].first * CELL_SIZE));
            cell.setFillColor(pathColors[2]);
            cell.setOutlineThickness(0);
            window.draw(cell);
        }
        
        for (size_t i = 0; i < pathBMSSP.size(); i++) {
            cell.setPosition(static_cast<float>(pathBMSSP[i].second * CELL_SIZE), static_cast<float>(pathBMSSP[i].first * CELL_SIZE));
            cell.setFillColor(pathColors[3]);
            cell.setOutlineThickness(0);
            window.draw(cell);
        }
        
        // Dibujar inicio y meta
        startCell.setPosition(static_cast<float>(config.start.second * CELL_SIZE), static_cast<float>(config.start.first * CELL_SIZE));
        window.draw(startCell);
        
        goalCell.setPosition(static_cast<float>(config.goal.second * CELL_SIZE), static_cast<float>(config.goal.first * CELL_SIZE));
        window.draw(goalCell);
        
        // Dibujar botones
        for (size_t i = 0; i < buttons.size(); i++) {
            window.draw(buttons[i]);
            window.draw(buttonTexts[i]);
        }
        
        // Actualizar y mostrar métricas
        stringstream metrics;
        metrics << "MÉTRICAS DE ALGORITMOS:\n\n";
        metrics << "=== Dijkstra ===\n";
        metrics << "Tiempo: " << fixed << setprecision(4) << timeDijkstra << "s\n";
        metrics << "Longitud: " << lengthDijkstra << "\n\n";
        
        metrics << "=== A* ===\n"; 
        metrics << "Tiempo: " << fixed << setprecision(4) << timeAStar << "s\n";
        metrics << "Longitud: " << lengthAStar << "\n\n";
        
        metrics << "=== D*-Lite ===\n";
        metrics << "Tiempo: " << fixed << setprecision(4) << timeDStar << "s\n";  
        metrics << "Longitud: " << lengthDStar << "\n\n";
        
        metrics << "=== BMSSP ===\n";
        metrics << "Tiempo: " << fixed << setprecision(4) << timeBMSSP << "s\n";
        metrics << "Longitud: " << lengthBMSSP << "\n\n";
        
        metrics << "Leyenda:\n";
        metrics << "• Azul: Inicio\n";
        metrics << "• Rojo: Meta\n";
        metrics << "• Negro: Obstáculos\n";
        metrics << "• Verde: Dijkstra\n";
        metrics << "• Amarillo: A*\n";
        metrics << "• Cian: D*-Lite\n";
        metrics << "• Magenta: BMSSP";
        
        metricsText.setString(metrics.str());
        window.draw(metricsText);
        
        window.display();
    }
    
    std::cout << "=== APLICACIÓN FINALIZADA ===" << std::endl;

    return 0;
}