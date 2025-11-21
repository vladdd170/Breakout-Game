#include "lab_m1/Tema1/Tema1.h"
#include "lab_m1/Tema1/Tema1joc.h"

#include <vector>
#include <iostream>
#include <queue>
#include <set>
#include <cmath>

#include "core/gpu/mesh.h"
#include "components/text_renderer.h"
#include "utils/text_utils.h"

#define GLFW_KEY_SPACE   32
#define GLFW_KEY_LEFT    263
#define GLFW_KEY_RIGHT   262

using namespace m1;

// Constructor
Tema1::Tema1()
{
	gridRows = 9;
	gridCols = 12;
	cellSize = 0.0f;
	cellSpacing = 0.0f;
	rectWidth = 0.0f;
	rectHeight = 0.0f;
	rectCorner = glm::vec3(0);
	panelCorner = glm::vec3(0);
	panelSquareSize = 0.0f;
	resolution = glm::ivec2(1280, 720);
	isDragging = false;
	viewX = 0;
	viewY = 0;
	viewWidth = 1280;
	viewHeight = 720;
	mouseDragPos = glm::vec2(0, 0);
	lives = 10;
	constraintsMet = false;
	currentState = GameState::STATE_MENU;
	gameInstance = nullptr;
	startButtonSize = 0;

	textRenderer = nullptr;

	renderOffset = glm::vec2(0, 0);
	shakeTime = 0;
}

Tema1::~Tema1()
{
	delete gameInstance;
	delete textRenderer;
}

