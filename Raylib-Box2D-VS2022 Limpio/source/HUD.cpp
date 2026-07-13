#include "HUD.h"

HUD::HUD()
{
    screenX = 20;

    screenY = 20;
}

void HUD::Draw(GameState state,int shots,int targetsActivated,int totalTargets,bool lastShotHit)
{
    DrawRectangle(0,0,1200,90,Fade(VIOLET, 0.65f));

    const char* stateText = "DESCONOCIDO";

    Color stateColor = WHITE;

    switch (state)
    {
        case GameState::Waiting:

            stateText = "ESPERANDO";

            stateColor = SKYBLUE;

        break;

        case GameState::Running:

            stateText = "EN PROCESO";

            stateColor = YELLOW;

        break;

        case GameState::EventDetected:

            if (lastShotHit)
            {
                stateText = "HIT AL OBJETIVO";
                stateColor = ORANGE;
            }
            else
            {
                stateText = "ERRADO!";
                stateColor = RED;
            }

        break;

        case GameState::Win:

            stateText = "GANASTE!";

            stateColor = GREEN;

        break;

        case GameState::Lose:

            stateText = "PERDISTE!";

            stateColor = RED;

        break;

        default:

            stateText = "UNKNOWN";

            stateColor = WHITE;

        break;
    }

    // Estado actual

    DrawText(stateText,
        20,20,30,stateColor);

    // Disparos

    DrawText(TextFormat("Tiros: %i / 5",shots),350,20,30,WHITE);

    // Objetivos

    DrawText(TextFormat("Objetivos: %i / %i",targetsActivated,totalTargets),700,20,30,GREEN);

    // Controles

    DrawText("Arriba/Abajo : Mueve cañon     Barra : Dispara     R : Reinicia",20,60,20,LIGHTGRAY);
}