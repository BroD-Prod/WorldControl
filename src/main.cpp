#include "scenes.hpp"

int main()
{
    sf::RenderWindow window(sf::VideoMode({800, 600}), "WorldControl",
                            sf::Style::Titlebar | sf::Style::Resize | sf::Style::Close);
    window.setFramerateLimit(60);

    SceneManager scenes;
    scenes.push<TitleScene>();
    scenes.applyPending();

    sf::Clock clock;

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            else
                scenes.handleEvent(*event);

            scenes.applyPending();

            if (scenes.empty()){
                window.close();
            }
        }

        scenes.update(clock.restart());
        scenes.applyPending();

        window.clear();
        scenes.draw(window);
        window.display();
    }
}