void Tema1::Init()
{
	resolution = window->props.resolution;

	auto camera = GetSceneCamera();
	camera->SetOrthographic(0, (float)logicSpace.x, 0, (float)logicSpace.y, 0.01f, 200);
	camera->SetPosition(glm::vec3(0, 0, 50));
	camera->SetRotation(glm::vec3(0));
	camera->Update();
	GetCameraInput()->SetActive(false);

	// Apelez functii locale pentru a crea mesh-urile
	meshes["cellFill"] = CreateSquare("cellFill", glm::vec3(0), 1, glm::vec3(0.7f, 0.85f, 1), true);
	meshes["cellOutline"] = CreateSquare("cellOutline", glm::vec3(0), 1, glm::vec3(0.05f), false);
	meshes["panelOutline"] = CreateSquare("panelOutline", glm::vec3(0), 1, glm::vec3(1, 0, 0), false);
	meshes["gridBorder"] = CreateSquare("gridBorder", glm::vec3(0), 1, glm::vec3(0, 0.15f, 0.5f), false);
	meshes["greenCube"] = CreateSquare("greenCube", glm::vec3(0), 1, glm::vec3(0.1f, 0.8f, 0.1f), true);

	{
		std::vector<VertexFormat> vertices = { VertexFormat(glm::vec3(0,0,0), glm::vec3(1,0,0)), VertexFormat(glm::vec3(0,-1,0), glm::vec3(1,0,0)), VertexFormat(glm::vec3(1,-0.5f,0), glm::vec3(1,0,0)), VertexFormat(glm::vec3(1,-0.5f,0), glm::vec3(1,0,0)), VertexFormat(glm::vec3(1.5f,0,0), glm::vec3(1,0,0)), VertexFormat(glm::vec3(1.5f,-1,0), glm::vec3(1,0,0)) };
		std::vector<unsigned int> indices = { 0, 1, 2, 3, 4, 5 };
		meshes["healthBarEndCap"] = new Mesh("healthBarEndCap");
		meshes["healthBarEndCap"]->InitFromData(vertices, indices);
		meshes["healthBarEndCap"]->SetDrawMode(GL_TRIANGLES);
	}
	{
		glm::vec3 greenColor = glm::vec3(0.1f, 0.8f, 0.1f);
		std::vector<VertexFormat> vertices = { VertexFormat(glm::vec3(0,0,0), greenColor), VertexFormat(glm::vec3(0,-1,0), greenColor), VertexFormat(glm::vec3(1,-0.5f,0), greenColor), VertexFormat(glm::vec3(1,-0.5f,0), greenColor), VertexFormat(glm::vec3(1.5f,0,0), greenColor), VertexFormat(glm::vec3(1.5f,-1,0), greenColor) };
		std::vector<unsigned int> indices = { 0, 1, 2, 3, 4, 5 };
		meshes["healthBarEndCapGreen"] = new Mesh("healthBarEndCapGreen");
		meshes["healthBarEndCapGreen"]->InitFromData(vertices, indices);
		meshes["healthBarEndCapGreen"]->SetDrawMode(GL_TRIANGLES);
	}
	{
		glm::vec3 colorCenter = glm::vec3(0.8f); glm::vec3 colorCorner = glm::vec3(0.4f);
		std::vector<VertexFormat> vertices = { VertexFormat(glm::vec3(0.5f,0.5f,0), colorCenter), VertexFormat(glm::vec3(0,0,0), colorCorner), VertexFormat(glm::vec3(1,0,0), colorCorner), VertexFormat(glm::vec3(1,1,0), colorCorner), VertexFormat(glm::vec3(0,1,0), colorCorner) };
		std::vector<unsigned int> indices = { 0, 1, 2,  0, 2, 3,  0, 3, 4,  0, 4, 1 };
		meshes["greyCubeInside"] = new Mesh("greyCubeInside");
		meshes["greyCubeInside"]->InitFromData(vertices, indices);
	}

	meshes["ball"] = CreateCircle("ball", glm::vec3(0), 1.0f, glm::vec3(1, 1, 1), true);
	meshes["brick"] = CreateSquare("brick", glm::vec3(0), 1.0f, glm::vec3(1, 1, 1), true);

	// Mesh-uri colorate pentru caramizi
	meshes["brick_orange"] = CreateSquare("brick_orange", glm::vec3(0), 1.0f, glm::vec3(1.0f, 0.6f, 0.0f), true);
	meshes["brick_yellow"] = CreateSquare("brick_yellow", glm::vec3(0), 1.0f, glm::vec3(1.0f, 1.0f, 0.0f), true);
	meshes["brick_red"] = CreateSquare("brick_red", glm::vec3(0), 1.0f, glm::vec3(1.0f, 0.0f, 0.0f), true);
	meshes["brick_green"] = CreateSquare("brick_green", glm::vec3(0), 1.0f, glm::vec3(0.1f, 0.8f, 0.1f), true);
	meshes["brick_blue"] = CreateSquare("brick_blue", glm::vec3(0), 1.0f, glm::vec3(0.0f, 0.0f, 1.0f), true);

	// Initializare text renderer
	std::string selfDirForShaders = ".";
	textRenderer = new gfxc::TextRenderer(selfDirForShaders, resolution.x, resolution.y);
	textRenderer->Load(PATH_JOIN("assets", "fonts", "HACK-bold.ttf"), 18);
}

void Tema1::FrameStart()
{
	glClearColor(0, 0, 0, 1);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	resolution = window->props.resolution;
	float logicAspect = logicSpace.x / logicSpace.y;
	float physicalAspect = (float)resolution.x / resolution.y;
	viewX = 0; viewY = 0;
	viewWidth = resolution.x; viewHeight = resolution.y;
	if (physicalAspect >= logicAspect) {
		viewWidth = (int)(viewHeight * logicAspect);
		viewX = (resolution.x - viewWidth) / 2;
	}
	else {
		viewHeight = (int)(viewWidth / logicAspect);
		viewY = (resolution.y - viewHeight) / 2;
	}
	glViewport(viewX, viewY, viewWidth, viewHeight);
}

