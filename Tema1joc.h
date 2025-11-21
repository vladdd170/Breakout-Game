#pragma once
#include <vector>
#include "utils/glm_utils.h"

// Structuri pentru elementele jocului
struct Ball {
    glm::vec2 pos;
    glm::vec2 velocity;
    float radius;
    bool isStuck; // Lipita de paleta
};

struct Brick {
    glm::vec2 pos; // Colt stanga jos
    glm::vec2 size;
    glm::vec3 color;
    bool isAlive;
    int hits_required; // Cat mai e nevoie sa se lov pt distrugere
};

struct Paddle {
    glm::vec2 pos; // Centrul paletei
    float width;   // Latimea totala in pixeli
    float height;  // Inaltimea totala in pixeli
    std::vector<glm::ivec2> shape; // Forma din meniu
};

struct Particle {
    glm::vec2 pos;
    glm::vec2 velocity;
    glm::vec3 color;
    float life; // Timp ramas de trait
};

class Tema1joc
{
public:
    // Constructorul primeste parametrii necesari pentru initializare
    Tema1joc(std::vector<glm::ivec2> paddleShape, int initialLives, glm::vec2 logicSpace, float cellSize, float cellSpacing);
    ~Tema1joc();

    void Update(float deltaTimeSeconds);
    void OnKeyPress(int key);

    // Functii publice (Getters) pentru ca Tema1 sa poata citi datele pentru randare
    const Ball& GetBall() const { return ball; }
    Paddle& GetPaddle() { return paddle; }
    const std::vector<Brick>& GetBricks() const { return bricks; }
    int GetScore() const { return score; }
    int GetLives() const { return lives; }
    bool IsGameOver() const { return lives <= 0 || bricksRemaining <= 0; }

    // Getteri pentru animatii particule
    const std::vector<Particle>& GetParticles() const { return particles; }
    bool WasBrickBroken() const { return brickWasBroken; }

private:
    void LoadLevel(); // Functie pentru crearea caramizilor
    void CheckCollisions(); // Functie pentru gestionare coliziuni
    void ResetPaddleAndBall();

    void SpawnParticles(glm::vec2 pos, glm::vec3 color);

    // O functie helper pentru a detecta coliziunea Cerc vs AABB
    // Va returna 'true' daca exista coliziune si 'false' daca nu
    bool CheckCollisionCircleAABB(const Ball& ball, const glm::vec2& aabb_pos, const glm::vec2& aabb_size);

    glm::vec2 logicSpace;
    Ball ball;
    Paddle paddle;
    std::vector<Brick> bricks;

    int score;
    int lives;
    int bricksRemaining; // Pentru a stii cand am castigat
    float gameCellSize;  // Stocam marimea celulei pentru a calcula lungimea paletei
    float gameCellSpacing;

    // Flag si variabila pentru particule
    std::vector<Particle> particles;
    bool brickWasBroken;
};