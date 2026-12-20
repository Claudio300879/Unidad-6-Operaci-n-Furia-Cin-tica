#include "Enemy.h"

Enemy::Enemy(EnemyType type, Vector2 startPos, Vector2 startVel, float radius, float gravityValue)
    : type(type),
    position(startPos),
    velocity(startVel),
    radius(radius),
    gravity(gravityValue),
    bouncesLeft(3),
    active(true),
    hasEnteredScreen(false) {
}

void Enemy::Update(float dt, int screenWidth, int screenHeight, bool& escaped) {
    escaped = false;
    if (!active) return;

    float groundY = static_cast<float>(screenHeight) - 30.0f;

    switch (type) {
    case EnemyType::MRU_Horizontal:
        if (gravity != 0.0f) {
            velocity.x += gravity * dt;
            if (velocity.x < -320.0f) velocity.x = -320.0f;
            if (velocity.x > 320.0f)  velocity.x = 320.0f;
        }
        position.x += velocity.x * dt;
        if (position.x >= 0.0f && position.x <= screenWidth) {
            hasEnteredScreen = true;
        }
        if (hasEnteredScreen && (position.x + radius < 0.0f || position.x - radius > screenWidth)) {
            active = false;
            escaped = true;
        }
        break;

    case EnemyType::Gravity_Fall:
        // MRU vertical: velocidad constante en Y (sin aceleracion gravitatoria)
        position.y += velocity.y * dt;
        if (position.y >= 0.0f) {
            hasEnteredScreen = true;
        }
        if (hasEnteredScreen && position.y - radius > screenHeight) {
            active = false;
            escaped = true;
        }
        break;

    case EnemyType::Gravity_Bounce:
        velocity.y += gravity * dt;
        position.x += velocity.x * dt;
        position.y += velocity.y * dt;

        if (position.y >= 0.0f && position.x <= screenWidth) {
            hasEnteredScreen = true;
        }

        if (position.y + radius >= groundY) {
            position.y = groundY - radius;
            if (bouncesLeft > 0) {
                velocity.y = -velocity.y * 0.78f;
                bouncesLeft--;
            }
            else {
                active = false;
                escaped = hasEnteredScreen;
            }
        }

        if (hasEnteredScreen && (position.x + radius < 0.0f || position.x - radius > screenWidth)) {
            active = false;
            escaped = true;
        }
        break;
    }
}

void Enemy::Draw(const Texture2D* sprite) const {
    if (!active) return;

    if (sprite != nullptr && sprite->id > 0) {
        float scale = (radius * 2.2f) / (sprite->width > 0 ? static_cast<float>(sprite->width) : 1.0f);
        Vector2 drawPos{
            position.x - (sprite->width * scale) * 0.5f,
            position.y - (sprite->height * scale) * 0.5f
        };
        DrawTextureEx(*sprite, drawPos, 0.0f, scale, WHITE);
        return;
    }

    switch (type) {
    case EnemyType::MRU_Horizontal:
        DrawRectangleV(
            Vector2{ position.x - radius * 1.4f, position.y - radius * 0.7f },
            Vector2{ radius * 2.8f, radius * 1.4f },
            GREEN
        );
        break;

    case EnemyType::Gravity_Fall:
        DrawCircleV(position, radius, SKYBLUE);
        break;

    case EnemyType::Gravity_Bounce:
        DrawCircleV(position, radius, RED);
        break;
    }
}

bool Enemy::IsActive() const { return active; }
void Enemy::Deactivate() { active = false; }
Vector2 Enemy::GetPosition() const { return position; }
float Enemy::GetRadius() const { return radius; }
EnemyType Enemy::GetType() const { return type; }
