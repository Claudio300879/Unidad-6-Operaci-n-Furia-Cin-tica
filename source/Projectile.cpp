#include "Projectile.h"
#include <math.h>

Projectile::Projectile()
    : position{ 0.0f, 0.0f },
    velocity{ 0.0f, 0.0f },
    radius(12.0f),
    gravity(500.0f),
    active(false),
    hasTexture(false),
    sprite{ 0 } {
}

Projectile::~Projectile() {
    UnloadSprite();
}

void Projectile::LoadSprite(const char* path) {
    if (FileExists(path)) {
        sprite = LoadTexture(path);
        hasTexture = (sprite.id > 0);
    }
    else {
        hasTexture = false;
    }
}

void Projectile::UnloadSprite() {
    if (hasTexture) {
        UnloadTexture(sprite);
        sprite = { 0 };
        hasTexture = false;
    }
}

void Projectile::Launch(Vector2 startPos, float angleDeg, float power, float gravityValue) {
    float rad = angleDeg * DEG2RAD;
    position = startPos;
    velocity.x = cosf(rad) * power;
    velocity.y = -sinf(rad) * power; // Crece hacia abajo
    gravity = gravityValue;
    active = true;
}

void Projectile::Update(float dt, int screenWidth, int screenHeight) {
    if (!active) return;

    // MRUV en Y (gravedad) + MRU en X
    velocity.y += gravity * dt;
    position.x += velocity.x * dt;
    position.y += velocity.y * dt;

    // Desactivar si sale de los bordes útiles de la pantalla
    if (position.x - radius > screenWidth ||
        position.x + radius < 0.0f ||
        position.y - radius > screenHeight) {
        active = false;
    }
}

void Projectile::Draw() {
    if (!active) return;

    if (hasTexture) {
        float scale = (radius * 2.0f) / (sprite.width > 0 ? sprite.width : 1);
        DrawTextureEx(
            sprite,
            Vector2{ position.x - (sprite.width * scale) * 0.5f, position.y - (sprite.height * scale) * 0.5f },
            0.0f,
            scale,
            WHITE
        );
    }
    else {
        DrawCircleV(position, radius, ORANGE);
    }
}

bool Projectile::IsActive() const {
    return active;
}

Vector2 Projectile::GetPosition() const {
    return position;
}

float Projectile::GetRadius() const {
    return radius;
}
