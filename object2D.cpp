#include "object2D.h"

#include <vector>
#include <cmath>

#include "core/engine.h"
#include "utils/gl_utils.h"


Mesh* object2D::CreateSquare(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    float length,
    glm::vec3 color,
    bool fill)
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

Mesh* object2D::CreateTrapezoid(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    float topWidth,
    float bottomWidth,
    float height,
    glm::vec3 color,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;

    // Diferenta de latime pentru a centra trapezul
    float widthDiff = (bottomWidth - topWidth) / 2.0f;

    std::vector<VertexFormat> vertices;

    if (widthDiff > 0)
    {
        // Trapezul superior
        vertices =
        {
            VertexFormat(corner, color),                                                // Punctul de jos stanga
            VertexFormat(corner + glm::vec3(bottomWidth, 0, 0), color),                 // Punctul de jos dreapta
            VertexFormat(corner + glm::vec3(widthDiff, height, 0), color),              // Punctul de sus stanga
            VertexFormat(corner + glm::vec3(widthDiff + topWidth, height, 0), color)    // Punctul de sus dreapta
        };
    }
    else
    {
        // Trapezul inferior
        vertices =
        {
            VertexFormat(corner + glm::vec3(-widthDiff, 0, 0), color),                  // Punctul de jos stanga
            VertexFormat(corner + glm::vec3(-widthDiff + bottomWidth, 0, 0), color),    // Punctul de jos dreapta
            VertexFormat(corner + glm::vec3(0, height, 0), color),                      // Punctul de sus stanga
            VertexFormat(corner + glm::vec3(topWidth, height, 0), color)                // Punctul de sus dreapta
        };
    }

    Mesh* trapezoid = new Mesh(name);
    std::vector<unsigned int> indices = { 0, 1, 2, 1, 3, 2 };

    if (fill)
    {
        trapezoid->SetDrawMode(GL_TRIANGLES);
    }
    else
    {
        trapezoid->SetDrawMode(GL_LINE_LOOP);
    }

    trapezoid->InitFromData(vertices, indices);
    return trapezoid;
}

Mesh* object2D::CreateArc(
    const std::string& name,
    glm::vec3 center,
    float radius,
    float startAngle,
    float endAngle,
    glm::vec3 color,
    bool fill)
{
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    const int numSegments = 360;
    float angleStep = (endAngle - startAngle) / numSegments;

    // Vrem sa umplem arcul
    if (fill)
    {
        vertices.push_back(VertexFormat(center, color));
    }

    for (int i = 0; i <= numSegments; ++i)
    {
        float angle = startAngle + i * angleStep;
        float x = center.x + radius * cos(angle);
        float y = center.y + radius * sin(angle);

        vertices.push_back(VertexFormat(glm::vec3(x, y, 0), color));

        if (i > 0)
        {
            if (fill)
            {
                indices.push_back(0);
                indices.push_back(i);
                indices.push_back(i + 1);
            }
            else
            {
                indices.push_back(i);
                indices.push_back(i + 1);
            }
        }
    }

    Mesh* arc = new Mesh(name);
    if (fill)
    {
        arc->SetDrawMode(GL_TRIANGLES);
    }
    else
    {
        arc->SetDrawMode(GL_LINE_STRIP);
    }

    arc->InitFromData(vertices, indices);
    return arc;
}

Mesh* object2D::CreateRectangle(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    float width,
    float height,
    glm::vec3 color,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(width, 0, 0), color),
        VertexFormat(corner + glm::vec3(width, height, 0), color),
        VertexFormat(corner + glm::vec3(0, height, 0), color)
    };

    std::vector<unsigned int> indices = { 0, 1, 2, 3 };

    Mesh* rectangle = new Mesh(name);
    if (fill)
    {
        rectangle->SetDrawMode(GL_TRIANGLE_FAN);
    }
    else
    {
        rectangle->SetDrawMode(GL_LINE_LOOP);
    }

    rectangle->InitFromData(vertices, indices);
    return rectangle;
}

Mesh* object2D::CreateTriangle(
    const std::string& name,
    glm::vec3 corner1,
    glm::vec3 corner2,
    glm::vec3 corner3,
    glm::vec3 color,
    bool fill)
{
    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner1, color),
        VertexFormat(corner2, color),
        VertexFormat(corner3, color)
    };

    std::vector<unsigned int> indices = { 0, 1, 2 };

    Mesh* triangle = new Mesh(name);
    if (fill)
    {
        triangle->SetDrawMode(GL_TRIANGLES);
    }
    else
    {
        triangle->SetDrawMode(GL_LINE_LOOP);
    }

    triangle->InitFromData(vertices, indices);
    return triangle;
}

Mesh* object2D::CreateCircle(
    const std::string& name,
    glm::vec3 center,
    float radius,
    glm::vec3 color,
    bool fill)
{
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    const int numSegments = 100;
    float angleStep = 2.0f * M_PI / numSegments;

    for (int i = 0; i <= numSegments; ++i)
    {
        float angle = i * angleStep;
        float x = center.x + radius * cos(angle);
        float y = center.y + radius * sin(angle);

        vertices.push_back(VertexFormat(glm::vec3(x, y, 0), color));
        indices.push_back(i);
    }

    Mesh* circle = new Mesh(name);
    if (fill)
    {
        circle->SetDrawMode(GL_TRIANGLE_FAN);
    }
    else
    {
        circle->SetDrawMode(GL_LINE_LOOP);
    }

    circle->InitFromData(vertices, indices);
    return circle;
}

