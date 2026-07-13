#include "PhysicsWorld.h"

PhysicsWorld::PhysicsWorld()
{
    world = new b2World(b2Vec2(0.0f,5.0f));
}

PhysicsWorld::~PhysicsWorld()
{
    delete world;
}

void PhysicsWorld::Step()
{
    world->Step(1.0f / 60.0f,8,3);
}

void PhysicsWorld::SetContactListener(b2ContactListener* listener)
{
    world->SetContactListener(listener);
}

b2World* PhysicsWorld::GetWorld()
{
    return world;
}