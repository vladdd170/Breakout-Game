#pragma once

#include "components/simple_scene.h"
#include "lab_m1/Tema1/Tema1joc.h"
#include <string>

#include "core/gpu/mesh.h"
#include "utils/glm_utils.h"
#include "components/text_renderer.h"

namespace m1
{
    class Tema1 : public gfxc::SimpleScene
    {
    public:
        Tema1();
        ~Tema1();
        void Init() override;

    private:
        void FrameStart() override;
        void Update(float deltaTimeSeconds) override;
        void FrameEnd() override;

        // functii de input
        void OnInputUpdate(float deltaTime, int mods) override;
        void OnKeyPress(int key, int mods) override;
        void OnKeyRelease(int key, int mods) override;
        void OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) override;
        void OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY) override;
        void OnWindowResize(int width, int height) override;

        // variabilele meniului
        int gridRows, gridCols;
        float cellSize, cellSpacing;
        float rectWidth, rectHeight;
        glm::vec3 rectCorner;
        float panelSquareSize;
        glm::vec3 panelCorner;
        glm::ivec2 resolution;
        int viewX, viewY, viewWidth, viewHeight;
        const glm::vec2 logicSpace = glm::vec2(1280, 720);
        std::vector<glm::ivec2> placedGridSquares;
        bool isDragging;
        glm::vec2 mouseDragPos;
        int lives;
        bool constraintsMet;

        // variabile pentru shake camera
        glm::vec2 renderOffset; // deplasarea curenta a camerei
        float shakeTime;        // cat timp mai dureaza shake-ul

        // matrici helper pentru 2D
        glm::mat3 Translate2D(float tx, float ty);
        glm::mat3 Scale2D(float sx, float sy);

        // functii helper pentru meniu
        glm::vec2 ViewportToLogicCoords(int mouseX, int mouseY);
        bool isCellOccupied(int r, int c);
        void ValidateConstraints();

        // Variabile pentru managerul de stare
        enum class GameState {
            STATE_MENU,
            STATE_GAME
        };
        GameState currentState;
        Tema1joc* gameInstance;
        glm::vec2 startButtonPos;
        float startButtonSize;

        gfxc::TextRenderer* textRenderer;

        // Functii de structura
        void UpdateMenu(float deltaTimeSeconds);
        void RenderMenu();
        void RenderGame();
        void RenderPaddle(glm::vec2 centerPosition);

        // Functii de creare la forme geometrice
        Mesh* CreateSquare(const std::string& name, glm::vec3 leftBottomCorner, float length, glm::vec3 color, bool fill = false);
        Mesh* CreateCircle(const std::string& name, glm::vec3 center, float radius, glm::vec3 color, bool fill = false, int numSegments = 30);
    };
}