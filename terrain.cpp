#include "lab_m1/Tema1/tema1.h"
#include "lab_m1/Tema1/transform2D.h"
#include "lab_m1/Tema1/object2D.h"
#include <iostream>

namespace m1 {

std::vector<float> Tema1::GenerateTerrain() {
    int numPoints = 2701;
    int intervalSkip = 100;

    std::vector<float> heightMap(numPoints);

    for (int i = 0; i < numPoints; ++i) {
        float x = i + intervalSkip;

        heightMap[i] = 266 * sin(0.001 * x) + 72 * sin(0.001 * x) + 56 * sin(0.005 * x) + 88 * sin(0.008 * x);

        heightMap[i] += 200;
    }

    return heightMap;
}

void Tema1::InitializeTerrain()
{
    // Culorile pentru straturi
    grassColor = glm::vec3(0.0f, 0.8f, 0.0f);
    lightSoilColor = glm::vec3(0.4f, 0.2f, 0.0f);
    darkSoilColor = glm::vec3(0.502f, 0.502f, 0.502f);

    grassRatio = 0.1f;     // 10% din inaltime
    lightSoilRatio = 0.3f; // 20% din inaltime

    float segmentWidth = 1.0f;
    float segmentHeight = 1.0f;

    Mesh* segment = object2D::CreateSegment("segment", segmentWidth, segmentHeight, grassRatio, lightSoilRatio, grassColor, lightSoilColor, darkSoilColor);
    AddMeshToList(segment);
}

void Tema1::drawTerrain() {
    float segmentWidth = 1.0f;

    for (size_t i = 0; i < heightMap.size() - 1; ++i) {
        size_t x_poz = i + 100;

        float x1 = x_poz * segmentWidth;
        float x2 = (x_poz + 1) * segmentWidth;
        float y1 = heightMap[i];
        float y2 = heightMap[i + 1];

        glm::mat3 modelMatrix = glm::mat3(1.0f);

        // Pasul 1: Translatie
        modelMatrix *= transform2D::Translate(x1, y1);

        // Pasul 2: Forfecare
        float shearFactorY = (y2 - y1) / segmentWidth;
        modelMatrix *= transform2D::Shear(0.0f, shearFactorY);

        // Pasul 3: Scalare
        float height = std::max(y1, y2);
        modelMatrix *= transform2D::Scale(segmentWidth, height);

        // Pasul 4: Translatie conform formulei de generare
        modelMatrix *= transform2D::Translate(0, -1);

        RenderMesh2D(meshes["segment"], shaders["VertexColor"], modelMatrix);
    }
}

bool Tema1::CheckCollisionWithTerrain(const glm::vec2& position)
{
    glm::mat3 modelMatrix = glm::mat3(1.0f);

    // Determinam indexul in heightMap corespunzator pozitiei proiectilului
    int indexA = static_cast<int>(-100 + position.x);
    int indexB = indexA + 1;

    // Verificam daca indicele este valid
    if (indexB >= heightMap.size()) {
        return false;
    }

    if (indexA < 0) {
        return true;
    }

    // Coordonatele punctelor A si B
    glm::vec2 A(indexA, heightMap[indexA]);
    glm::vec2 B(indexB, heightMap[indexB]);

    // Interpolam inaltimea terenului la pozitia proiectilului
    float t = (-100 + position.x - A.x) / (B.x - A.x);
    float posY = A.y + t * (B.y - A.y);

    float interpolatedHeight = posY;

    if (position.y <= interpolatedHeight) {
        return true; // Coliziune
    }

    return false; // Nu a colizionat
}

void Tema1::DeformTerrain(const glm::vec2& explosionCenter, float explosionRadius)
{
    int xOffset = 100;

    // Intervalul de indici afectati
    int startX = static_cast<int>(explosionCenter.x - explosionRadius) - xOffset;
    int endX = static_cast<int>(explosionCenter.x + explosionRadius) - xOffset;

    // Asiguram limitele
    startX = std::max(startX, 0);
    endX = std::min(endX, static_cast<int>(heightMap.size()) - 1);

    for (int i = startX; i <= endX; ++i) {
        float x = i + xOffset;

        // Distanta pe OX fata de centrul exploziei
        float dx = x - explosionCenter.x;

        if (std::abs(dx) <= explosionRadius) {
            // Scaderea inaltimii
            float dy = std::sqrt(explosionRadius * explosionRadius - dx * dx);

            // Noua inaltime
            float newHeight = explosionCenter.y - dy;

            if (heightMap[i] > newHeight) {
                heightMap[i] = newHeight;
            }

            // Inaltimea nu devine negativa
            heightMap[i] = std::max(heightMap[i], 10.0f);
        }
    }
}

void Tema1::SlideTerrain(float deltaTimeSeconds)
{
    bool adjustmentsMade = true;
    float epsilon = slideSpeed * deltaTimeSeconds;

    int maxIterations = 10;
    int iteration = 0;

    while (adjustmentsMade && iteration < maxIterations) {
        adjustmentsMade = false;
        iteration++;

        std::vector<float> heightAdjustments(heightMap.size(), 0.0f);

        for (size_t i = 1; i < heightMap.size() - 1; ++i) {
            // Calculam ajustarea fata de punctul din stanga
            float diffLeft = heightMap[i] - heightMap[i - 1];

            if (std::abs(diffLeft) > heightDifferenceThreshold) {
                float transfer = std::min(epsilon, (std::abs(diffLeft) - heightDifferenceThreshold) / 2.0f);

                if (diffLeft > 0) {
                    heightAdjustments[i] -= transfer;
                    heightAdjustments[i - 1] += transfer;
                } else {
                    heightAdjustments[i] += transfer;
                    heightAdjustments[i - 1] -= transfer;
                }
                adjustmentsMade = true;
            }

            // Calculam ajustarea fata de punctul din dreapta
            float diffRight = heightMap[i] - heightMap[i + 1];

            if (std::abs(diffRight) > heightDifferenceThreshold) {
                float transfer = std::min(epsilon, (std::abs(diffRight) - heightDifferenceThreshold) / 2.0f);

                if (diffRight > 0) {
                    heightAdjustments[i] -= transfer;
                    heightAdjustments[i + 1] += transfer;
                } else {
                    heightAdjustments[i] += transfer;
                    heightAdjustments[i + 1] -= transfer;
                }
                adjustmentsMade = true;
            }
        }

        // Aplicam ajustarile
        for (size_t i = 0; i < heightMap.size(); ++i) {
            heightMap[i] += heightAdjustments[i];
            heightMap[i] = std::max(heightMap[i], 10.0f);
        }
    }
}
}