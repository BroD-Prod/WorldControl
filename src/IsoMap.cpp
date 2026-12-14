#include "IsoMap.hpp"
#include <cmath>

IsoMap::IsoMap(int width, int height, sf::Vector2f origin)
    : width(width), height(height), origin(origin), tiles(width * height, 0)
{
}

sf::Vector2f IsoMap::gridToScreen(int x, int y) const
{
    return origin + sf::Vector2f{ (x - y) * TILE_W / 2.f,
                                  (x + y) * TILE_H / 2.f };
}

sf::Vector2i IsoMap::screenToGrid(sf::Vector2f screen) const
{
    sf::Vector2f p = screen - origin;
    float gx = (p.x / (TILE_W / 2.f) + p.y / (TILE_H / 2.f)) / 2.f;
    float gy = (p.y / (TILE_H / 2.f) - p.x / (TILE_W / 2.f)) / 2.f;
    return { int(std::floor(gx + 0.5f)), int(std::floor(gy + 0.5f)) };
}

bool IsoMap::inBounds(sf::Vector2i t) const
{
    return t.x >= 0 && t.y >= 0 && t.x < width && t.y < height;
}

void IsoMap::draw(sf::RenderTarget& target) const
{
    sf::ConvexShape tile(4);
    tile.setPoint(0, {0.f, -TILE_H / 2.f});
    tile.setPoint(1, {TILE_W / 2.f, 0.f});
    tile.setPoint(2, {0.f, TILE_H / 2.f});
    tile.setPoint(3, {-TILE_W / 2.f, 0.f});
    tile.setOutlineThickness(1.f);
    tile.setOutlineColor(sf::Color(40, 60, 80));

    for (int y = 0; y < height; ++y)
        for (int x = 0; x < width; ++x)
        {
            tile.setFillColor((x + y) % 2 ? sf::Color(30, 50, 30) : sf::Color(35, 60, 35));
            tile.setPosition(gridToScreen(x, y));
            target.draw(tile);
        }
}

void IsoMap::drawHighlight(sf::RenderTarget& target, sf::Vector2i t) const
{
    sf::ConvexShape outline(4);
    outline.setPoint(0, {0.f, -TILE_H / 2.f});
    outline.setPoint(1, {TILE_W / 2.f, 0.f});
    outline.setPoint(2, {0.f, TILE_H / 2.f});
    outline.setPoint(3, {-TILE_W / 2.f, 0.f});

    outline.setFillColor(sf::Color(255, 255, 255, 40));   // faint glow inside
    outline.setOutlineColor(sf::Color(255, 220, 80));     // yellow border
    outline.setOutlineThickness(2.f);

    outline.setPosition(gridToScreen(t.x, t.y));
    target.draw(outline);
}