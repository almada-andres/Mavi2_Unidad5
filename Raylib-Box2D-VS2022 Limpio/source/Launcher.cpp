#include "Launcher.h"

Launcher::Launcher()
{
    body = nullptr;

    width = 80.0f;
    height = 20.0f;

    speed = 220.0f;

    userData = BodyData(BodyType::Launcher, 0);
}

Launcher::~Launcher()
{
}

void Launcher::Create(b2World* world)
{
    b2BodyDef bodyDef;

    bodyDef.type = b2_kinematicBody;

    bodyDef.position.Set(120,500);

    body = world->CreateBody(&bodyDef);

    body->GetUserData().pointer = reinterpret_cast<uintptr_t>(&userData);

    b2PolygonShape shape;

    shape.SetAsBox(width * 0.5f, height * 0.5f);

    body->CreateFixture(&shape,0.0f);
}

void Launcher::Update()
{
    b2Vec2 pos = body->GetPosition();

    if (pos.y < 120)
    {
        pos.y = 120;
        body->SetTransform(pos, 0);
    }

    if (pos.y > 580)
    {
        pos.y = 580;
        body->SetTransform(pos,0);
    }
}

void Launcher::MoveUp()
{
    body->SetLinearVelocity(b2Vec2(0,-speed));
}

void Launcher::MoveDown()
{
    body->SetLinearVelocity(b2Vec2(0,speed));
}

void Launcher::Stop()
{
    body->SetLinearVelocity(b2Vec2_zero);
}

void Launcher::Draw()
{
    b2Vec2 pos = body->GetPosition();

    Color neonBlue = {0,255,255,255};

    DrawRectangle((int)(pos.x - width * 0.5f),(int)(pos.y - height * 0.5f),(int)width,(int)height,neonBlue);

    DrawLine((int)(pos.x + 40),(int)pos.y,(int)(pos.x + 120),(int)pos.y,neonBlue);
}

b2Vec2 Launcher::GetPosition() const
{
    return body->GetPosition();
}

b2Vec2 Launcher::GetProjectilePosition() const
{
    b2Vec2 pos = body->GetPosition();

    return b2Vec2(pos.x + 55,pos.y);
}

b2Body* Launcher::GetBody() const
{
    return body;
}

