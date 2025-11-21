#include "lab_m1/Tema1/Tema1joc.h"
#include <iostream>
#include <algorithm>
#include <cstdlib>

#define GLFW_KEY_SPACE   32
#define GLFW_KEY_LEFT    263
#define GLFW_KEY_RIGHT   262


Tema1joc::Tema1joc(std::vector<glm::ivec2> paddleShape, int initialLives, glm::vec2 logicSpace, float cellSize, float cellSpacing)
{
    this->logicSpace = logicSpace;
    this->lives = initialLives;
    this->score = 0;
    this->bricksRemaining = 0;
    this->gameCellSize = cellSize;
    this->gameCellSpacing = cellSpacing;

    brickWasBroken = false;

    // Initializare paleta
    paddle.shape = paddleShape;

    // Calculam marimea paletei pe baza formei (asa cum am facut in ValidateConstraints)
    if (paddle.shape.empty()) {
        paddle.width = 100; // O latime default daca forma e goala
        paddle.height = 20;
    }
    else {
        int min_r = paddle.shape[0].x, max_r = paddle.shape[0].x;
        int min_c = paddle.shape[0].y, max_c = paddle.shape[0].y;
        for (const auto& s : paddle.shape) {
            if (s.x < min_r) min_r = s.x; if (s.x > max_r) max_r = s.x;
            if (s.y < min_c) min_c = s.y; if (s.y > max_c) max_c = s.y;
        }
        int gridWidth = (max_c - min_c + 1);
        int gridHeight = (max_r - min_r + 1);
        paddle.width = gridWidth * cellSize + (gridWidth - 1) * cellSpacing;
        paddle.height = gridHeight * cellSize + (gridHeight - 1) * cellSpacing;
    }

    LoadLevel();
    ResetPaddleAndBall();
}

Tema1joc::~Tema1joc()
{
}

void Tema1joc::LoadLevel()
{
    bricks.clear();
    bricksRemaining = 0;

    int brickRows = 5;
    int brickCols = 12;
    float paddingX = 5.0f;
    float paddingY = 5.0f;
    float brickHeight = 30.0f;
    float totalPaddingX = (brickCols - 1) * paddingX;
    float brickWidth = (logicSpace.x - totalPaddingX) / (float)brickCols;
    float startX = 0;
    float startY = logicSpace.y - brickHeight;

    // Culorile
    glm::vec3 colorOrange(1.0f, 0.6f, 0.0f);
    glm::vec3 colorYellow(1.0f, 1.0f, 0.0f);
    glm::vec3 colorRed(1.0f, 0.0f, 0.0f);
    glm::vec3 colorGreen(0.1f, 0.8f, 0.1f);
    glm::vec3 colorBlue(0.0f, 0.0f, 1.0f);

    for (int r = 0; r < brickRows; r++)
    {
        glm::vec3 currentColor;
        int currentHits = 1; // Variabila de stocare a hit urilor

        // Setam culoarea si hit-urile pe baza randului
        if (r == 0) {
            currentColor = colorOrange;
            currentHits = 5; // HP Linia 1
        }
        else if (r == 1) {
            currentColor = colorYellow;
            currentHits = 4; // HP Linia 2
        }
        else if (r == 2) {
            currentColor = colorRed;
            currentHits = 3; // HP Linia 3
        }
        else if (r == 3) {
            currentColor = colorGreen;
            currentHits = 2; // HP Linia 4
        }
        else if (r == 4) {
            currentColor = colorBlue;
            currentHits = 1; // HP Linia 5
        }

        for (int c = 0; c < brickCols; c++)
        {
            Brick b;
            b.pos.x = startX + c * (brickWidth + paddingX);
            b.pos.y = startY - r * (brickHeight + paddingY);
            b.size = glm::vec2(brickWidth, brickHeight);
            b.color = currentColor;
            b.isAlive = true;

            b.hits_required = currentHits; // Aici setam HP-ul corect

            bricks.push_back(b);
            bricksRemaining++;
        }
    }
}

void Tema1joc::ResetPaddleAndBall()
{
    // Reseteaza pozitia paletei
    paddle.pos = glm::vec2(logicSpace.x / 2.0f, 50.0f);

    // Reseteaza bila
    ball.radius = 10.0f;
    ball.isStuck = true;
    ball.pos = paddle.pos + glm::vec2(0, paddle.height / 2.0f + ball.radius);
    ball.velocity = glm::vec2(0, 0); // Sta pe loc
}

void Tema1joc::Update(float deltaTimeSeconds)
{
    brickWasBroken = false; // Resetam flag-ul la fiecare cadru

    // Actualizam particulele
    for (int i = 0; i < particles.size(); ++i)
    {
        particles[i].life -= deltaTimeSeconds;
        if (particles[i].life <= 0)
        {
            // Stergem particula
            particles[i] = particles.back();
            particles.pop_back();
            --i;
        }
        else
        {
            // Aplicam gravitatia si miscam
            particles[i].velocity.y -= 700.0f * deltaTimeSeconds;
            particles[i].pos += particles[i].velocity * deltaTimeSeconds;
        }
    }

    if (ball.isStuck)
    {
        // Bila urmareste paleta
        ball.pos = paddle.pos + glm::vec2(0, paddle.height / 2.0f + ball.radius);
        return;
    }

    ball.pos += ball.velocity * deltaTimeSeconds;

    // Apeleaza functia de coliziuni
    CheckCollisions();

    // Verifica coliziunea cu podeaua
    if (ball.pos.y - ball.radius < 0)
    {
        lives--;
        ResetPaddleAndBall();
    }
}