void Tema1::Update(float deltaTimeSeconds)
{
	if (currentState == GameState::STATE_MENU)
	{
		UpdateMenu(deltaTimeSeconds);
		RenderMenu();
	}
	else if (currentState == GameState::STATE_GAME)
	{
		// Calculez logica de shake
		if (shakeTime > 0)
		{
			float intensity = 5.0f; // Cat de puternic e shake-ul (pixeli)
			renderOffset.x = (rand() % 100 / 50.0f - 1.0f) * intensity;
			renderOffset.y = (rand() % 100 / 50.0f - 1.0f) * intensity;
			shakeTime -= deltaTimeSeconds;
		}
		else
		{
			renderOffset = glm::vec2(0, 0);
		}

		if (gameInstance) {
			gameInstance->Update(deltaTimeSeconds);

			// Verific daca trebuie sa pornesc un shake nou
			if (gameInstance->WasBrickBroken()) {
				shakeTime = 0.1f;
			}
		}
		RenderGame();
		if (gameInstance && gameInstance->IsGameOver()) {
			std::cout << "GAME OVER! Score: " << gameInstance->GetScore() << std::endl;
			delete gameInstance;
			gameInstance = nullptr;
			currentState = GameState::STATE_MENU;
			lives = 10;
			placedGridSquares.clear();
			constraintsMet = false;
		}
	}
}

void Tema1::UpdateMenu(float deltaTimeSeconds)
{
	float gridUsableHeight = logicSpace.y * 0.7f;
	float spacingRatio = 0.18f;
	cellSize = gridUsableHeight / (gridRows + (gridRows - 1) * spacingRatio);
	cellSpacing = cellSize * spacingRatio;
	rectWidth = gridCols * cellSize + (gridCols - 1) * cellSpacing;
	rectHeight = gridUsableHeight;
	float marginX = 50.0f;
	float bottomMargin = 50.0f;
	rectCorner = glm::vec3(logicSpace.x - rectWidth - marginX, bottomMargin, 0);
	panelSquareSize = cellSize * 2.25f;
	panelCorner = glm::vec3(marginX, bottomMargin, 0);
	float borderPadding = cellSpacing * 0.6f;
	float greenCubeSize = cellSize * 1.5f;
	float greenCubeSpacing = cellSpacing * 2.0f;
	float greenBarY = rectCorner.y + rectHeight + borderPadding + (greenCubeSize * 0.5f);
	float lastGreenCubeX = 0;
	for (int i = 0; i < 10; i++) {
		if (i == 9) {
			lastGreenCubeX = marginX + i * (greenCubeSize + greenCubeSpacing);
		}
	}
	float markerScale = greenCubeSize;
	float markerX = lastGreenCubeX + greenCubeSize + greenCubeSpacing;
	float markerY = greenBarY + markerScale;
	startButtonPos = glm::vec2(markerX, markerY);
	startButtonSize = markerScale;
}

