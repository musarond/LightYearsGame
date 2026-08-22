#pragma once

#include "framework/Core.h"
#include <SFML/Graphics/RenderWindow.hpp>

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
        
        template<typename ActorType>
        weak<ActorType> SpawnActor();

    private:
        void BeginPlay();
        void Tick(float deltaTime);
        Application* mOwningApp;
        bool mBeganPlay;
        
        list<shared<Actor>> mActors;
        
        list<shared<Actor>> mPendingActors;
    };

    template <typename ActorType>
    weak<ActorType> World::SpawnActor()
    {
        shared<ActorType> newActor{ new ActorType{this}};
        mPendingActors.push_back(newActor);
        return newActor;
    }
}
