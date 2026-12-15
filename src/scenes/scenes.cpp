#include "../scenes/scenes.hpp"

namespace
{
    bool pressed(const sf::Event& event, sf::Keyboard::Key k)
    {
        const auto* key = event.getIf<sf::Event::KeyPressed>();
        return key && key->code == k;
    }

    void fill(sf::RenderTarget& target, sf::Color color)
    {
        sf::RectangleShape background(target.getView().getSize());
        background.setFillColor(color);
        target.draw(background);
    }
}

void TitleScene::handleEvent(const sf::Event& event)
{
    if (pressed(event, sf::Keyboard::Key::Enter)) scenes.replace<PlayingScene>();
    if (pressed(event, sf::Keyboard::Key::C)) scenes.push<CreditsScene>();
    if (pressed(event, sf::Keyboard::Key::O)) scenes.push<OptionsScene>();
    if (pressed(event, sf::Keyboard::Key::Escape)) scenes.pop();
}

void TitleScene::draw(sf::RenderTarget& target) 
{ 
    fill(target, sf::Color(30, 30, 80)); 
}

void PlayingScene::handleEvent(const sf::Event& event)
{
    if (pressed(event, sf::Keyboard::Key::Escape)) scenes.push<PauseScene>();

    if (const auto* m = event.getIf<sf::Event::MouseMoved>())
        mousePixel = m->position;
}

void PlayingScene::draw(sf::RenderTarget& target) 
{ 
    fill(target, sf::Color(15, 20, 30));
    target.setView(camera);

    map.draw(target);

    sf::Vector2f world = target.mapPixelToCoords(mousePixel, camera);
    sf::Vector2i hovered = map.screenToGrid(world);
    if (map.inBounds(hovered))
        map.drawHighlight(target, hovered);

    target.setView(target.getDefaultView());
}

void PlayingScene::update(sf::Time dt)
{
    sf::Vector2f move;
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) move.y -= 2/3.f;
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) move.x -= 2/3.f;
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) move.y += 2/3.f;
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) move.x += 2/3.f;

    camera.move(move * speed * dt.asSeconds());
    map.update(dt);
}

void PauseScene::handleEvent(const sf::Event& event)
{
    if (pressed(event, sf::Keyboard::Key::Escape)) scenes.pop();
    if (pressed(event, sf::Keyboard::Key::Q)) scenes.replace<TitleScene>();
    if (pressed(event,sf::Keyboard::Key::O)) scenes.push<OptionsScene>();
}

void PauseScene::draw(sf::RenderTarget& target) 
{ 
    fill(target, sf::Color(0, 0, 0, 150)); 
}

void OptionsScene::handleEvent(const sf::Event& event)
{
    if (pressed(event, sf::Keyboard::Key::O)) scenes.push<OptionsScene>();
    if (pressed(event, sf::Keyboard::Key::Escape)) scenes.pop();
}

void OptionsScene::draw(sf::RenderTarget& target)
{
    fill(target, sf::Color(100, 20, 20, 225));
}

void CreditsScene::handleEvent(const sf::Event& event)
{
    if (pressed(event, sf::Keyboard::Key::Escape)) scenes.pop();
}

void CreditsScene::draw(sf::RenderTarget& target) 
{ 
    fill(target, sf::Color(80, 20, 20)); 
}