void Tema1::RenderMenu()
{
	glm::mat3 modelPanel = Translate2D(panelCorner.x, panelCorner.y) * Scale2D(panelSquareSize, panelSquareSize);
	RenderMesh2D(meshes["panelOutline"], shaders["VertexColor"], modelPanel);
	if (!isDragging)
	{
		float greyCubeSize = panelSquareSize * 0.6f;
		float greyCubeX = panelCorner.x + (panelSquareSize - greyCubeSize) / 2.0f;
		float greyCubeY = panelCorner.y + (panelSquareSize - greyCubeSize) / 2.0f;
		glm::mat3 modelGreyCube = Translate2D(greyCubeX, greyCubeY) * Scale2D(greyCubeSize, greyCubeSize);
		RenderMesh2D(meshes["greyCubeInside"], shaders["VertexColor"], modelGreyCube);
	}
	float borderPadding = cellSpacing * 0.6f;
	glm::mat3 modelBorder =
		Translate2D(rectCorner.x - borderPadding, rectCorner.y - borderPadding) *
		Scale2D(rectWidth + 2.0f * borderPadding, rectHeight + 2.0f * borderPadding);
	RenderMesh2D(meshes["gridBorder"], shaders["VertexColor"], modelBorder);
	float greenCubeSize = cellSize * 1.5f;
	float greenCubeSpacing = cellSpacing * 2.0f;
	float marginX = 50.0f;
	float greenBarY = rectCorner.y + rectHeight + borderPadding + (greenCubeSize * 0.5f);
	for (int i = 0; i < 10; i++)
	{
		float x = marginX + i * (greenCubeSize + greenCubeSpacing);
		float y = greenBarY;
		glm::mat3 modelGreenCube = Translate2D(x, y) * Scale2D(greenCubeSize, greenCubeSize);
		if (i < lives) {
			RenderMesh2D(meshes["greenCube"], shaders["VertexColor"], modelGreenCube);
		}
	}
	glm::mat3 modelMarker = Translate2D(startButtonPos.x, startButtonPos.y) * Scale2D(startButtonSize, startButtonSize);
	if (constraintsMet) {
		RenderMesh2D(meshes["healthBarEndCapGreen"], shaders["VertexColor"], modelMarker);
	}
	else {
		RenderMesh2D(meshes["healthBarEndCap"], shaders["VertexColor"], modelMarker);
	}
	for (int r = 0; r < gridRows; r++) {
		for (int c = 0; c < gridCols; c++) {
			float x = rectCorner.x + c * (cellSize + cellSpacing);
			float y = rectCorner.y + r * (cellSize + cellSpacing);
			glm::mat3 modelCell = Translate2D(x, y) * Scale2D(cellSize, cellSize);
			if (!isCellOccupied(r, c)) {
				RenderMesh2D(meshes["cellFill"], shaders["VertexColor"], modelCell);
			}
			RenderMesh2D(meshes["cellOutline"], shaders["VertexColor"], modelCell);
		}
	}
	for (const auto& squareCoords : placedGridSquares) {
		int r = squareCoords.x; int c = squareCoords.y;
		float x = rectCorner.x + c * (cellSize + cellSpacing);
		float y = rectCorner.y + r * (cellSize + cellSpacing);
		glm::mat3 modelPlaced = Translate2D(x, y) * Scale2D(cellSize, cellSize);
		RenderMesh2D(meshes["greyCubeInside"], shaders["VertexColor"], modelPlaced);
	}
	if (isDragging) {
		float greyCubeSize = panelSquareSize * 0.6f;
		float x = mouseDragPos.x - greyCubeSize / 2.0f;
		float y = mouseDragPos.y - greyCubeSize / 2.0f;
		glm::mat3 modelDrag = Translate2D(x, y) * Scale2D(greyCubeSize, greyCubeSize);
		RenderMesh2D(meshes["greyCubeInside"], shaders["VertexColor"], modelDrag);
	}
}

