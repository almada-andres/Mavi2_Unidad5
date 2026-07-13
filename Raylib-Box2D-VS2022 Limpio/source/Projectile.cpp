#include "Projectile.h"

Projectile::Projectile()
{
    body = nullptr;

    weldJoint = nullptr;

    radius = 15.0f;

    launched = false;

    userData = BodyData(BodyType::Projectile,0);
}

Projectile::~Projectile()
{
}

void Projectile::Create(b2World* world,b2Vec2 position)
{
    if (body != nullptr)
    {
        return;
    }

    b2BodyDef bodyDef;
    bodyDef.type = b2_dynamicBody;
    bodyDef.position = position;
    body = world->CreateBody(&bodyDef);
    body->GetUserData().pointer = reinterpret_cast<uintptr_t>(&userData);

    b2CircleShape shape;

    shape.m_radius = radius;

    b2FixtureDef fixture;

    fixture.shape = &shape;

    fixture.density = 2.0f;

    fixture.friction = 0.35f;

    fixture.restitution = 0.20f;

    body->CreateFixture(&fixture);

    launched = false;
}

void Projectile::Destroy(b2World* world)
{
    if (body == nullptr)
    {
        return;
    }

    if (weldJoint != nullptr)
    {
        world->DestroyJoint(weldJoint);

        weldJoint = nullptr;
    }

    world->DestroyBody(body);

    body = nullptr;

    launched = false;
}

void Projectile::AttachToLauncher(b2World* world,b2Body* launcher)
{
    if (body == nullptr)
    {
        return;
    }

    if (weldJoint != nullptr)
    {
        return;
    }

    b2WeldJointDef joint;

    joint.Initialize(launcher,body,body->GetWorldCenter());

    weldJoint = world->CreateJoint(&joint);
}

void Projectile::DetachFromLauncher(b2World* world)
{
    if (weldJoint == nullptr)
    {
        return;
    }

    world->DestroyJoint(weldJoint);

    weldJoint = nullptr;
}

void Projectile::Launch()
{
    if (body == nullptr)
    {
        return;
    }

    if (launched)
    {
        return;
    }

    launched = true;

    body->ApplyLinearImpulseToCenter(b2Vec2(999000.0f,-15000.0f),true);
}

void Projectile::Draw()
{
    if (body == nullptr)
    {
        return;
    }

    b2Vec2 pos = body->GetPosition();

    Color neonPink = {255,0,255,255};

    DrawCircle((int)pos.x,(int)pos.y,radius,neonPink);
}

bool Projectile::Exists() const
{
    return body != nullptr;
}

bool Projectile::IsLaunched() const
{
    return launched;
}

b2Body* Projectile::GetBody() const
{
    return body;
}