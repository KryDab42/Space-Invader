#include <SFML/Graphics.hpp>
#include <optional>
#include <iostream>

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "SFML 3 - Trzy figury");
    window.setFramerateLimit(60);

    // 1. Koło
    sf::CircleShape circle(60.f); // promień 60 px
    circle.setFillColor(sf::Color::Cyan);
    circle.setPosition({120.f, 150.f});
    circle.setOutlineThickness(4.f);
    circle.setOutlineColor(sf::Color::White);

    // 2. Prostokąt
    sf::RectangleShape rectangle({180.f, 100.f}); // szerokość, wysokość
    rectangle.setFillColor(sf::Color::Green);
    rectangle.setPosition({320.f, 160.f});

    // 3. Trójkąt (wielokąt wypukły)
    sf::ConvexShape triangle;
    triangle.setPointCount(3);
    triangle.setPoint(0, {620.f, 120.f}); // wierzchołek górny
    triangle.setPoint(1, {540.f, 260.f}); // wierzchołek lewy dolny
    triangle.setPoint(2, {700.f, 260.f}); // wierzchołek prawy dolny
    triangle.setFillColor(sf::Color::Yellow);

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        window.clear(sf::Color(30, 30, 40)); // ciemne tło
        window.draw(circle);
        window.draw(rectangle);
        window.draw(triangle);
        window.display();
    }

    return 0;
}

