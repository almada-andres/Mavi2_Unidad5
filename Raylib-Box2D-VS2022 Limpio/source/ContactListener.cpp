#include "ContactListener.h"

ContactListener::ContactListener()
{
    eventDetected = false;

    targetId = -1;
}
//Verifica si el contacto corresponde entre un proyectil y un objetivo.
void ContactListener::BeginContact(b2Contact* contact)
{
    BodyData* dataA = reinterpret_cast<BodyData*>(contact->GetFixtureA()->GetBody()->GetUserData().pointer);

    BodyData* dataB = reinterpret_cast<BodyData*>(contact->GetFixtureB()->GetBody()->GetUserData().pointer);

    if (dataA == nullptr || dataB == nullptr)
    {
        return;
    }

    if (dataA->type == BodyType::Projectile && dataB->type == BodyType::Target)
    {
        eventDetected = true;

        targetId = dataB->id;

        return;
    }

    if (dataB->type == BodyType::Projectile && dataA->type == BodyType::Target)
    {
        eventDetected = true;

        targetId = dataA->id;

        return;
    }
}

bool ContactListener::HasEvent() const
{
    return eventDetected;
}

int ContactListener::GetTargetId() const
{
    return targetId;
}

void ContactListener::ClearEvent()
{
    eventDetected = false;

    targetId = -1;
}

