#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

enum class groundType
{
    GRASS,
    SAND,
    WATER,
    STREET
};

class IsoMap
{
public:
    static constexpr float TILE_W = 64.f;
    static constexpr float TILE_H = 32.f;

    IsoMap(int width, int height, sf::Vector2f origin);

    void draw(sf::RenderTarget& target) const;
    void drawHighlight(sf::RenderTarget& target, sf::Vector2i tile) const;
    void update(sf::Time dt);

    sf::Vector2f gridToScreen(int x, int y) const;
    sf::Vector2i screenToGrid(sf::Vector2f screen) const;
    bool inBounds(sf::Vector2i tile) const; 

private:
    int width;
    int height;
    sf::Vector2f origin;
    std::vector<groundType> tiles;
    sf::Texture grassTexture;
    float time = 0.f;
    int frame = 0;  
};