void Tema1joc::OnKeyPress(int key)
{
    // Lansarea bilei
    if (key == GLFW_KEY_SPACE && ball.isStuck)
    {
        ball.isStuck = false;
        ball.velocity = glm::vec2(200.0f, 400.0f);
    }
}

void Tema1joc::CheckCollisions()
{
    // 1. Coliziuni cu peretii
    // Perete dreapta
    if (ball.pos.x + ball.radius > logicSpace.x) {
        ball.pos.x = logicSpace.x - ball.radius;
        ball.velocity.x *= -1;
    }
    // Perete stanga
    if (ball.pos.x - ball.radius < 0) {
        ball.pos.x = 0 + ball.radius;
        ball.velocity.x *= -1;
    }
    // Perete sus
    if (ball.pos.y + ball.radius > logicSpace.y) {
        ball.pos.y = logicSpace.y - ball.radius;
        ball.velocity.y *= -1;
    }

    // 2. Coliziune Bila-Paleta
    glm::vec2 paddle_aabb_pos = glm::vec2(paddle.pos.x - paddle.width / 2.0f, paddle.pos.y - paddle.height / 2.0f);
    glm::vec2 paddle_aabb_size = glm::vec2(paddle.width, paddle.height);

    if (CheckCollisionCircleAABB(ball, paddle_aabb_pos, paddle_aabb_size))
    {
        // 1. Calculam unghiul
        float diff = (ball.pos.x - paddle.pos.x) / (paddle.width / 2.0f);
        // 2. Modificam viteza X
        float maxVelX = 400.0f;
        ball.velocity.x = maxVelX * diff;
        // 3. Inversam viteza Y (mereu în sus)
        ball.velocity.y = std::abs(ball.velocity.y);
        // 4. Prevenim blocarea
        ball.pos.y = paddle_aabb_pos.y + paddle_aabb_size.y + ball.radius;
    }

    // 3. Coliziuni Bila-Caramizi
    // Iteram prin fiecare caramida
    for (auto& brick : bricks)
    {
        // Verificam doar caramizile acttive
        if (brick.isAlive)
        {
            // Verificam coliziunea
            if (CheckCollisionCircleAABB(ball, brick.pos, brick.size))
            {
                // 1. Am lovit o caramida, scadem hit-urile
                brick.hits_required--;

                // 2. Adaugam la scor
                score += 1;

                // 3. Verificam daca a fost distrusa
                if (brick.hits_required <= 0)
                {
                    brick.isAlive = false;
                    bricksRemaining--;

                    // Activam efectele speciale
                    brickWasBroken = true; // Pentru shake
                    SpawnParticles(brick.pos + brick.size / 2.0f, brick.color);
                }

                // 4. Calculam ricoseul (Bounce Logic)
                // Gasim centrul caramizii
                glm::vec2 brickCenter = brick.pos + brick.size / 2.0f;
                // Vectorul de la centrul bilei la centrul caramizii
                glm::vec2 diff = ball.pos - brickCenter;
                // Cat de mult se suprapun
                float overlapX = (ball.radius + brick.size.x / 2.0f) - std::abs(diff.x);
                float overlapY = (ball.radius + brick.size.y / 2.0f) - std::abs(diff.y);

                if (overlapX < overlapY)
                {
                    // Coliziune pe axa X
                    ball.velocity.x *= -1;

                    // Scoatem bila din caramida
                    ball.pos.x += (diff.x > 0 ? 1 : -1) * overlapX;
                }
                else
                {
                    // Coliziune pe axa Y
                    ball.velocity.y *= -1;

                    // Scoatem bila din caramida
                    ball.pos.y += (diff.y > 0 ? 1 : -1) * overlapY;
                }

                // Am lovit o caramida, iesim din bucla (o bila nu poate lovi 2 caramizi deodata)
                break;
            }
        }
    }
}

// COLIZIUNE CERC vs AABB
bool Tema1joc::CheckCollisionCircleAABB(const Ball& ball, const glm::vec2& aabb_pos, const glm::vec2& aabb_size)
{
    // Gaseste cel mai apropiat punct de pe AABB (dreptunghi) de centrul cercului
    float closestX = std::max(aabb_pos.x, std::min(ball.pos.x, aabb_pos.x + aabb_size.x));
    float closestY = std::max(aabb_pos.y, std::min(ball.pos.y, aabb_pos.y + aabb_size.y));

    // Calculeaza distanta dintre centrul cercului si acest punct apropiat
    float distanceX = ball.pos.x - closestX;
    float distanceY = ball.pos.y - closestY;

    // Teorema lui Pitagora
    float distanceSquared = (distanceX * distanceX) + (distanceY * distanceY);

    // Coliziunea are loc daca distanta patrata este mai mica decat raza patrata
    return distanceSquared < (ball.radius * ball.radius);
}

// Spawneaza particule
void Tema1joc::SpawnParticles(glm::vec2 pos, glm::vec3 color)
{
    int particleCount = 12; // Numarul de particule
    for (int i = 0; i < particleCount; ++i)
    {
        Particle p;
        p.pos = pos; // Toate pornesc din centrul caramizii

        // Viteza aleatorie (intr-un cerc)
        float angle = (rand() % 360) * 3.14159f / 180.0f;
        float speed = (rand() % 150) + 100.0f; // Viteza intre 100 si 250
        p.velocity = glm::vec2(cos(angle) * speed, sin(angle) * speed);

        p.color = color;
        p.life = 0.4f; // Traiesc 0.4 secunde

        particles.push_back(p);
    }
}