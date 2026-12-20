#pragma once

#include "framework/Core.h"
#include <SFML/Graphics/RenderWindow.hpp>

#include "application.h"

namespace ly
{
    class Actor;
    class Application;
    class World
    {
    public:
        //constructor
        World(Application* owningApp);
        
        void BeginPlayInternal();
        void TickInternal(float deltaTime);
        void Render(sf::RenderWindow& window);
        
        // destructor
        virtual ~World();
        
        template<typename ActorType, typename... Args>
        weak<ActorType> SpawnActor(Args... args);
        
        sf::Vector2u GetWindowSize() const;
        
        void CleanCycle();

    private:
        void BeginPlay();
        void Tick(float deltaTime);
        Application* mOwningApp;
        bool mBeganPlay;
        
        list<shared<Actor>> mActors;
        
        list<shared<Actor>> mPendingActors;
    };

    template<typename ActorType, typename... Args>
    weak<ActorType> World::SpawnActor(Args... args)
    {
        shared<ActorType> newActor{ new ActorType(this, args...)};
        mPendingActors.push_back(newActor);
        return newActor;
    }
}
