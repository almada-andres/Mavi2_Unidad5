#include "Target.h"

Target::Target()
{
    body = nullptr;

    width = 35.0f;
    height = 80.0f;

    activated = false;
}

Target::~Target()
{
}

void Target::Create(b2World* world,b2Vec2 position,int id)
{
    userData = BodyData(BodyType::Target,id);

    b2BodyDef bodyDef;

    bodyDef.position = position;

    body = world->CreateBody(&bodyDef);

    body->GetUserData().pointer =reinterpret_cast<uintptr_t>(&userData);

    b2PolygonShape shape;

    shape.SetAsBox(width * 0.5f,height * 0.5f);

    body->CreateFixture(&shape,0.0f);

    activated = false;
}

void Target::SetActivated(bool value)
{
    activated = value;
}

bool Target::IsActivated() const
{
    return activated;
}

int Target::GetId() const
{
    return userData.id;
}

b2Body* Target::GetBody() const
{
    return body;
}

void Target::Draw()
{
    if (body == nullptr)
    {
        return;
    }

    b2Vec2 pos = body->GetPosition();

    Color targetColor;

    if (activated)
    {
        targetColor = {57,255,20,255};
    }
    else
    {
        targetColor = {57,255,20,70};
    }

    DrawRectangle((int)(pos.x - width * 0.5f),(int)(pos.y - height * 0.5f),(int)width,(int)height,targetColor);

    DrawRectangleLines((int)(pos.x - width * 0.5f),(int)(pos.y - height * 0.5f),(int)width,(int)height,GREEN);
}