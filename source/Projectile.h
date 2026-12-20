#pragma once
#include "raylib.h"

class Projectile {
private:
    Vector2 position;
    Vector2 velocity;
    float radius;
    float gravity;
    bool active;
    bool hasTexture;
    Texture2D sprite;

public:
    Projectile();
    ~Projectile();

    void Launch(Vector2 startPos, float angleDeg, float power, float gravityValue = 500.0f);
    void Update(float dt, int screenWidth, int screenHeight);
    void Draw();

    void LoadSprite(const char* path);
    void UnloadSprite();

    bool IsActive() const;
    Vector2 GetPosition() const;
    float GetRadius() const;
};

