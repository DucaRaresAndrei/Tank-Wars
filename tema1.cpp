#include "lab_m1/Tema1/tema1.h"
#include "lab_m1/Tema1/transform2D.h"
#include "lab_m1/Tema1/object2D.h"

#include <vector>
#include <iostream>
#include <cmath>

using namespace std;
using namespace m1;

Tema1::Tema1()
{
}

Tema1::~Tema1()
{
}

void Tema1::Init()
{
    resolution = window->GetResolution();
    auto camera = GetSceneCamera();
    camera->SetOrthographic(100, 2800, 0, (float)resolution.y * 1.6, 0.01f, 400);
    camera->SetPosition(glm::vec3(0, 0, 50));
    camera->SetRotation(glm::vec3(0, 0, 0));
    camera->Update();
    GetCameraInput()->SetActive(false);

    isPaused = false;

    heightMap = GenerateTerrain();

    InitializeTanks();
    InitializeTerrain();
    InitializePlane();

    {
        // Culorile pentru gradientul background-ului
        glm::vec3 colorBottom = glm::vec3(0.0f, 0.0f, 0.2f);
        glm::vec3 colorMiddle = glm::vec3(1.0f, 0.5f, 0.0f);
        glm::vec3 colorTop = glm::vec3(0.5f, 0.8f, 1.0f);

        Mesh* background = object2D::CreateBackgroundMesh("background", resolution, colorBottom, colorMiddle, colorTop);
        AddMeshToList(background);
    }
}

void Tema1::FrameStart()
{
    // Clears the color buffer (using the previously set color) and depth buffer
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glm::ivec2 resolution = window->GetResolution();
    // Sets the screen area where to draw
    glViewport(0, 0, resolution.x, resolution.y);
}

void Tema1::Update(float effectiveDeltaTime)
{
    float deltaTimeSeconds = isPaused ? 0.0f : effectiveDeltaTime;

    {
        // Actualizeaza pozitia tancurilor in functie de directia selectata
        if (tank1MovingRight && tank1IsAlive) {
            tank1PosX += tankSpeed * deltaTimeSeconds;
        }
        else if (tank1MovingLeft && tank1IsAlive) {
            tank1PosX -= tankSpeed * deltaTimeSeconds;
        }
        else if (!tank1IsAlive) {
            tank1PosX = 0;
        }

        if (tank2MovingRight && tank2IsAlive) {
            tank2PosX += tankSpeed * deltaTimeSeconds;
        }
        else if (tank2MovingLeft && tank2IsAlive) {
            tank2PosX -= tankSpeed * deltaTimeSeconds;
        }
        else if (!tank2IsAlive) {
            tank2PosX = 0;
        }
    }

    {
        // Actualizeaza unghiurile turelelor pentru tancul 1
        if (tank1TurretUp) {
            turretAngle1 += turretRotationSpeed * deltaTimeSeconds;
        }
        else if (tank1TurretDown) {
            turretAngle1 -= turretRotationSpeed * deltaTimeSeconds;
        }

        // Actualizeaza unghiurile turelelor pentru tancul 2
        if (tank2TurretUp) {
            turretAngle2 += turretRotationSpeed * deltaTimeSeconds;
        }
        else if (tank2TurretDown) {
            turretAngle2 -= turretRotationSpeed * deltaTimeSeconds;
        }
    }

    // Actualizeaza proiectilele
    UpdateProjectiles(deltaTimeSeconds);
    DrawProjectiles();

    // Actualizeaza exploziile
    UpdateExplosions(deltaTimeSeconds);
    DrawExplosions();

    // Aplicam alunecarea terenului
    SlideTerrain(deltaTimeSeconds);

    // Pune tankurile in scena
    if (tank1IsAlive == true) {
        drawTank(tank1PosX, "1");
    }

    if (tank2IsAlive == true) {
        drawTank(tank2PosX, "2");
    }

    UpdatePlane(deltaTimeSeconds);

    drawTerrain();

    CalculateHealthBar();

    CalculateTrajectory();

    // Randeaza fundalul
    RenderMesh2D(meshes["background"], shaders["VertexColor"], glm::mat3(1.0f));
}


void Tema1::FrameEnd()
{
}

void Tema1::OnInputUpdate(float deltaTime, int mods)
{
}

void Tema1::OnKeyPress(int key, int mods)
{
    if (key == GLFW_KEY_P) {
        isPaused = !isPaused;
        return;
    }
    if (isPaused) {
        return;
    }

    if (key == GLFW_KEY_A) {
        tank1MovingLeft = true;
    }
    else if (key == GLFW_KEY_D) {
        tank1MovingRight = true;
    }
    else if (key == GLFW_KEY_LEFT) {
        tank2MovingLeft = true;
    }
    else if (key == GLFW_KEY_RIGHT) {
        tank2MovingRight = true;
    }

    // Controlul turelei tancului 1
    if (key == GLFW_KEY_W) {
        tank1TurretUp = true;
    }
    else if (key == GLFW_KEY_S) {
        tank1TurretDown = true;
    }

    // Controlul turelei tancului 2
    if (key == GLFW_KEY_UP) {
        tank2TurretUp = true;
    }
    else if (key == GLFW_KEY_DOWN) {
        tank2TurretDown = true;
    }

    // Lansare proiectil tank 1
    if (key == GLFW_KEY_SPACE) {
        LaunchProjectile(1);
    }

    // Lansare proiectil tank 2
    if (key == GLFW_KEY_ENTER) {
        LaunchProjectile(2);
    }
}

void Tema1::OnKeyRelease(int key, int mods)
{
    if (key == GLFW_KEY_A) {
        tank1MovingLeft = false;
    }
    else if (key == GLFW_KEY_D) {
        tank1MovingRight = false;
    }
    else if (key == GLFW_KEY_LEFT) {
        tank2MovingLeft = false;
    }
    else if (key == GLFW_KEY_RIGHT) {
        tank2MovingRight = false;
    }

    // Controlul turelei tancului 1
    if (key == GLFW_KEY_W) {
        tank1TurretUp = false;
    }
    else if (key == GLFW_KEY_S) {
        tank1TurretDown = false;
    }

    // Controlul turelei tancului 2
    if (key == GLFW_KEY_UP) {
        tank2TurretUp = false;
    }
    else if (key == GLFW_KEY_DOWN) {
        tank2TurretDown = false;
    }
}

void Tema1::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY)
{
    // Add mouse move event
}

void Tema1::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods)
{
    // Add mouse button press event
}

void Tema1::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods)
{
    // Add mouse button release event
}

void Tema1::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY)
{
}

void Tema1::OnWindowResize(int width, int height)
{
}