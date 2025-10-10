#include <SFML/Graphics.hpp>
#include <iostream>

int main() {
    std::cout << "Iniciando prueba SFML..." << std::endl;
    
    // Crear ventana simple
    sf::RenderWindow window(sf::VideoMode(800, 600), "Test SFML");
    
    // Círculo rojo para prueba
    sf::CircleShape shape(50.f);
    shape.setFillColor(sf::Color::Red);
    shape.setPosition(400, 300);
    
    std::cout << "Ventana creada. Entrando en bucle principal..." << std::endl;
    
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }
        
        window.clear();
        window.draw(shape);
        window.display();
    }
    
    std::cout << "Aplicación cerrada correctamente." << std::endl;
    return 0;
}