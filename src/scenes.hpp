#pragma once
#include "SceneManager.hpp"
#include "IsoMap.hpp"

class TitleScene : public Scene
{
public:
    using Scene::Scene;
    void handleEvent(const sf::Event& event) override;
    void draw(sf::RenderTarget& target) override;
    sf::Vector2i mousePixel;
};

class PlayingScene : public Scene
{
    
private:
    IsoMap map{20, 20, {400.f, 100.f}};
    sf::View camera{{400.f, 300.f}, {800.f, 600.f}};
    float speed {400.f};

public:
    using Scene::Scene;
    void handleEvent(const sf::Event& event) override;
    void draw(sf::RenderTarget& target) override;
    void update(sf::Time dt);
    sf::Vector2i mousePixel;
};

class PauseScene : public Scene
{
public:
    using Scene::Scene;
    void handleEvent(const sf::Event& event) override;
    void draw(sf::RenderTarget& target) override;
    sf::Vector2i mousePixel;
};

class CreditsScene : public Scene
{
public:
    using Scene::Scene;
    void handleEvent(const sf::Event& event) override;
    void draw(sf::RenderTarget& target) override;
};
