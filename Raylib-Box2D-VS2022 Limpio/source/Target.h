#pragma once

#include <box2d.h>
#include "raylib.h"
#include "BodyData.h"

class Target
{
    private:
            b2Body* body;
            BodyData userData;

            float width;
            float height;

            bool activated;
    public:
            Target();
            ~Target();

            void Create(b2World* world,b2Vec2 position,int id);
            void SetActivated(bool value);
            void Draw();

            bool IsActivated() const;

            int GetId() const;

            b2Body* GetBody() const;
};