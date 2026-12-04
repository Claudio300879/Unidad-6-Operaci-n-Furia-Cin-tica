#include "Ball.h"
#include <cmath>

Ball::Ball(float startX, float startY, float radius, float initialSpeed)
    : position{ startX, startY },
      direction{ 0.7071f, 0.7071f },
      radius(radius),
      speed(initialSpeed),
      sprite{},
      spriteLoaded(false) {
}

Ball::~Ball() {
    UnloadSprite();
}

void Ball::LoadSprite(const char* spritePath) {
    UnloadSprite();
    if (spritePath != nullptr && FileExists(spritePath)) {
        sprite = LoadTexture(spritePath);
        spriteLoaded = (sprite.id != 0);
    }
}

void Ball::UnloadSprite() {
    if (spriteLoaded) {
        UnloadTexture(sprite);
        sprite = {};
        spriteLoaded = false;
    }
}

void Ball::AdjustSpeed(float delta) {
    speed += delta;
    if (speed < 50.0f) {
        speed = 50.0f;
    }
    if (speed > 1200.0f) {
        speed = 1200.0f;
    }
}

float Ball::GetSpeed() const {
    return speed;
}

void Ball::UpdateBall(float dt, int screenWidth, int screenHeight) {
    position.x += direction.x * speed * dt;
    position.y += direction.y * speed * dt;

    bool bounced = false;

    if (position.x - radius < 0.0f) {
        position.x = radius;
        bounced = true;
    } else if (position.x + radius > static_cast<float>(screenWidth)) {
        position.x = static_cast<float>(screenWidth) - radius;
        bounced = true;
    }

    if (position.y - radius < 0.0f) {
        position.y = radius;
        bounced = true;
    } else if (position.y + radius > static_cast<float>(screenHeight)) {
        position.y = static_cast<float>(screenHeight) - radius;
        bounced = true;
    }

    if (bounced) {
        float angle = static_cast<float>(GetRandomValue(20, 340)) * DEG2RAD;
        if (std::fabs(std::cos(angle)) < 0.25f) {
            angle += 0.45f;
        }
        direction.x = std::cos(angle);
        direction.y = std::sin(angle);
    }
}

void Ball::Draw() const {
    if (spriteLoaded) {
        // Dibujo un circulo con el radio designado en el centro para utilizar DrawCircleV y mostrar el punto de referencia
       // DrawCircleV(position, 4.0f, Fade(YELLOW, 0.75f));

        Rectangle src{ 0.0f, 0.0f, static_cast<float>(sprite.width), static_cast<float>(sprite.height) };
        Rectangle dst{ position.x, position.y, radius * 2.0f, radius * 2.0f };
        Vector2 origin{ radius, radius };
        DrawTexturePro(sprite, src, dst, origin, 0.0f, WHITE);
    } else {
        DrawCircleV(position, radius, RAYWHITE);
    }
}