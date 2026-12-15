#include "IsoMap.hpp"
#include <cmath>
#include <iostream>

IsoMap::IsoMap(int width, int height, sf::Vector2f origin)
    : width(width), height(height), origin(origin), tiles(width * height), grassTexture("assets/Grass_Animation.png")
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

void IsoMap::update(sf::Time dt)
{
    time += dt.asSeconds();
    if(time >= 0.5f){
        frame = (frame + 1) % 4;
        time -= 0.5f;
    }
}

void IsoMap::draw(sf::RenderTarget& target) const
{
    sf::Sprite grass(grassTexture);
    grass.setOrigin({32.f, 16.f});

    for (int y = 0; y < height; ++y)
        for (int x = 0; x < width; ++x)
        {
            int tileFrame = (frame + (x + y) / 3) % 4;
            int left = tileFrame * 64;
            grass.setTextureRect(sf::IntRect({left, 0}, {64, 32}));
            grass.setPosition(gridToScreen(x, y));
            target.draw(grass);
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