Mesh* object2D::CreateSegment(
    const std::string& name,
    float width,
    float height,
    float grassRatio,
    float lightSoilRatio,
    glm::vec3 grassColor,
    glm::vec3 lightSoilColor,
    glm::vec3 darkSoilColor)
{
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    // Calculam inaltimile pentru fiecare strat
    float grassHeight = height * grassRatio;
    float lightSoilHeight = height * lightSoilRatio;
    float darkSoilHeight = height - grassHeight - lightSoilHeight;

    glm::vec3 corner = glm::vec3(0, 0, 0);

    // Adaugam varfurile pentru fiecare strat
    // Strat inferior
    vertices.push_back(VertexFormat(corner, darkSoilColor));                                      // v0
    vertices.push_back(VertexFormat(corner + glm::vec3(width, 0, 0), darkSoilColor));             // v1
    vertices.push_back(VertexFormat(corner + glm::vec3(width, darkSoilHeight, 0), darkSoilColor));// v2
    vertices.push_back(VertexFormat(corner + glm::vec3(0, darkSoilHeight, 0), darkSoilColor));    // v3

    // Strat mijlociu
    vertices.push_back(VertexFormat(corner + glm::vec3(0, darkSoilHeight, 0), lightSoilColor));       // v4
    vertices.push_back(VertexFormat(corner + glm::vec3(width, darkSoilHeight, 0), lightSoilColor));   // v5
    vertices.push_back(VertexFormat(corner + glm::vec3(width, darkSoilHeight + lightSoilHeight, 0), lightSoilColor)); // v6
    vertices.push_back(VertexFormat(corner + glm::vec3(0, darkSoilHeight + lightSoilHeight, 0), lightSoilColor));     // v7

    // Strat superior
    vertices.push_back(VertexFormat(corner + glm::vec3(0, darkSoilHeight + lightSoilHeight, 0), grassColor));       // v8
    vertices.push_back(VertexFormat(corner + glm::vec3(width, darkSoilHeight + lightSoilHeight, 0), grassColor));   // v9
    vertices.push_back(VertexFormat(corner + glm::vec3(width, height, 0), grassColor));       // v10
    vertices.push_back(VertexFormat(corner + glm::vec3(0, height, 0), grassColor));           // v11

    // Indicii pentru fiecare strat
    // Strat inferior
    indices.push_back(0); indices.push_back(1); indices.push_back(2);
    indices.push_back(0); indices.push_back(2); indices.push_back(3);

    // Strat mijlociu
    indices.push_back(4); indices.push_back(5); indices.push_back(6);
    indices.push_back(4); indices.push_back(6); indices.push_back(7);

    // Strat superior
    indices.push_back(8); indices.push_back(9); indices.push_back(10);
    indices.push_back(8); indices.push_back(10); indices.push_back(11);

    Mesh* segment = new Mesh(name);
    segment->SetDrawMode(GL_TRIANGLES);
    segment->InitFromData(vertices, indices);

    return segment;
}

Mesh* object2D::CreateBackgroundMesh(
    const std::string& name,
    glm::ivec2 resolution,
    glm::vec3 colorBottom,
    glm::vec3 colorMiddle,
    glm::vec3 colorTop)
{
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    float x0 = 100.0f;                     // Limita stanga a camerei
    float x1 = 2800.0f;                    // Limita dreapta a camerei
    float y0 = 0.0f;                       // Baza ecranului
    float y1 = (float)resolution.y * 1.6f; // Varful ecranului

    float yMiddle = y1 / 2.0f;             // Mijlocul ecranului

    // Varfurile cu pozitii si culori
    // Varfurile de jos
    vertices.push_back(VertexFormat(glm::vec3(x0, y0, 0), colorBottom)); // v0
    vertices.push_back(VertexFormat(glm::vec3(x1, y0, 0), colorBottom)); // v1

    // Varfurile de mijloc
    vertices.push_back(VertexFormat(glm::vec3(x1, yMiddle, 0), colorMiddle)); // v2
    vertices.push_back(VertexFormat(glm::vec3(x0, yMiddle, 0), colorMiddle)); // v3

    // Varfurile de sus
    vertices.push_back(VertexFormat(glm::vec3(x1, y1, 0), colorTop)); // v4
    vertices.push_back(VertexFormat(glm::vec3(x0, y1, 0), colorTop)); // v5

    // Definim indicii pentru a crea doua triunghiuri pentru fiecare dreptunghi (quad)
    // Jos
    indices.push_back(0); indices.push_back(1); indices.push_back(2);
    indices.push_back(0); indices.push_back(2); indices.push_back(3);

    // Sus
    indices.push_back(3); indices.push_back(2); indices.push_back(4);
    indices.push_back(3); indices.push_back(4); indices.push_back(5);

    Mesh* background = new Mesh(name);
    background->SetDrawMode(GL_TRIANGLES);
    background->InitFromData(vertices, indices);

    return background;
}