#include "spaceship/Spaceship.h"
#include "framework/MathUtility.h"

namespace ly
{
    Spaceship::Spaceship(World* owningWorld, const std::string& texturePath)
        : Actor{owningWorld, texturePath},
        mVelocity{},
        mHealthComponent{100.f, 100.f},
        mBlinkTime{0.f},
        mBlinkDuration{0.2f},
        mBlinkColorOffset{255, 0, 0, 255}
    {
        
    }

    void Spaceship::Tick(float deltaTime)
    {
        Actor::Tick(deltaTime);
        AddActorLocationOffset(GetVelocity() * deltaTime);
    }

    void Spaceship::SetVelocity(const sf::Vector2f& newVelocity)
    {
        mVelocity = newVelocity;
    }

    void Spaceship::Shoot()
    {
    }

    void Spaceship::BeginPlay()
    {
        Actor::BeginPlay();
        SetEnablePhysics(true);
        mHealthComponent.OnHealthChanged.BindAction(GetWeakRef(), &Spaceship::OnHealthChanged);
        mHealthComponent.OnTakenDamage.BindAction(GetWeakRef(), &Spaceship::OnTakenDamage);
        mHealthComponent.OnHealthEmpty.BindAction(GetWeakRef(), &Spaceship::Blow);
    }

    void Spaceship::ApplyDamage(float amt)
    {
        mHealthComponent.ChangeHealth(-amt);
    }

    void Spaceship::Blink()
    {
        if (mBlinkTime == 0.f)
        {
            mBlinkTime = mBlinkDuration;
        }
    }

    void Spaceship::UpdateBlink(float deltaTime)
    {
        if (mBlinkTime > 0.f)
        {
            mBlinkTime -= deltaTime;
            mBlinkTime = mBlinkTime > 0? mBlinkTime : 0.f;
            
            GetSprite().setColor()
        }
    }

    void Spaceship::OnHealthChanged(float amt, float health, float maxHealth)
    {
        LOG("health changed by: %f, and is now: %f/%f", amt, health, maxHealth);
    }

    void Spaceship::OnTakenDamage(float amt, float health, float maxHealth)
    {
    }

    void Spaceship::Blow()
    {
        Destroy();
    }
}
