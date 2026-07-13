#include "ShotManager.h"
#include <cmath>

ShotManager::ShotManager()
{
    shotsRemaining = 5;
}

void ShotManager::CreateShot(b2World* world,Launcher& launcher)
{
    projectile.Create(world,launcher.GetProjectilePosition());

    projectile.AttachToLauncher(world,launcher.GetBody());
}
//Libera el proyectil y aplica el impulso inicial.
void ShotManager::Fire(b2World* world)
{
    if (shotsRemaining <= 0)
    {
        return;
    }

    if (projectile.IsLaunched())
    {
        return;
    }

    projectile.DetachFromLauncher(world);

    projectile.Launch();

    shotsRemaining--;
}

void ShotManager::DestroyShot(b2World* world)
{
    projectile.Destroy(world);
}

bool ShotManager::HasShots() const
{
    return shotsRemaining > 0;
}

int ShotManager::GetShotsRemaining() const
{
    return shotsRemaining;
}

Projectile& ShotManager::GetProjectile()
{
    return projectile;
}

void ShotManager::Reset(b2World* world,Launcher& launcher)
{
    projectile.Destroy(world);

    shotsRemaining = 5;

    CreateShot(world,launcher);
}
//Determina si el disparo termino. Se considera finalizado cuando sale del area de juego o queda detenido sobre el suelo.
bool ShotManager::IsProjectileFinished()
{
    b2Vec2 pos = projectile.GetBody()->GetPosition();

    //salio de pantalla

    if (pos.x > 1300 || pos.x < -100 || pos.y > 800 || pos.y < -100)
    {
        return true;
    }

    //cayo

    b2Vec2 velocity =projectile.GetBody()->GetLinearVelocity();

    if (fabsf(velocity.x) < 1.0f && fabsf(velocity.y) < 1.0f && pos.y > 550)
    {
        return true;
    }

    return false;
}