void Tema1::RenderGame()
{
	if (!gameInstance) return;
	const Paddle& paddle = gameInstance->GetPaddle();
	const Ball& ball = gameInstance->GetBall();
	const std::vector<Brick>& bricks = gameInstance->GetBricks();
	// 2. Randeaza paleta
	RenderPaddle(paddle.pos + renderOffset);
	// 3. Randeaza bila
	glm::mat3 modelBall = Translate2D(ball.pos.x + renderOffset.x, ball.pos.y + renderOffset.y) * Scale2D(ball.radius * 2, ball.radius * 2);
	RenderMesh2D(meshes["ball"], shaders["VertexColor"], modelBall);
	// 4. Randeaza caramizile
	for (const auto& brick : bricks)
	{
		if (brick.isAlive)
		{
			glm::mat3 modelBrick = Translate2D(brick.pos.x + renderOffset.x, brick.pos.y + renderOffset.y) * Scale2D(brick.size.x, brick.size.y);

			// ALEGEM MESH-UL PE BAZA NUMARULUI DE HIT-URI RAMASE
			// Nu mai conteaza culoarea initiala, ci doar hits_required
			Mesh* currentBrickMesh = nullptr;

			switch (brick.hits_required)
			{
			case 5:
				currentBrickMesh = meshes["brick_orange"];
				break;
			case 4:
				currentBrickMesh = meshes["brick_yellow"];
				break;
			case 3:
				currentBrickMesh = meshes["brick_red"];
				break;
			case 2:
				currentBrickMesh = meshes["brick_green"];
				break;
			case 1:
				currentBrickMesh = meshes["brick_blue"];
				break;
			default:
				currentBrickMesh = meshes["brick"]; // Alb
				break;
			}

			// Randam mesh-ul ales
			if (currentBrickMesh) {
				RenderMesh2D(currentBrickMesh, shaders["VertexColor"], modelBrick);
			}
		}
	}

	// 5. RANDARE PARTICULE
	const auto& particles = gameInstance->GetParticles();
	float epsilon = 0.001f;

	for (const auto& particle : particles)
	{
		// Alegem culoarea corecta
		Mesh* particleMesh = meshes["brick_blue"]; // Default
		if (glm::distance(particle.color, glm::vec3(1.0f, 0.6f, 0.0f)) < epsilon) particleMesh = meshes["brick_orange"];
		else if (glm::distance(particle.color, glm::vec3(1.0f, 1.0f, 0.0f)) < epsilon) particleMesh = meshes["brick_yellow"];
		else if (glm::distance(particle.color, glm::vec3(1.0f, 0.0f, 0.0f)) < epsilon) particleMesh = meshes["brick_red"];
		else if (glm::distance(particle.color, glm::vec3(0.1f, 0.8f, 0.1f)) < epsilon) particleMesh = meshes["brick_green"];

		// Marime particula (5x5 pixeli)
		// Se micsoreaza pe masura ce 'moare' (particle.life / 0.4f)
		float particleSize = 6.0f * (particle.life / 0.4f);

		glm::mat3 modelParticle = Translate2D(particle.pos.x + renderOffset.x, particle.pos.y + renderOffset.y) * Scale2D(particleSize, particleSize);
		RenderMesh2D(particleMesh, shaders["VertexColor"], modelParticle);
	}

	// 5. RANDARE SCOR

	// Creez string-ul "Score: X"
	std::string scoreString = "Score: " + std::to_string(gameInstance->GetScore());

	// Text renderer-ul deseneaza in coordonate de pixeli
	// Unde Y=0 este JOSUL ecranului
	float U_x = 10.0f; // 10 pixeli de la marginea stanga
	float U_y = resolution.y - 30.0f; // 30 pixeli de la marginea de sus

	textRenderer->RenderText(scoreString, U_x, U_y, 1.0f, glm::vec3(1, 1, 1)); // Culoare alba

	// 6. RANDARE VIETI

	// Creez string-ul "Lives: Y"
	std::string livesString = "Lives: " + std::to_string(gameInstance->GetLives());

	// Aliniere la dreapta (150 pixeli de la marginea dreapta)
	float L_x = resolution.x - 150.0f;
	float L_y = resolution.y - 30.0f; // Aceeasi inaltime ca al scor

	textRenderer->RenderText(livesString, L_x, L_y, 1.0f, glm::vec3(1, 1, 1)); // Culoare alba
}

// Randare paleta
void Tema1::RenderPaddle(glm::vec2 centerPosition)
{
	if (placedGridSquares.empty()) return;
	int min_r = placedGridSquares[0].x, max_r = placedGridSquares[0].x;
	int min_c = placedGridSquares[0].y, max_c = placedGridSquares[0].y;
	for (const auto& s : placedGridSquares) {
		if (s.x < min_r) min_r = s.x; if (s.x > max_r) max_r = s.x;
		if (s.y < min_c) min_c = s.y; if (s.y > max_c) max_c = s.y;
	}
	float formWidth = (max_c - min_c + 1) * cellSize + (max_c - min_c) * cellSpacing;
	float formHeight = (max_r - min_r + 1) * cellSize + (max_r - min_r) * cellSpacing;
	float startX = centerPosition.x - formWidth / 2.0f;
	float startY = centerPosition.y - formHeight / 2.0f;
	for (const auto& square : placedGridSquares)
	{
		float x = startX + (square.y - min_c) * (cellSize + cellSpacing);
		float y = startY + (square.x - min_r) * (cellSize + cellSpacing);
		glm::mat3 model = Translate2D(x, y) * Scale2D(cellSize, cellSize);
		RenderMesh2D(meshes["greyCubeInside"], shaders["VertexColor"], model);
	}
}

