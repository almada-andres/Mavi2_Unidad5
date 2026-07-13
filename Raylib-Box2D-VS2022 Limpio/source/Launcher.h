#pragma once

#include <box2d.h>
#include "raylib.h"
#include "BodyData.h"

class Launcher
{
    private:
            b2Body* body;
            BodyData userData;

            float width;
            float height;
            float speed;
    public:
            Launcher();
            ~Launcher();

            void Create(b2World* world);
            void Update();
            void Draw();
            void MoveUp();
            void MoveDown();
            void Stop();

            b2Vec2 GetPosition() const;
            b2Vec2 GetProjectilePosition() const;
            b2Body* GetBody() const;
};