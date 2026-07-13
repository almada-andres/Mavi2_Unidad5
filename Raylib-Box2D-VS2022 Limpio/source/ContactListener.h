#pragma once
//No toma decisiones de juego; solamente informa los eventos detectados.
#include <box2d.h>
#include "BodyData.h"

class ContactListener : public b2ContactListener
{
    private:
            bool eventDetected;
            int targetId;
    public:
            ContactListener();
            void BeginContact(b2Contact* contact) override;
            bool HasEvent() const;
            int GetTargetId() const;
            void ClearEvent();
};