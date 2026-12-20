#include "Game.h"
#include <algorithm>
#include <math.h>

static Texture2D LoadTextureSafe(const char* path, bool& loaded) {
    loaded = false;
    if (FileExists(path)) {
        Texture2D tex = LoadTexture(path);
        if (tex.id > 0) {
            loaded = true;
            return tex;
        }
    }
    return Texture2D{ 0 };
}

Game::Game()
    : screenWidth(800),
    screenHeight(600),
    targetFPS(60),
    state(GameState::Menu),
    playerPos({ 80.0f, 520.0f }),
    angle(45.0f),
    power(850.0f),
    gravity(340.0f),
    score(0),
    lives(5),
    spawnTimer(2.2f),
    spawnInterval(3.4f),
    nextEnemyType(0),
    escapeCooldown(0.5f),
    playerTex{ 0 },
    ballTex{ 0 },
    shellVerdeTex{ 0 },
    shellAzulTex{ 0 },
    shellRojoTex{ 0 },
    hasPlayerTex(false),
    hasBallTex(false),
    hasShellVerdeTex(false),
    hasShellAzulTex(false),
    hasShellRojoTex(false),
    projectile(),
    enemies() {
    InitWindow(screenWidth, screenHeight, "Operacion: Furia Cinetica");
    SetTargetFPS(targetFPS);
    SetRandomSeed(static_cast<unsigned int>(GetTime() * 1000.0));
    LoadAssets();
}

Game::~Game() {
    projectile.UnloadSprite();
    UnloadAssets();
    CloseWindow();
}

void Game::LoadAssets() {
    playerTex = LoadTextureSafe("resources/player.png", hasPlayerTex);
    ballTex = LoadTextureSafe("resources/ball.png", hasBallTex);
    shellVerdeTex = LoadTextureSafe("resources/shell_verde.png", hasShellVerdeTex);
    shellAzulTex = LoadTextureSafe("resources/shell_azul.png", hasShellAzulTex);
    shellRojoTex = LoadTextureSafe("resources/shell_rojo.png", hasShellRojoTex);
}

void Game::UnloadAssets() {
    if (hasPlayerTex)     UnloadTexture(playerTex);
    if (hasBallTex)       UnloadTexture(ballTex);
    if (hasShellVerdeTex) UnloadTexture(shellVerdeTex);
    if (hasShellAzulTex)  UnloadTexture(shellAzulTex);
    if (hasShellRojoTex)  UnloadTexture(shellRojoTex);
}

const Texture2D* Game::GetEnemyTexture(EnemyType type) const {
    switch (type) {
    case EnemyType::MRU_Horizontal: return hasShellVerdeTex ? &shellVerdeTex : nullptr;
    case EnemyType::Gravity_Fall:   return hasShellAzulTex ? &shellAzulTex : nullptr;
    case EnemyType::Gravity_Bounce: return hasShellRojoTex ? &shellRojoTex : nullptr;
    default: return nullptr;
    }
}

void Game::ResetGame() {
    angle = 45.0f;
    power = 850.0f;
    gravity = 340.0f;
    score = 0;
    lives = 5;
    spawnTimer = 2.2f;
    nextEnemyType = 0;
    escapeCooldown = 0.5f;
    enemies.clear();
    projectile = Projectile();
}

