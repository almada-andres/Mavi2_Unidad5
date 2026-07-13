//Clase que coordina la simulacion fisica, la logica del juego y la representacion.

#pragma once

#include "raylib.h"
#include <array>

#include "PhysicsWorld.h"
#include "ShotManager.h"
#include "HUD.h"
#include "GameState.h"
#include "Launcher.h"
#include "Target.h"
#include "ContactListener.h"

class Game
{
    private:
            const int screenWidth = 1200;
            const int screenHeight = 700;

            //Sistemas
            PhysicsWorld physics;
            ShotManager shots;
            HUD hud;

            //Entidades
            Launcher launcher;
            std::array<Target, 3> targets;

            //Eventos
            ContactListener listener;

            //Estado del juego
            GameState state;

            float eventTimer;
            bool lastShotHit;

            //Creacion
            void CreateGround();
            void CreateTargets();
            void CreateProjectile();

            //Estados
            void UpdateWaiting();
            void UpdateRunning();
            void UpdateEvent();
            void UpdateWin();
            void UpdateLose();

            //Logica
            void ProcessEvent();
            bool AllTargetsActivated();
            int GetActivatedTargets();

            //Reinicio
            void ResetGame();

            //Render
            void Draw();
            void DrawWorld();

    public:
            Game();
            ~Game();
            void Update();
            void Run();
};