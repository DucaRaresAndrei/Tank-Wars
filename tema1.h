#pragma once

#include <vector>
#include "components/simple_scene.h"

#define MOVE_RATIO			(.25f)
#define LIMIT				(.42f)//pentru dreapta
#define SQUARE_SIDE			(100.f)
#define SQUARES_DISTANCE	(100.f)
#define SCALE_FACTOR_X		(1.5f)
#define SCALE_FACTOR_Y		(2.f)

namespace m1
{
    struct Projectile {
        glm::vec2 position;
        glm::vec2 velocity;
        float radius;
        bool active;
        int tankID; // ID-ul tancului care a tras proiectilul
    };

    struct Explosion
    {
        glm::vec2 position;
        float currentRadius;
        float maxRadius;
        float duration;       // Durata totala a exploziei
        float elapsedTime;    // Timpul scurs de la inceputul exploziei
        bool active;
    };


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

        void OnInputUpdate(float deltaTime, int mods) override;
        void OnKeyPress(int key, int mods) override;
        void OnKeyRelease(int key, int mods) override;
        void OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) override;
        void OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY) override;
        void OnWindowResize(int width, int height) override;

        std::vector<float> GenerateTerrain();
        void InitializeTerrain();
        void InitializeTanks();
        void InitializePlane();

        void drawTerrain();
        bool CheckCollisionWithTerrain(const glm::vec2& position);
        void DeformTerrain(const glm::vec2& explosionCenter, float explosionRadius);
        void SlideTerrain(float deltaTimeSeconds);

        void GetTankPositionAndAngle(float tankPosX, float& tankPosY, float& tankAngle);
        void drawTank(float posX, const std::string& tankPrefix);
        void GetTankTurretInfo(float tankPosX, float turretAngle, glm::vec2& outPosition, glm::vec2& outVelocity);
        std::vector<glm::vec2> CalculateProjectileTrajectory(float x0, float y0, float angle, float initialSpeed, float gravity, float deltaTime, float maxTime);
        void DrawLines(const glm::vec2& start, const glm::vec2& end);
        void DrawTrajectory(const std::vector<glm::vec2>& points);
        void CalculateTrajectory();
        void LaunchProjectile(int tankNumber);
        void UpdateProjectiles(float deltaTimeSeconds);
        void DrawProjectiles();
        void DrawHealthBar(float tankPosX, float tankPosY, float healthPercentage, const glm::vec3& color);
        void CalculateHealthBar();
        void UpdateExplosions(float deltaTimeSeconds);
        void DrawExplosions();

        void DrawAirplane(float posX, float posY);
        void UpdatePlane(float deltaTimeSeconds);

    protected:
        glm::ivec2 resolution;
        std::vector<float> heightMap;

        glm::vec3 grassColor;
        glm::vec3 lightSoilColor;
        glm::vec3 darkSoilColor;
        float grassRatio;
        float lightSoilRatio;

        bool tank1IsAlive;
        bool tank2IsAlive;

        float tank1Health;
        float tank2Health;
        float tankCollisionRadius;

        float tankSpeed;
        float tank1PosX;
        float tank2PosX;

        bool tank1MovingLeft;
        bool tank2MovingLeft;
        bool tank1MovingRight;
        bool tank2MovingRight;

        float turretAngle1;
        float turretAngle2;

        float turretRotationSpeed;

        bool tank1TurretUp;
        bool tank1TurretDown;
        bool tank2TurretUp;
        bool tank2TurretDown;

        float projectileSpeed;
        glm::vec2 gravity;
        std::vector<Projectile> projectiles;

        float explosionRadius;
        std::vector<Explosion> explosions;

        float heightDifferenceThreshold;
        float slideSpeed;

        float topWidthUp;
        float bottomWidthUp;
        float heightUp;
        float topWidthDown;
        float bottomWidthDown;
        float heightDown;

        float radius;
        glm::vec3 baseCenter;
        glm::vec3 turretCenter;
        glm::vec3 barrelCenter;
        glm::vec3 tankCenter1;
        glm::vec3 tankCenter2;

        float barrelWidth;
        float barrelHeight;

        float healthBarHeight;

        float plane1PosX;
        float plane1PosY;
        float plane2PosX;
        float plane2PosY;
        float planeSpeed;

        bool isPaused;
    };
}   // namespace m1
