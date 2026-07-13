#pragma once
//Administra el ciclo de vida del proyectil y la cantidad de disparos disponibles.
#include "Projectile.h"
#include "Launcher.h"

class ShotManager
{
    private:
            Projectile projectile;

            int shotsRemaining;
    public:
            ShotManager();

            void CreateShot(b2World* world,Launcher& launcher);
            void Fire(b2World* world);
            void DestroyShot(b2World* world);
            void Reset(b2World* world,Launcher& launcher);

            bool HasShots() const;
            bool IsProjectileFinished();

            int GetShotsRemaining() const;

            Projectile& GetProjectile();
};