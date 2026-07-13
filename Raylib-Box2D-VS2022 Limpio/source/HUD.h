#pragma once
//Muestra informacion del estado del juego y controles disponibles.
#include "raylib.h"
#include "GameState.h"

class HUD
{
    private:
            int screenX;
            int screenY;
    public:
            HUD();

            void Draw( GameState state,int shots,int targetsActivated,int totalTargets,bool lastShotHit);
};