#include "Game.h"

Game::Game()
    : screenWidth(800),
    screenHeight(600),
    targetFPS(60),
    speedStep(60.0f),
    ball(400.0f, 300.0f, 28.0f, 260.0f) {
    InitWindow(screenWidth, screenHeight, "Unidad 5- Un Poco de Pegamento");
    SetTargetFPS(targetFPS);
    SetRandomSeed(static_cast<unsigned int>(GetTime() * 1000.0));
    ball.LoadSprite("resources/ball.png");
}

Game::~Game() {
    ball.UnloadSprite();
    CloseWindow();
}

void Game::ProcessEvents() {
    if (IsKeyPressed(KEY_UP)) {
        ball.AdjustSpeed(speedStep);
    }
    if (IsKeyPressed(KEY_DOWN)) {
        ball.AdjustSpeed(-speedStep);
    }
}

void Game::Update(float dt) {
    ball.UpdateBall(dt, screenWidth, screenHeight);
}

void Game::DrawGame() const {
    BeginDrawing();
    ClearBackground(BLACK);

    ball.Draw();

    DrawText(" Presiona - Flecha ARRIBA / ABAJO- Para ajustar velocidad", 20, 20, 20, RAYWHITE);
    DrawText(TextFormat("Velocidad: %.0f px/s | FPS: %i", ball.GetSpeed(), GetFPS()), 20, 50, 20, LIGHTGRAY);

    EndDrawing();
}

void Game::Run() {
    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        ProcessEvents();
        Update(dt);
        DrawGame();
    }
}