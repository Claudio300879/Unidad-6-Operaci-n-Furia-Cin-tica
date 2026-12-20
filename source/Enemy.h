#pragma once
#include "raylib.h"

enum class EnemyType {
    MRU_Horizontal,
    Gravity_Fall,
    Gravity_Bounce
};

class Enemy {
private:
    EnemyType type;
    Vector2 position;
    Vector2 velocity;
    float radius;
    float gravity;
    int bouncesLeft;
    bool active;
    bool hasEnteredScreen;

public:
    Enemy(EnemyType type, Vector2 startPos, Vector2 startVel, float radius = 20.0f, float gravityValue = 350.0f);

    void Update(float dt, int screenWidth, int screenHeight, bool& escaped);
    void Draw(const Texture2D* sprite = nullptr) const;

    bool IsActive() const;
    void Deactivate();
    Vector2 GetPosition() const;
    float GetRadius() const;
    EnemyType GetType() const;
};
