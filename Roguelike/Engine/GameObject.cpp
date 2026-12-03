#include "GameObject.h"
#include <iostream>

namespace Engine
{
    GameObject::GameObject(const std::string& texturePath, const sf::Vector2f& position, float width, float height) :
        startPosition(position)
    {
        // Загружаем текстуру. Если файла нет, создаем белую заглушку, чтобы игра не падала
        if (!texture.loadFromFile(texturePath))
        {
            sf::Image img;
            img.create((unsigned int)width, (unsigned int)height, sf::Color::White);
            texture.loadFromImage(img);
        }

        sprite.setTexture(texture);

        // Вместо их InitSprite - настраиваем размер и центр через SFML
        sf::Vector2u texSize = texture.getSize();
        if (texSize.x > 0 && texSize.y > 0)
        {
            sprite.setScale(width / texSize.x, height / texSize.y);
        }

        sf::FloatRect bounds = sprite.getLocalBounds();
        sprite.setOrigin(bounds.width / 2.f, bounds.height / 2.f);

        sprite.setPosition(position);
    }

    void GameObject::Draw(sf::RenderWindow& window)
    {
        // Вместо их DrawSprite - рисуем напрямую
        window.draw(sprite);
    }

    void GameObject::restart()
    {
        sprite.setPosition(startPosition);
    }
}