#pragma once
//Encapsula el mundo fisico de Box2D y centraliza su actualizacion.
#include <box2d.h>

class PhysicsWorld
{
    private:
            b2World* world;
    public:
            PhysicsWorld();
            ~PhysicsWorld();

            void Step();
            void SetContactListener(
            
            b2ContactListener* listener);
            b2World* GetWorld();
};