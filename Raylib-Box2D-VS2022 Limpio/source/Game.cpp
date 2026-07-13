#include "Game.h"

//Inicializa el mundo fisico y crea todos los objetos necesarios.
Game::Game()
{
    InitWindow(screenWidth,screenHeight,"Unidad 5");
    SetTargetFPS(60);

    physics.SetContactListener(&listener);

    lastShotHit = false;

    state = GameState::Waiting;

    eventTimer = 0.0f;

    CreateGround();
    launcher.Create(physics.GetWorld());
    CreateTargets();
    CreateProjectile();
}

Game::~Game()
{
    CloseWindow();
}

void Game::CreateGround()
{
    b2BodyDef bodyDef;

    bodyDef.position.Set(600,650);

    b2Body* ground = physics.GetWorld()->CreateBody(&bodyDef);

    b2PolygonShape shape;

    shape.SetAsBox(600,25);

    ground->CreateFixture(&shape,0);
}

void Game::CreateTargets()
{
    std::array<b2Vec2, 3> positions = { b2Vec2(900,180), b2Vec2(900,350), b2Vec2(900,520) };

    for (int i = 0; i < 3; i++)
    {
        targets[i].Create(physics.GetWorld(), positions[i], i + 1);
    }
}

void Game::CreateProjectile()
{
    shots.CreateShot(physics.GetWorld(), launcher);
}

void Game::Update()
{
    if (IsKeyPressed(KEY_R))
    {
        ResetGame();
        return;
    }

    switch (state)
    {
        case GameState::Waiting:
            UpdateWaiting();
        break;

        case GameState::Running:
            UpdateRunning();
        break;

        case GameState::EventDetected:
            UpdateEvent();
        break;

        case GameState::Win:
            UpdateWin();
        break;

        case GameState::Lose:
            UpdateLose();
        break;
    }

    launcher.Update();
    physics.Step();
}

void Game::UpdateWaiting()
{
    if (IsKeyDown(KEY_UP))
    {
        launcher.MoveUp();
    }
    else if (IsKeyDown(KEY_DOWN))
    {
        launcher.MoveDown();
    }
    else
    {
        launcher.Stop();
    }

    if (IsKeyPressed(KEY_SPACE))
    {
        shots.Fire(physics.GetWorld());
        state = GameState::Running;
    }
}
//Se espera un impacto o la finalizacion del disparo.
void Game::UpdateRunning()
{
    if (listener.HasEvent())
    {
        ProcessEvent();
        listener.ClearEvent();
        eventTimer = 0.5f;
        state = GameState::EventDetected;

        return;
    }

    if (shots.IsProjectileFinished())
    {
        lastShotHit = false;
        shots.DestroyShot(physics.GetWorld());
        eventTimer = 0.5f;
        state = GameState::EventDetected;
    }
}

void Game::ProcessEvent()
{
    lastShotHit = false;
    int id = listener.GetTargetId();

    for (Target& target : targets)
    {
        if (target.GetId() == id)
        {
            target.SetActivated(true);
            lastShotHit = true;
            break;
        }
    }

    shots.DestroyShot(physics.GetWorld());
}
//Procesa el resultado del disparo antes de continuar.
void Game::UpdateEvent()
{
    eventTimer -= GetFrameTime();

    if (eventTimer > 0)
    {
        return;
    }

    if (AllTargetsActivated())
    {
        state = GameState::Win;

        return;
    }

    if (shots.HasShots())
    {
        CreateProjectile();
        state = GameState::Waiting;
    }
    else
    {
        state = GameState::Lose;
    }
}

bool Game::AllTargetsActivated()
{
    for (Target& target : targets)
    {
        if (target.IsActivated() == false)
        {
            return false;
        }
    }

    return true;
}

int Game::GetActivatedTargets()
{
    int count = 0;

    for (Target& target : targets)
    {
        if (target.IsActivated())
        {
            count++;
        }
    }

    return count;
}

void Game::UpdateWin()
{
    if (IsKeyPressed(KEY_R))
    {
        ResetGame();
    }
}

void Game::UpdateLose()
{
    if (IsKeyPressed(KEY_R))
    {
        ResetGame();
    }
}

void Game::ResetGame()
{
    for (Target& target : targets)
    {
        target.SetActivated(false);
    }

    shots.Reset(physics.GetWorld(),launcher);

    listener.ClearEvent();

    state = GameState::Waiting;
}

void Game::DrawWorld()
{
    DrawRectangle(0,650,1200,50,DARKGRAY);
    
    launcher.Draw();

    shots.GetProjectile().Draw();

    for (Target& target : targets)
    {
        target.Draw();
    }
}

void Game::Draw()
{
    BeginDrawing();

    ClearBackground(BLACK);

    DrawWorld();

    hud.Draw(state, shots.GetShotsRemaining(), GetActivatedTargets(), 3, lastShotHit);

    EndDrawing();
}

void Game::Run()
{
    while (!WindowShouldClose())
    {
        Update();

        Draw();
    }
}