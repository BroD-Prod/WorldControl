#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

class IsoMap
{
public:
    static constexpr float TILE_W = 40.f;
    static constexpr float TILE_H = 24.f;

    IsoMap(int width, int height, sf::Vector2f origin);

    void draw(sf::RenderTarget& target) const;
    void drawHighlight(sf::RenderTarget& target, sf::Vector2i tile) const;

    sf::Vector2f gridToScreen(int x, int y) const;
    sf::Vector2i screenToGrid(sf::Vector2f screen) const;
    bool inBounds(sf::Vector2i tile) const;

private:
    int width;
    int height;
    sf::Vector2f origin;
    std::vector<int> tiles;
};