void Tema1::FrameEnd()
{
}

// Input Handlers
void Tema1::OnInputUpdate(float deltaTime, int mods)
{
	if (currentState == GameState::STATE_GAME && gameInstance)
	{
		float paddleSpeed = 500.0f;
		if (window->KeyHold(GLFW_KEY_LEFT)) {
			gameInstance->GetPaddle().pos.x -= paddleSpeed * deltaTime;
		}
		if (window->KeyHold(GLFW_KEY_RIGHT)) {
			gameInstance->GetPaddle().pos.x += paddleSpeed * deltaTime;
		}
		float paddleWidth = gameInstance->GetPaddle().width;
		if (gameInstance->GetPaddle().pos.x < paddleWidth / 2.0f) {
			gameInstance->GetPaddle().pos.x = paddleWidth / 2.0f;
		}
		if (gameInstance->GetPaddle().pos.x > logicSpace.x - paddleWidth / 2.0f) {
			gameInstance->GetPaddle().pos.x = logicSpace.x - paddleWidth / 2.0f;
		}
	}
}

void Tema1::OnKeyPress(int key, int mods)
{
	if (currentState == GameState::STATE_GAME && gameInstance)
	{
		gameInstance->OnKeyPress(key);
	}
}

void Tema1::OnKeyRelease(int key, int mods) {}

void Tema1::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY)
{
	if (currentState == GameState::STATE_MENU && isDragging)
	{
		mouseDragPos = ViewportToLogicCoords(mouseX, mouseY);
	}
}

void Tema1::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods)
{
	if (currentState == GameState::STATE_MENU)
	{
		if (IS_BIT_SET(button, 0) && !isDragging)
		{
			glm::vec2 logicCoords = ViewportToLogicCoords(mouseX, mouseY);
			float greyCubeSize = panelSquareSize * 0.6f;
			float greyCubeX = panelCorner.x + (panelSquareSize - greyCubeSize) / 2.0f;
			float greyCubeY = panelCorner.y + (panelSquareSize - greyCubeSize) / 2.0f;
			if (logicCoords.x >= greyCubeX && logicCoords.x <= (greyCubeX + greyCubeSize) &&
				logicCoords.y >= greyCubeY && logicCoords.y <= (greyCubeY + greyCubeSize))
			{
				isDragging = true;
				mouseDragPos = logicCoords;
				return;
			}
			if (constraintsMet)
			{
				float btnMinX = startButtonPos.x;
				float btnMaxX = startButtonPos.x + startButtonSize * 1.5f;
				float btnMinY = startButtonPos.y - startButtonSize;
				float btnMaxY = startButtonPos.y;
				if (logicCoords.x >= btnMinX && logicCoords.x <= btnMaxX &&
					logicCoords.y >= btnMinY && logicCoords.y <= btnMaxY)
				{
					std::cout << "Starting Breakout game!" << std::endl;
					if (gameInstance) delete gameInstance;
					gameInstance = new Tema1joc(placedGridSquares, 3, logicSpace, cellSize, cellSpacing);
					currentState = GameState::STATE_GAME;
					return;
				}
			}
		}
		else if (IS_BIT_SET(button, 1) && !isDragging)
		{
			glm::vec2 logicCoords = ViewportToLogicCoords(mouseX, mouseY);
			if (logicCoords.x >= rectCorner.x && logicCoords.x <= (rectCorner.x + rectWidth) &&
				logicCoords.y >= rectCorner.y && logicCoords.y <= (rectCorner.y + rectHeight))
			{
				int col = static_cast<int>((logicCoords.x - rectCorner.x) / (cellSize + cellSpacing));
				int row = static_cast<int>((logicCoords.y - rectCorner.y) / (cellSize + cellSpacing));
				float cellOffsetX = (logicCoords.x - rectCorner.x) - col * (cellSize + cellSpacing);
				float cellOffsetY = (logicCoords.y - rectCorner.y) - row * (cellSize + cellSpacing);
				if (col < gridCols && row < gridRows && cellOffsetX <= cellSize && cellOffsetY <= cellSize)
				{
					glm::ivec2 clickedCell = glm::ivec2(row, col);
					for (auto it = placedGridSquares.begin(); it != placedGridSquares.end(); ++it)
					{
						if (*it == clickedCell)
						{
							placedGridSquares.erase(it);
							if (lives < 10) lives++;
							ValidateConstraints();
							break;
						}
					}
				}
			}
		}
	}
}

