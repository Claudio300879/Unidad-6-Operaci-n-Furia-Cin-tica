#pragma once
#include <vector>
#include "raylib.h"
#include "Projectile.h"
#include "Enemy.h"

enum class GameState {
    Menu,
    Playing,
    GameOver
};

class Game {
private:
    int screenWidth;
    int screenHeight;
    int targetFPS;

    GameState state;

    Vector2 playerPos;
    float angle;      // en grados
    float power;      // potencia inicial del disparo
    float gravity;    // gravedad aplicada al proyectil
    int score;
    int lives;

    float spawnTimer;
    float spawnInterval;
    int nextEnemyType;
    float escapeCooldown;

    Texture2D playerTex;
    Texture2D ballTex;
    Texture2D shellVerdeTex;
    Texture2D shellAzulTex;
    Texture2D shellRojoTex;

    bool hasPlayerTex;
    bool hasBallTex;
    bool hasShellVerdeTex;
    bool hasShellAzulTex;
    bool hasShellRojoTex;

    Projectile projectile;
    std::vector<Enemy> enemies;

    void LoadAssets();
    void UnloadAssets();
    const Texture2D* GetEnemyTexture(EnemyType type) const;

    void ProcessInput(float dt);
    void SpawnEnemy();
    void UpdateGame(float dt);
    void CheckCollisions();
    void ResetGame();
    void DrawHud();
    void DrawMenu();
    void DrawSpriteLegendItem(const Texture2D* tex, Color fallbackColor, float x, float y, const char* label) const;

public:
    Game();
    ~Game();
    void Run();
};
