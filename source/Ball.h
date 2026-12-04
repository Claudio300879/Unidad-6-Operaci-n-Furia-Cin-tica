#pragma once
#include "raylib.h"

class Ball {
private:
    Vector2 position;
    Vector2 direction;
    float radius;
    float speed;
    Texture2D sprite;
    bool spriteLoaded;

public:
    Ball(float startX, float startY, float radius, float initialSpeed);
    ~Ball();

    void LoadSprite(const char* spritePath);
    void UnloadSprite();
    void AdjustSpeed(float delta);
    float GetSpeed() const;
    void UpdateBall(float dt, int screenWidth, int screenHeight);
    void Draw() const;
};