#pragma once

#include <box2d.h>
#include "raylib.h"
#include "BodyData.h"

class Projectile
{
    private:
            b2Body* body;
            b2Joint* weldJoint;
            BodyData userData;

            float radius;

            bool launched;
    public:
            Projectile();
            ~Projectile();

            void Create(b2World* world,b2Vec2 position);
            void Destroy(b2World* world);
            void AttachToLauncher(b2World* world,b2Body* launcher);
            void DetachFromLauncher(b2World* world);
            void Launch();
            void Draw();

            bool Exists() const;
            bool IsLaunched() const;

            b2Body* GetBody() const;
};