void Game::ProcessInput(float dt) {
    if (state == GameState::Menu) {
        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) {
            ResetGame();
            state = GameState::Playing;
        }
        return;
    }

    if (state == GameState::GameOver) {
        if (IsKeyPressed(KEY_R)) {
            ResetGame();
            state = GameState::Playing;
        }
        return;
    }

    float angleSpeed = 75.0f;
    float powerSpeed = 500.0f;

    if (IsKeyDown(KEY_UP))    angle += angleSpeed * dt;
    if (IsKeyDown(KEY_DOWN))  angle -= angleSpeed * dt;
    if (IsKeyDown(KEY_RIGHT)) power += powerSpeed * dt;
    if (IsKeyDown(KEY_LEFT))  power -= powerSpeed * dt;

    if (angle < 5.0f)     angle = 5.0f;
    if (angle > 85.0f)    angle = 85.0f;
    if (power < 500.0f)   power = 500.0f;
    if (power > 1800.0f)  power = 1800.0f;

    if (IsKeyPressed(KEY_SPACE)) {
        float rad = angle * DEG2RAD;
        Vector2 muzzlePos = {
            playerPos.x + cosf(rad) * 35.0f,
            playerPos.y - sinf(rad) * 35.0f
        };
        projectile.Launch(muzzlePos, angle, power, gravity);
    }
}

void Game::SpawnEnemy() {
    int wave = nextEnemyType % 3;
    nextEnemyType++;

    if (wave == 0) {
        // Objetivo 1: MRU horizontal | Objetivo 2: MRUV horizontal (acelera hacia la izquierda)
        float y1 = static_cast<float>(GetRandomValue(130, 210));
        float y2 = static_cast<float>(GetRandomValue(250, 340));
        float vx1 = -static_cast<float>(GetRandomValue(105, 140));
        float vx2 = -static_cast<float>(GetRandomValue(75, 105));

        enemies.emplace_back(
            EnemyType::MRU_Horizontal,
            Vector2{ static_cast<float>(screenWidth) + 25.0f, y1 },
            Vector2{ vx1, 0.0f },
            18.0f,
            0.0f
        );
        enemies.emplace_back(
            EnemyType::MRU_Horizontal,
            Vector2{ static_cast<float>(screenWidth) + 95.0f, y2 },
            Vector2{ vx2, 0.0f },
            18.0f,
            -55.0f
        );
    }
    else if (wave == 1) {
        // Caida en MRU vertical (velocidad constante, posicion X aleatoria)
        float x = static_cast<float>(GetRandomValue(300, 720));
        float vy = static_cast<float>(GetRandomValue(85, 110));
        enemies.emplace_back(
            EnemyType::Gravity_Fall,
            Vector2{ x, -25.0f },
            Vector2{ 0.0f, vy },
            20.0f,
            0.0f
        );
    }
    else {
        // Caida + rebote progresivo
        float x = static_cast<float>(GetRandomValue(360, 700));
        float vx = -static_cast<float>(GetRandomValue(65, 105));
        enemies.emplace_back(
            EnemyType::Gravity_Bounce,
            Vector2{ x, 40.0f },
            Vector2{ vx, 0.0f },
            20.0f,
            270.0f
        );
    }
}

void Game::CheckCollisions() {
    if (!projectile.IsActive()) return;

    Vector2 pPos = projectile.GetPosition();
    float pRad = projectile.GetRadius();

    for (Enemy& enemy : enemies) {
        if (!enemy.IsActive()) continue;

        if (CheckCollisionCircles(pPos, pRad, enemy.GetPosition(), enemy.GetRadius())) {
            EnemyType hitType = enemy.GetType();
            enemy.Deactivate();
            projectile = Projectile();

            if (hitType == EnemyType::MRU_Horizontal) score += 15;
            else if (hitType == EnemyType::Gravity_Bounce) score += 20;
            else score += 10;
            break;
        }
    }
}

void Game::UpdateGame(float dt) {
    ProcessInput(dt);
    if (state != GameState::Playing) return;

    if (escapeCooldown > 0.0f) {
        escapeCooldown -= dt;
        if (escapeCooldown < 0.0f) escapeCooldown = 0.0f;
    }

    spawnTimer += dt;
    if (spawnTimer >= spawnInterval) {
        spawnTimer = 0.0f;
        SpawnEnemy();
    }

    projectile.Update(dt, screenWidth, screenHeight);

    for (Enemy& enemy : enemies) {
        if (!enemy.IsActive()) continue;

        bool escaped = false;
        enemy.Update(dt, screenWidth, screenHeight, escaped);
        if (escaped && escapeCooldown <= 0.0f) {
            lives--;
            escapeCooldown = 0.45f;
            if (lives <= 0) {
                lives = 0;
                state = GameState::GameOver;
                break;
            }
        }
    }

    CheckCollisions();

    enemies.erase(
        std::remove_if(enemies.begin(), enemies.end(), [](const Enemy& e) { return !e.IsActive(); }),
        enemies.end()
    );
}

