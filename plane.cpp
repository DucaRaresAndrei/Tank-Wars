#include "lab_m1/Tema1/tema1.h"
#include "lab_m1/Tema1/transform2D.h"
#include "lab_m1/Tema1/object2D.h"

namespace m1 {

void Tema1::InitializePlane()
{
    // Pozitiile initiale ale avioanelor
    plane1PosX = 100.0f;
    plane1PosY = (float)window->GetResolution().y * 1.4f;

    plane2PosX = 1000.0f;
    plane2PosY = (float)window->GetResolution().y * 1.5f;

    planeSpeed = 100.0f; // Viteza avioanelor

    {
        // Dimensiunile avionului
        float planeLength = 150.0f;
        float planeHeight = 20.0f;
        float wingWidth = 100.0f;
        float wingHeight = 20.0f;
        float tailWidth = 50.0f;
        float tailHeight = 15.0f;
        float cockpitRadius = 10.0f;

        glm::vec3 planePosition = glm::vec3(0, 0, 0);

        // Fuselajul (corpul principal al avionului)
        Mesh* fuselage = object2D::CreateRectangle("fuselage", planePosition, planeLength, planeHeight, glm::vec3(1, 1, 0), true);
        AddMeshToList(fuselage);

        // Aripa stanga
        glm::vec3 wingLeftCorner1 = planePosition + glm::vec3(planeLength * 0.3f, planeHeight, 0);
        glm::vec3 wingLeftCorner2 = planePosition + glm::vec3(planeLength * 0.3f + wingWidth, planeHeight, 0);
        glm::vec3 wingLeftCorner3 = planePosition + glm::vec3(planeLength * 0.3f, planeHeight + wingHeight, 0);
        Mesh* wingLeft = object2D::CreateTriangle("wingLeft", wingLeftCorner1, wingLeftCorner2, wingLeftCorner3, glm::vec3(1, 0, 0), true);
        AddMeshToList(wingLeft);

        // Aripa dreapta
        glm::vec3 wingRightCorner1 = planePosition + glm::vec3(planeLength * 0.3f, 0, 0);
        glm::vec3 wingRightCorner2 = planePosition + glm::vec3(planeLength * 0.3f + wingWidth, 0, 0);
        glm::vec3 wingRightCorner3 = planePosition + glm::vec3(planeLength * 0.3f, -wingHeight, 0);
        Mesh* wingRight = object2D::CreateTriangle("wingRight", wingRightCorner1, wingRightCorner2, wingRightCorner3, glm::vec3(0, 0, 1), true);
        AddMeshToList(wingRight);

        // Coada
        glm::vec3 tailCorner1 = planePosition + glm::vec3(0, 0, 0);
        glm::vec3 tailCorner2 = planePosition + glm::vec3(-wingWidth / 2.0f, planeHeight / 2.0f, 0);
        glm::vec3 taillCorner3 = planePosition + glm::vec3(0, planeHeight / 2.0f + wingHeight / 2.0f, 0);
        Mesh* tail = object2D::CreateTriangle("tail", tailCorner1, tailCorner2, taillCorner3, glm::vec3(1.0f, 1.0f, 1.0f), true);
        AddMeshToList(tail);

        // Cabina pilotului
        glm::vec3 cockpitCenter = planePosition + glm::vec3(planeLength, planeHeight / 2.0f, 0);
        Mesh* cockpit = object2D::CreateCircle("cockpit", cockpitCenter, cockpitRadius, glm::vec3(1.0f, 1.0f, 1.0f), true);
        AddMeshToList(cockpit);
    }
}

void Tema1::DrawAirplane(float posX, float posY)
{
    glm::mat3 modelMatrixPlane = glm::mat3(1.0f);
    modelMatrixPlane *= transform2D::Translate(posX, posY);

    RenderMesh2D(meshes["fuselage"], shaders["VertexColor"], modelMatrixPlane);
    RenderMesh2D(meshes["wingLeft"], shaders["VertexColor"], modelMatrixPlane);
    RenderMesh2D(meshes["wingRight"], shaders["VertexColor"], modelMatrixPlane);
    RenderMesh2D(meshes["tail"], shaders["VertexColor"], modelMatrixPlane);
    RenderMesh2D(meshes["cockpit"], shaders["VertexColor"], modelMatrixPlane);
}

void Tema1::UpdatePlane(float deltaTimeSeconds)
{
    // Pozitiile avioanelor
    plane1PosX += planeSpeed * deltaTimeSeconds;
    plane2PosX += planeSpeed * deltaTimeSeconds;

    // Limitele ferestrei
    float windowWidth = 2800.0f;
    float windowLeft = 100.0f;

    // Verificam daca avionul 1 a iesit din cadru si il resetam
    if (plane1PosX > windowWidth + 300.0f) {
        plane1PosX = windowLeft - 300.0f;
    }

    // Verificam daca avionul 2 a iesit din cadru si il resetam
    if (plane2PosX > windowWidth + 300.0f) {
        plane2PosX = windowLeft - 300.0f;
    }

    DrawAirplane(plane1PosX, plane1PosY);
    DrawAirplane(plane2PosX, plane2PosY);
}
}