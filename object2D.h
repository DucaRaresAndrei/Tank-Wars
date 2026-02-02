#pragma once

#include <string>

#include "core/gpu/mesh.h"
#include "utils/glm_utils.h"


namespace object2D
{
    // Create square
    Mesh* CreateSquare(const std::string& name, glm::vec3 leftBottomCorner, float length, glm::vec3 color, bool fill = false);

    // Create trapezoid
    Mesh* CreateTrapezoid(const std::string& name, glm::vec3 leftBottomCorner, float topWidth, float bottomWidth, float height, glm::vec3 color, bool fill = false);

    // Create arc
    Mesh* CreateArc(const std::string& name, glm::vec3 center, float radius, float startAngle, float endAngle, glm::vec3 color, bool fill = false);

    // Create rectangle
    Mesh* CreateRectangle(const std::string& name, glm::vec3 leftBottomCorner, float width, float height, glm::vec3 color, bool fill = false);

    // Create triangle
    Mesh* CreateTriangle(const std::string& name, glm::vec3 corner1, glm::vec3 corner2, glm::vec3 corner3, glm::vec3 color, bool fill = false);

    // Create circle
    Mesh* CreateCircle(const std::string& name, glm::vec3 center, float radius, glm::vec3 color, bool fill = false);

    // Create terrain segment
    Mesh* CreateSegment(const std::string& name, float width, float height, float grassRatio, float lightSoilRatio, glm::vec3 grassColor, glm::vec3 lightSoilColor, glm::vec3 darkSoilColor);
    
    // Create Background
    Mesh* CreateBackgroundMesh(const std::string& name, glm::ivec2 resolution, glm::vec3 colorBottom, glm::vec3 colorMiddle, glm::vec3 colorTop);
}
