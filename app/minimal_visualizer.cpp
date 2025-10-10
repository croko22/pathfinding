#include <SFML/Graphics.hpp>
#include <iostream>

const int CELL_SIZE = 40;
const int SIDEBAR_WIDTH = 250;

int main() {
    std::cout << "=== MINIMAL VISUALIZER TEST ===" << std::endl;
    
    // Configuración hardcodeada
    int rows = 10, cols = 10;
    std::pair<int, int> start = {3, 4};
    std::pair<int, int> goal = {7, 7};
    
    std::cout << "DEBUG: Configuración hardcodeada cargada" << std::endl;
    
    // Crear ventana
    int windowWidth = cols * CELL_SIZE + SIDEBAR_WIDTH;
    int windowHeight = rows * CELL_SIZE;
    
    std::cout << "DEBUG: Creando ventana " << windowWidth << "x" << windowHeight << std::endl;
    
    sf::RenderWindow window(sf::VideoMode(windowWidth, windowHeight), "Pathfinding Test");
    
    std::cout << "DEBUG: Ventana creada, entrando en bucle principal" << std::endl;
    
    // Bucle principal simplificado
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                std::cout << "DEBUG: Evento de cierre recibido" << std::endl;
            }
        }
        
        window.clear(sf::Color::White);
        
        // Dibujar grid simple
        sf::RectangleShape cell(sf::Vector2f(CELL_SIZE - 1, CELL_SIZE - 1));
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                cell.setPosition(j * CELL_SIZE, i * CELL_SIZE);
                cell.setFillColor(sf::Color::White);
                cell.setOutlineThickness(1);
                cell.setOutlineColor(sf::Color(200, 200, 200));
                window.draw(cell);
            }
        }
        
        // Dibujar inicio y meta
        sf::RectangleShape startCell(sf::Vector2f(CELL_SIZE - 1, CELL_SIZE - 1));
        startCell.setFillColor(sf::Color::Blue);
        startCell.setPosition(start.second * CELL_SIZE, start.first * CELL_SIZE);
        window.draw(startCell);
        
        sf::RectangleShape goalCell(sf::Vector2f(CELL_SIZE - 1, CELL_SIZE - 1));
        goalCell.setFillColor(sf::Color::Red);
        goalCell.setPosition(goal.second * CELL_SIZE, goal.first * CELL_SIZE);
        window.draw(goalCell);
        
        window.display();
    }
    
    std::cout << "=== APLICACIÓN FINALIZADA CORRECTAMENTE ===" << std::endl;
    return 0;
}