void Game::DrawHud() {
    DrawRectangle(12, 12, 230, 112, Fade(BLACK, 0.55f));
    DrawRectangleLines(12, 12, 230, 112, Fade(RAYWHITE, 0.35f));

    DrawText(TextFormat("Angulo: %.1f deg", angle), 22, 20, 20, RAYWHITE);
    DrawText(TextFormat("Potencia: %.0f", power), 22, 45, 20, RAYWHITE);
    DrawText(TextFormat("Puntaje: %d", score), 22, 70, 20, RAYWHITE);
    DrawText(TextFormat("Vidas: %d", lives), 22, 95, 20, RAYWHITE);
}

void Game::DrawSpriteLegendItem(const Texture2D* tex, Color fallbackColor, float x, float y, const char* label) const {
    if (tex != nullptr && tex->id > 0) {
        float scale = 32.0f / (tex->width > 0 ? static_cast<float>(tex->width) : 1.0f);
        DrawTextureEx(*tex, Vector2{ x, y - 6.0f }, 0.0f, scale, WHITE);
    }
    else {
        DrawCircleV(Vector2{ x + 14.0f, y + 8.0f }, 12.0f, fallbackColor);
    }
    DrawText(label, static_cast<int>(x + 44.0f), static_cast<int>(y + 2.0f), 18, RAYWHITE);
}

void Game::DrawMenu() {
    DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.72f));

    int boxW = 640;
    int boxH = 440;
    int boxX = (screenWidth - boxW) / 2;
    int boxY = (screenHeight - boxH) / 2;

    DrawRectangle(boxX, boxY, boxW, boxH, Fade(Color{ 20, 26, 36, 255 }, 0.92f));
    DrawRectangleLines(boxX, boxY, boxW, boxH, Fade(GOLD, 0.85f));

    DrawText("OPERACION: FURIA CINETICA", boxX + 75, boxY + 26, 32, GOLD);
    //DrawText("Simulador de tiro oblicuo ", boxX + 100, boxY + 66, 18, LIGHTGRAY);

    DrawText("Controles", boxX + 36, boxY + 112, 22, SKYBLUE);
    DrawText("ARRIBA / ABAJO : Ajustar angulo (5 deg - 85 deg)", boxX + 48, boxY + 142, 18, RAYWHITE);
    DrawText("IZQUIERDA / DERECHA : Ajustar potencia (500 - 1800)", boxX + 48, boxY + 168, 18, RAYWHITE);
    DrawText("ESPACIO : Disparar proyectil (tiro parabolico)", boxX + 48, boxY + 194, 18, RAYWHITE);
    DrawText("R : Reiniciar al terminar la partida", boxX + 48, boxY + 220, 18, RAYWHITE);

    DrawText("Objetivos", boxX + 36, boxY + 262, 22, SKYBLUE);
    DrawSpriteLegendItem(hasShellVerdeTex ? &shellVerdeTex : nullptr, GREEN, static_cast<float>(boxX + 48), static_cast<float>(boxY + 296), "MRU y MRUV horizontal (15 pts)");
    DrawSpriteLegendItem(hasShellAzulTex ? &shellAzulTex : nullptr, SKYBLUE, static_cast<float>(boxX + 48), static_cast<float>(boxY + 332), "Caida vertical MRU (10 pts)");
    DrawSpriteLegendItem(hasShellRojoTex ? &shellRojoTex : nullptr, RED, static_cast<float>(boxX + 48), static_cast<float>(boxY + 368), "Gravedad + rebote (20 pts)");

    DrawText("Presiona ENTER para comenzar", boxX + 150, boxY + 404, 24, YELLOW);
}