void Tema1::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods)
{
	if (currentState == GameState::STATE_MENU && IS_BIT_SET(button, 0) && isDragging)
	{
		isDragging = false;
		glm::vec2 logicCoords = ViewportToLogicCoords(mouseX, mouseY);
		if (logicCoords.x >= rectCorner.x && logicCoords.x <= (rectCorner.x + rectWidth) &&
			logicCoords.y >= rectCorner.y && logicCoords.y <= (rectCorner.y + rectHeight))
		{
			int col = static_cast<int>((logicCoords.x - rectCorner.x) / (cellSize + cellSpacing));
			int row = static_cast<int>((logicCoords.y - rectCorner.y) / (cellSize + cellSpacing));
			float cellOffsetX = (logicCoords.x - rectCorner.x) - col * (cellSize + cellSpacing);
			float cellOffsetY = (logicCoords.y - rectCorner.y) - row * (cellSize + cellSpacing);
			if (col < gridCols && row < gridRows && cellOffsetX <= cellSize && cellOffsetY <= cellSize)
			{
				if (!isCellOccupied(row, col))
				{
					if (lives > 0) {
						placedGridSquares.push_back(glm::ivec2(row, col));
						lives--;
						ValidateConstraints();
					}
				}
			}
		}
	}
}


glm::vec2 Tema1::ViewportToLogicCoords(int mouseX, int mouseY)
{
	int invertedMouseY = resolution.y - mouseY;
	float viewX_coord = (float)mouseX - viewX;
	float viewY_coord = (float)invertedMouseY - viewY;
	float logicX = (viewX_coord / viewWidth) * logicSpace.x;
	float logicY = (viewY_coord / viewHeight) * logicSpace.y;
	return glm::vec2(logicX, logicY);
}

void Tema1::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY)
{
}

void Tema1::OnWindowResize(int width, int height)
{
	resolution.x = width;
	resolution.y = height;
	float logicAspect = logicSpace.x / logicSpace.y;
	float physicalAspect = (float)resolution.x / resolution.y;
	viewX = 0; viewY = 0;
	viewWidth = resolution.x; viewHeight = resolution.y;
	if (physicalAspect >= logicAspect) {
		viewWidth = (int)(viewHeight * logicAspect);
		viewX = (resolution.x - viewWidth) / 2;
	}
	else {
		viewHeight = (int)(viewWidth / logicAspect);
		viewY = (resolution.y - viewHeight) / 2;
	}
	glViewport(viewX, viewY, viewWidth, viewHeight);


	if (textRenderer) {
		delete textRenderer;
	}

	// Se creeaza un textRenderer nou si valid
	std::string selfDirForShaders = ".";
	textRenderer = new gfxc::TextRenderer(selfDirForShaders, width, height);

	// Se incarca fontul
	textRenderer->Load(PATH_JOIN("assets", "fonts", "HACK-bold.ttf"), 18);
}


