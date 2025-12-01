#include <SFML/Graphics.hpp>
#include "ComplexPlane.h"

int main()
{
    sf::VideoMode desktop = sf::VideoMode::getDesktopMode();
    unsigned int width = desktop.width / 2;
    unsigned int height = desktop.height / 2;

    sf::RenderWindow window(sf::VideoMode(width, height), "Mandelbrot Demo", sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);

    ComplexPlane plane(static_cast<int>(width), static_cast<int>(height));
    plane.updateRender();

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape))
        {
            window.close();
        }

        window.clear();
        window.draw(plane);
        window.display();
    }

    return 0;
}