void Game::Run() {
    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        if (dt > 0.05f) dt = 0.05f;

        UpdateGame(dt);

        BeginDrawing();
        ClearBackground(RAYWHITE);

        // Suelo visual de referencia para los rebotes
        DrawLine(0, screenHeight - 30, screenWidth, screenHeight - 30, LIGHTGRAY);

        // Jugador fijo abajo a la izquierda
        if (hasPlayerTex) {
            float scale = 56.0f / (playerTex.width > 0 ? static_cast<float>(playerTex.width) : 1.0f);
            Vector2 drawPos{
                playerPos.x - (playerTex.width * scale) * 0.5f,
                playerPos.y - (playerTex.height * scale) * 0.5f
            };
            DrawTextureEx(playerTex, drawPos, 0.0f, scale, WHITE);
        }
        else {
            DrawRectangleV(
                Vector2{ playerPos.x - 20.0f, playerPos.y - 20.0f },
                Vector2{ 40.0f, 40.0f },
                DARKBLUE
            );
        }

        // Linea de punteria y vista previa de trayectoria solo durante la partida
        if (state == GameState::Playing) {
            float rad = angle * DEG2RAD;
            Vector2 muzzlePos = {
                playerPos.x + cosf(rad) * 35.0f,
                playerPos.y - sinf(rad) * 35.0f
            };
            Vector2 aimEnd = {
                playerPos.x + cosf(rad) * 60.0f,
                playerPos.y - sinf(rad) * 60.0f
            };
            DrawLineEx(playerPos, aimEnd, 3.0f, RED);

            float vx0 = cosf(rad) * power;
            float vy0 = -sinf(rad) * power;
            for (int i = 1; i <= 8; i++) {
                float t = i * 0.08f;
                Vector2 dotPos{
                    muzzlePos.x + vx0 * t,
                    muzzlePos.y + vy0 * t + 0.5f * gravity * t * t
                };
                if (dotPos.y > screenHeight - 30.0f) break;
                DrawCircleV(dotPos, 3.0f, Fade(RED, 0.55f));
            }
        }

        // Proyectil (sprite ball.png si esta cargado)
        if (projectile.IsActive()) {
            if (hasBallTex) {
                float pRad = projectile.GetRadius();
                float scale = (pRad * 2.2f) / (ballTex.width > 0 ? static_cast<float>(ballTex.width) : 1.0f);
                Vector2 pPos = projectile.GetPosition();
                Vector2 drawPos{
                    pPos.x - (ballTex.width * scale) * 0.5f,
                    pPos.y - (ballTex.height * scale) * 0.5f
                };
                DrawTextureEx(ballTex, drawPos, 0.0f, scale, WHITE);
            }
            else {
                projectile.Draw();
            }
        }

        // Enemigos con sprites compartidos
        for (const Enemy& enemy : enemies) {
            enemy.Draw(GetEnemyTexture(enemy.GetType()));
        }

        if (state == GameState::Playing || state == GameState::GameOver) {
            DrawHud();
        }

        if (state == GameState::Menu) {
            DrawMenu();
        }
        else if (state == GameState::GameOver) {
            DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.55f));
            DrawText("GAME OVER", screenWidth / 2 - 120, screenHeight / 2 - 40, 40, WHITE);
            DrawText(TextFormat("Puntaje final: %d", score), screenWidth / 2 - 110, screenHeight / 2 + 15, 24, RAYWHITE);
            DrawText("Presiona R para reiniciar", screenWidth / 2 - 135, screenHeight / 2 + 55, 22, YELLOW);
        }

        EndDrawing();
    }
}