// Functii Helper Meniu
bool Tema1::isCellOccupied(int r, int c)
{
	for (const auto& placedPos : placedGridSquares) {
		if (placedPos.x == r && placedPos.y == c) return true;
	}
	return false;
}
void Tema1::ValidateConstraints()
{
	int numBlocks = placedGridSquares.size();
	if (numBlocks == 0) {
		constraintsMet = false;
		return;
	}
	int min_r = placedGridSquares[0].x, max_r = placedGridSquares[0].x;
	int min_c = placedGridSquares[0].y, max_c = placedGridSquares[0].y;
	for (int i = 1; i < numBlocks; ++i) {
		if (placedGridSquares[i].x < min_r) min_r = placedGridSquares[i].x;
		if (placedGridSquares[i].x > max_r) max_r = placedGridSquares[i].x;
		if (placedGridSquares[i].y < min_c) min_c = placedGridSquares[i].y;
		if (placedGridSquares[i].y > max_c) max_c = placedGridSquares[i].y;
	}
	int height = max_r - min_r + 1;
	int width = max_c - min_c + 1;
	bool isSolidRectangle = (numBlocks == width * height);
	bool isWideEnough = (width >= height);
	constraintsMet = (isSolidRectangle && isWideEnough);
}
glm::mat3 Tema1::Translate2D(float tx, float ty) {
	return glm::transpose(glm::mat3(1, 0, tx, 0, 1, ty, 0, 0, 1));
}
glm::mat3 Tema1::Scale2D(float sx, float sy) {
	return glm::transpose(glm::mat3(sx, 0, 0, 0, sy, 0, 0, 0, 1));
}

// Functii de creare mesh-uri
Mesh* Tema1::CreateSquare(const std::string& name, glm::vec3 leftBottomCorner, float length, glm::vec3 color, bool fill)
{
	glm::vec3 corner = leftBottomCorner;
	std::vector<VertexFormat> vertices =
	{
		VertexFormat(corner, color),
		VertexFormat(corner + glm::vec3(length, 0, 0), color),
		VertexFormat(corner + glm::vec3(length, length, 0), color),
		VertexFormat(corner + glm::vec3(0, length, 0), color)
	};
	Mesh* square = new Mesh(name);
	std::vector<unsigned int> indices = { 0, 1, 2, 3 };
	if (!fill) {
		square->SetDrawMode(GL_LINE_LOOP);
	}
	else {
		indices.push_back(0);
		indices.push_back(2);
	}
	square->InitFromData(vertices, indices);
	return square;
}

Mesh* Tema1::CreateCircle(const std::string& name, glm::vec3 center, float radius, glm::vec3 color, bool fill, int numSegments)
{
	std::vector<VertexFormat> vertices;
	std::vector<unsigned int> indices;

	float M_PI_F = (float)M_PI;

	if (fill)
	{
		vertices.push_back(VertexFormat(center, color));
		for (int i = 0; i < numSegments; i++)
		{
			float angle = 2.0f * M_PI_F * i / numSegments;
			glm::vec3 pos(center.x + radius * cos(angle), center.y + radius * sin(angle), center.z);
			vertices.push_back(VertexFormat(pos, color));
		}
		for (int i = 1; i < numSegments; i++)
		{
			indices.push_back(0);
			indices.push_back(i);
			indices.push_back(i + 1);
		}
		indices.push_back(0);
		indices.push_back(numSegments);
		indices.push_back(1);

		Mesh* circle = new Mesh(name);
		circle->SetDrawMode(GL_TRIANGLES);
		circle->InitFromData(vertices, indices);
		return circle;
	}
	else
	{
		for (int i = 0; i < numSegments; i++)
		{
			float angle = 2.0f * M_PI_F * i / numSegments;
			glm::vec3 pos(center.x + radius * cos(angle), center.y + radius * sin(angle), center.z);
			vertices.push_back(VertexFormat(pos, color));
			indices.push_back(i);
		}
		Mesh* circle = new Mesh(name);
		circle->SetDrawMode(GL_LINE_LOOP);
		circle->InitFromData(vertices, indices);
		return circle;
	}
}