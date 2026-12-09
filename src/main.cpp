#include "movement.h"

#include <SFML/Graphics.hpp>

#include <iostream>

int main()
{
    constexpr unsigned int width = 800;
    constexpr unsigned int height = 600;
    sf::RenderWindow window(sf::VideoMode({width, height}), "SFML Exercise");
    window.setFramerateLimit(60);

    sf::Texture texture;
    if (!texture.loadFromFile(ASSET_DIR "/sprite.png"))
    {
        std::cerr << "Could not load sprite image from " << ASSET_DIR << '\n';
        return 1;
    }
    sf::Sprite sprite(texture);
    sprite.setPosition({100.f, 100.f});
    sf::Clock clock;

    while (window.isOpen())
    {
        while (const auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }
        if (!window.isOpen())
            break;

        const float distance = 200.f * clock.restart().asSeconds();
        const float maxX = std::max(0.f, width - static_cast<float>(texture.getSize().x));
        const float maxY = std::max(0.f, height - static_cast<float>(texture.getSize().y));
        sf::Vector2f position = sprite.getPosition();
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
            position.x = moveWithinBounds(position.x, -distance, maxX);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
            position.x = moveWithinBounds(position.x, distance, maxX);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up))
            position.y = moveWithinBounds(position.y, -distance, maxY);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down))
            position.y = moveWithinBounds(position.y, distance, maxY);
        sprite.setPosition(position);

        window.clear(sf::Color(30, 30, 45));
        window.draw(sprite);
        window.display();
    }
}
