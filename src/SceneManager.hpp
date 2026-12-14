#pragma once
#include <SFML/Graphics.hpp>
#include <functional>
#include <memory>
#include <vector>

class SceneManager;

class Scene
{
public:
    explicit Scene(SceneManager& scenes) : scenes(scenes) {}
    virtual ~Scene() = default;

    virtual void handleEvent(const sf::Event& event) = 0;
    virtual void update(sf::Time) {}
    virtual void draw(sf::RenderTarget& target) = 0;

protected:
    SceneManager& scenes;
};

class SceneManager
{
public:
    template <typename T>
    void push()
    {
        pending.push_back([this] { stack.push_back(std::make_unique<T>(*this)); });
    }

    template <typename T>
    void replace()
    {
        pending.push_back([this] {
            stack.clear();
            stack.push_back(std::make_unique<T>(*this));
        });
    }

    void pop()
    {
        pending.push_back([this] { stack.pop_back(); });
    }

    void handleEvent(const sf::Event& event) { if (!stack.empty()) stack.back()->handleEvent(event); }
    void update(sf::Time dt)                 { if (!stack.empty()) stack.back()->update(dt); }
    void draw(sf::RenderTarget& target)      { for (auto& scene : stack) scene->draw(target); }

    void applyPending()
    {
        for (auto& change : pending) change();
        pending.clear();
    }

    bool empty() const { return stack.empty(); }

private:
    std::vector<std::unique_ptr<Scene>> stack;
    std::vector<std::function<void()>> pending;
};