#pragma once
#include "raylib.h"
#include "Ball.h"

class Game {
private:
    int screenWidth;
    int screenHeight;
    int targetFPS;
    float speedStep;
    Ball ball;

    void ProcessEvents();
    void Update(float dt);
    void DrawGame() const;

public:
    Game();
    ~Game();
    void Run();
};