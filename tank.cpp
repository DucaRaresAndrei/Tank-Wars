#include "lab_m1/Tema1/tema1.h"
#include "lab_m1/Tema1/transform2D.h"
#include "lab_m1/Tema1/object2D.h"

namespace m1 {

void Tema1::InitializeTanks()
{
    tank1IsAlive = true;
    tank2IsAlive = true;

    tank1Health = 100.0f;
    tank2Health = 100.0f;
    tankCollisionRadius = 70.0f;

    tankSpeed = 300.0f;
    tank1PosX = 200.0f;
    tank2PosX = 2520.0f;

    tank1MovingLeft = tank1MovingRight = false;
    tank2MovingLeft = tank2MovingRight = false;

    turretAngle1 = 0.0f;
    turretAngle2 = 0.0f;

    turretRotationSpeed = 2.0f;

    tank1TurretUp = tank1TurretDown = false;
    tank2TurretUp = tank2TurretDown = false;

    projectileSpeed = 700.0f; // Viteza initiala a proiectilului
    gravity = glm::vec2(0.f, projectileSpeed); // Acceleratia gravitationala

    explosionRadius = 100.0f;

    heightDifferenceThreshold = 2.f; // Diferenta de inaltime acceptata
    slideSpeed = 100.f;

    {
        // creerea tancurilor
        topWidthUp = 150.0f;
        bottomWidthUp = 180.0f;
        heightUp = 40.0f;

        topWidthDown = 140.0f;
        bottomWidthDown = 110.0f;
        heightDown = 10.0f;

        float xUpperTrapezoid = (bottomWidthUp - topWidthDown) / 2;

        turretCenter = glm::vec3(bottomWidthUp / 2, heightUp + heightDown, 0);
        radius = 30;
        barrelCenter = glm::vec3(bottomWidthUp / 2 - 5, heightUp + heightDown + radius - 10, 0);

        baseCenter = glm::vec3(bottomWidthUp / 2, 0, 0);

        tankCenter1 = glm::vec3(90, 40, 0);
        tankCenter2 = glm::vec3(90, 40, 0);

        barrelWidth = 10;
        barrelHeight = 70;

        // Teava tunului
        Mesh* barrel = object2D::CreateRectangle("barrel", barrelCenter, barrelWidth, barrelHeight, glm::vec3(0, 0, 0), true);
        AddMeshToList(barrel);

        {// culorile primului tank
            // Turela
            Mesh* turretArc1 = object2D::CreateArc("turretArc1", turretCenter, radius, 0, 180, glm::vec3(0.211f, 0.439f, 0.262f), true);
            AddMeshToList(turretArc1);

            // Trapezul de jos
            Mesh* lowerTrapezoid1 = object2D::CreateTrapezoid("lowerTrapezoid1", glm::vec3(xUpperTrapezoid, 0, 0), topWidthDown, bottomWidthDown, heightDown, glm::vec3(0.f, 0.2f, 0.f), true);
            AddMeshToList(lowerTrapezoid1);

            // Trapezul de sus
            Mesh* upperTrapezoid1 = object2D::CreateTrapezoid("upperTrapezoid1", glm::vec3(0, heightDown, 0), topWidthUp, bottomWidthUp, heightUp, glm::vec3(0.211f, 0.439f, 0.262f), true);
            AddMeshToList(upperTrapezoid1);
        }

        {// culorile celui de-al 2-lea tank
            // Turela
            Mesh* turretArc2 = object2D::CreateArc("turretArc2", turretCenter, radius, 0, 180, glm::vec3(0.18f, 0.027f, 0.803f), true);
            AddMeshToList(turretArc2);

            // Trapezul de jos
            Mesh* lowerTrapezoid2 = object2D::CreateTrapezoid("lowerTrapezoid2", glm::vec3(xUpperTrapezoid, 0, 0), topWidthDown, bottomWidthDown, heightDown, glm::vec3(0.f, 0.f, 0.4f), true);
            AddMeshToList(lowerTrapezoid2);

            // Trapezul de sus
            Mesh* upperTrapezoid2 = object2D::CreateTrapezoid("upperTrapezoid2", glm::vec3(0, heightDown, 0), topWidthUp, bottomWidthUp, heightUp, glm::vec3(0.18f, 0.027f, 0.803f), true);
            AddMeshToList(upperTrapezoid2);
        }
    }

    {
        // Proiectil
        Mesh* projectileMesh = object2D::CreateCircle("projectile", glm::vec3(0, 0, 0), 10.0f, glm::vec3(0, 0, 0), true);
        AddMeshToList(projectileMesh);
    }

    {
        // Traiectorie
        Mesh* lineMesh = object2D::CreateRectangle("lineMesh", glm::vec3(0, 0, 0), 1, 2, glm::vec3(1, 1, 1), true);
        AddMeshToList(lineMesh);
    }

    {
        // HealthBar
        healthBarHeight = heightDown + heightUp + radius + barrelHeight + 10;

        Mesh* healthBarFrame = object2D::CreateRectangle("healthBarFrame", glm::vec3(40, healthBarHeight, 0), 100, 10, glm::vec3(1, 1, 1), false);
        AddMeshToList(healthBarFrame);

        Mesh* healthBarFill = object2D::CreateRectangle("healthBarFill", glm::vec3(40, healthBarHeight, 0), 100, 10, glm::vec3(0, 1, 0), true);
        AddMeshToList(healthBarFill);
    }

    {
        // Explozia de la proiectil
        Mesh* explosionMesh = object2D::CreateCircle("explosion", glm::vec3(0, 0, 0), 1.0f, glm::vec3(1, 0, 0), true);
        AddMeshToList(explosionMesh);
    }
}

void Tema1::GetTankPositionAndAngle(float tankPosX, float& tankPosY, float& tankAngle)
{
    // Punctele intre care se afla tancul
    int indexA = static_cast<int>(tankPosX);
    int indexB = indexA + 1;

    // Verificam daca indicele este valid
    if (indexB >= heightMap.size()) {
        return;
    }

    // Punctele A si B
    glm::vec2 A(indexA, heightMap[indexA]);
    glm::vec2 B(indexB, heightMap[indexB]);

    // Interpolam pentru a obtine coordonata Y a tancului
    float t = (tankPosX - A.x) / (B.x - A.x);
    tankPosY = A.y + t * (B.y - A.y);

    // Unghiul de rotatie fata de panta
    tankAngle = atan2(B.y - A.y, B.x - A.x);
}

void Tema1::drawTank(float posX, const std::string& tankPrefix)
{
    glm::mat3 modelMatrix = glm::mat3(1.0f);

    float posY, angle;
    GetTankPositionAndAngle(posX, posY, angle);

    // Translatare la pozitia tancului
    modelMatrix *= transform2D::Translate(posX, posY);

    // Rotirea tancurilor fata de panta terenului pe care se afla
    modelMatrix *= transform2D::Translate(baseCenter.x, baseCenter.y);
    modelMatrix *= transform2D::Rotate(angle);
    modelMatrix *= transform2D::Translate(-baseCenter.x, -baseCenter.y - 10);

    RenderMesh2D(meshes["lowerTrapezoid" + tankPrefix], shaders["VertexColor"], modelMatrix);
    RenderMesh2D(meshes["upperTrapezoid" + tankPrefix], shaders["VertexColor"], modelMatrix);
    RenderMesh2D(meshes["turretArc" + tankPrefix], shaders["VertexColor"], modelMatrix);

    // Teava tunului
    glm::mat3 barrelMatrix = modelMatrix;

    // Selectam unghiul turelei corespunzator tancului
    float turretAngle = (tankPrefix == "1") ? turretAngle1 : turretAngle2;

    // Aplicam rotatia turelei
    barrelMatrix *= transform2D::Translate(barrelCenter.x + 5, barrelCenter.y);
    barrelMatrix *= transform2D::Rotate(-angle);
    barrelMatrix *= transform2D::Rotate(turretAngle);
    barrelMatrix *= transform2D::Translate(-barrelCenter.x - 5, -barrelCenter.y);

    RenderMesh2D(meshes["barrel"], shaders["VertexColor"], barrelMatrix);
}

void Tema1::GetTankTurretInfo(float tankPosX, float turretAngle, glm::vec2& outPosition, glm::vec2& outVelocity)
{
    glm::mat3 tankMatrix = glm::mat3(1.0f);

    // Punctele intre care se afla tancul
    int indexA = static_cast<int>(tankPosX);
    int indexB = indexA + 1;

    // Verificam daca indicele este valid
    if (indexB >= heightMap.size() + 100) {
        return;
    }

    // Punctele A si B
    glm::vec2 A(indexA, heightMap[indexA]);
    glm::vec2 B(indexB, heightMap[indexB]);

    // Interpolam pentru a obtine coordonata Y a tancului
    float t = (tankPosX - A.x) / (B.x - A.x);
    float tankPosY = A.y + t * (B.y - A.y);

    // Unghiul de rotatie fata de panta
    float angle = atan2(B.y - A.y, B.x - A.x);

    // Translatare la pozitia tancului
    tankMatrix *= transform2D::Translate(tankPosX, tankPosY);

    // Rotim tancul fata de panta terenului
    tankMatrix *= transform2D::Translate(baseCenter.x, baseCenter.y);
    tankMatrix *= transform2D::Rotate(angle);
    tankMatrix *= transform2D::Translate(-baseCenter.x, -baseCenter.y - 10);

    // Teava tunului
    glm::mat3 barrelMatrix = glm::mat3(1.0f);
    barrelMatrix *= tankMatrix;

    // Aplicam rotatia turelei
    barrelMatrix *= transform2D::Translate(barrelCenter.x + 5, barrelCenter.y);
    barrelMatrix *= transform2D::Rotate(-angle);
    barrelMatrix *= transform2D::Rotate(turretAngle);
    barrelMatrix *= transform2D::Translate(-barrelCenter.x - 5, -barrelCenter.y);

    // Pozitia varfului teavii tunului
    glm::vec3 barrelTipLocal = glm::vec3(barrelCenter.x, barrelCenter.y + barrelHeight, 1.0f);
    glm::vec3 projectileStartPos = barrelMatrix * barrelTipLocal;

    // Pozitia proiectilului
    outPosition = glm::vec2(projectileStartPos.x, projectileStartPos.y);

    float totalAngle = turretAngle + M_PI / 2;

    // Viteza initiala in directia unghiului turelei
    outVelocity = glm::vec2(cos(totalAngle), sin(totalAngle)) * projectileSpeed;
}

std::vector<glm::vec2> Tema1::CalculateProjectileTrajectory(float x0, float y0, float angle, float initialSpeed, float gravity, float deltaTime, float maxTime)
{
    std::vector<glm::vec2> points;

    float vx = initialSpeed * cos(angle);
    float vy = initialSpeed * sin(angle);

    // Timpul initial
    float time = 0.0f; 

    while (time < maxTime) {
        float x = x0 + vx * time;
        float y = y0 + vy * time - 0.5f * std::abs(gravity) * time * time;

        glm::vec2 currentPosition = glm::vec2(x, y);

        // Verificam coliziunea cu terenul
        if (CheckCollisionWithTerrain(currentPosition)) {
            // Oprim traiectoria
            points.push_back(currentPosition);
            break;
        }

        points.push_back(currentPosition);

        time += deltaTime;
    }

    return points;
}

void Tema1::DrawLines(const glm::vec2& start, const glm::vec2& end)
{
    glm::vec2 direction = end - start;
    float length = glm::length(direction);

    if (length == 0) {
        return;
    }

    // Unghiul de rotatie in functie de directie
    float angle = atan2(direction.y, direction.x);

    glm::mat3 modelMatrix = glm::mat3(1.0f);
    modelMatrix *= transform2D::Translate(start.x, start.y);
    modelMatrix *= transform2D::Rotate(angle);
    modelMatrix *= transform2D::Scale(length, 1.0f);

    RenderMesh2D(meshes["lineMesh"], shaders["VertexColor"], modelMatrix);
}

void Tema1::DrawTrajectory(const std::vector<glm::vec2>& points)
{
    for (size_t i = 0; i < points.size() - 1; ++i) {
        // Linie intre punctele consecutive
        glm::vec2 A = points[i];
        glm::vec2 B = points[i + 1];

        DrawLines(A, B);
    }
}

void Tema1::CalculateTrajectory()
{
    // Calculam traiectoria pentru tancul 1
    if (tank1IsAlive == true) {
        float angle = turretAngle1 + M_PI / 2.0f;
        glm::vec2 initialPos = glm::vec2(tank1PosX, 0.0f);

        // Obtinem pozitia si unghiul turelei tancului 1
        glm::vec2 projectilePos;
        glm::vec2 projectileVel;
        GetTankTurretInfo(tank1PosX, turretAngle1, projectilePos, projectileVel);

        // Calculam traiectoria
        std::vector<glm::vec2> trajectoryPoints = CalculateProjectileTrajectory(
            projectilePos.x,
            projectilePos.y,
            angle,
            projectileSpeed,
            gravity.y,
            0.1f,  // deltaTime
            5.0f   // maxTime
        );

        DrawTrajectory(trajectoryPoints);
    }

    // Calculam traiectoria pentru tancul 2
    if (tank2IsAlive == true) {
        float angle = turretAngle2 + M_PI / 2.0f;
        glm::vec2 initialPos = glm::vec2(tank2PosX, 0.0f);

        // Obtinem pozitia si unghiul turelei tancului 2
        glm::vec2 projectilePos;
        glm::vec2 projectileVel;
        GetTankTurretInfo(tank2PosX, turretAngle2, projectilePos, projectileVel);

        // Calculam traiectoria
        std::vector<glm::vec2> trajectoryPoints = CalculateProjectileTrajectory(
            projectilePos.x,
            projectilePos.y,
            angle,
            projectileSpeed,
            gravity.y,
            0.1f,  // deltaTime
            5.0f   // maxTime
        );

        DrawTrajectory(trajectoryPoints);
    }
}

void Tema1::LaunchProjectile(int tankNumber)
{
    Projectile projectile;
    projectile.radius = 10.0f;
    projectile.active = true;

    // Setam pozitia initiala si viteza in functie de tanc
    if (tankNumber == 1) {
        projectile.tankID = 1;
        GetTankTurretInfo(tank1PosX, turretAngle1, projectile.position, projectile.velocity);
    } else if (tankNumber == 2) {
        projectile.tankID = 2;
        GetTankTurretInfo(tank2PosX, turretAngle2, projectile.position, projectile.velocity);
    }

    projectiles.push_back(projectile);
}

void Tema1::UpdateProjectiles(float deltaTimeSeconds)
{
    for (auto& projectile : projectiles) {
        if (!projectile.active) {
            continue;
        }

        // Actualizeaza pozitia proiectilului
        projectile.position += projectile.velocity * deltaTimeSeconds;

        // Actualizeaza viteza proiectilului
        projectile.velocity -= gravity * deltaTimeSeconds;

        // Verifica limitele ecranului
        if (projectile.position.x < 100 || projectile.position.x > 2800 || projectile.position.y < 0) {
            projectile.active = false;
        }

        // Verifica coliziunea cu terenul
        if (projectile.position.x - 100 < heightMap.size() && CheckCollisionWithTerrain(projectile.position)) {
            projectile.active = false;

            // Cream o explozie
            Explosion explosion{};
            explosion.position = projectile.position;
            explosion.currentRadius = 0.0f;
            explosion.maxRadius = 50;
            explosion.duration = 0.5f;
            explosion.elapsedTime = 0.0f;
            explosion.active = true;
            explosions.push_back(explosion);

            // Deformam terenul la pozitia coliziunii
            DeformTerrain(projectile.position, explosionRadius);
        }

        // Verificam coliziunea cu tancul 1
        if (projectile.tankID != 1) {
            float tank1PosY, tank1Angle;
            GetTankPositionAndAngle(tank1PosX + baseCenter.x, tank1PosY, tank1Angle);

            glm::vec2 tank1Center = glm::vec2(tank1PosX + tankCenter1.x, tank1PosY + tankCenter1.y);

            // Distanta intre proiectil si tanc
            glm::vec2 delta = projectile.position - tank1Center;
            float distance = glm::length(delta);

            if (distance <= projectile.radius + tankCollisionRadius) {
                // Coliziune cu tancul 1
                projectile.active = false;
                tank1Health -= 10.0f;
                if (tank1Health < 0) {
                    tank1Health = 0;
                    tank1IsAlive = false;
                }

                // Cream o explozie
                Explosion explosion{};
                explosion.position = projectile.position;
                explosion.currentRadius = 0.0f;
                explosion.maxRadius = 50.0f;
                explosion.duration = 0.5f;
                explosion.elapsedTime = 0.0f;
                explosion.active = true;
                explosions.push_back(explosion);
            }
        }

        // Verificam coliziunea cu tancul 2
        if (projectile.tankID != 2) {
            float tank2PosY, tank2Angle;
            GetTankPositionAndAngle(tank2PosX + baseCenter.x, tank2PosY, tank2Angle);

            glm::vec2 tank2Center = glm::vec2(tank2PosX + tankCenter2.x, tank2PosY + tankCenter2.y);

            glm::vec2 delta = projectile.position - tank2Center;
            float distance = glm::length(delta);

            if (distance <= projectile.radius + tankCollisionRadius) {
                // Coliziune cu tancul 2
                projectile.active = false;
                tank2Health -= 10.0f;
                if (tank2Health < 0) {
                    tank2Health = 0;
                    tank2IsAlive = false;
                }

                // Cream o explozie
                Explosion explosion{};
                explosion.position = projectile.position;
                explosion.currentRadius = 0.0f;
                explosion.maxRadius = 50.0f;
                explosion.duration = 0.5f;
                explosion.elapsedTime = 0.0f;
                explosion.active = true;
                explosions.push_back(explosion);
            }
        }

        // Stergem proiectilele inactive
        projectiles.erase(std::remove_if(projectiles.begin(), projectiles.end(),
            [](const Projectile& p) { return !p.active; }), projectiles.end());
    }
}

void Tema1::DrawProjectiles()
{
    for (auto& projectile : projectiles) {
        if (!projectile.active) {
            continue;
        }

        if ((projectile.tankID == 1 && tank1IsAlive == true) || (projectile.tankID == 2 && tank2IsAlive == true)) {
            glm::mat3 modelMatrix = glm::mat3(1.0f);
            modelMatrix *= transform2D::Translate(projectile.position.x, projectile.position.y);

            RenderMesh2D(meshes["projectile"], shaders["VertexColor"], modelMatrix);
        }
    }
}

void Tema1::DrawHealthBar(float tankPosX, float tankPosY, float healthPercentage, const glm::vec3& color)
{
    // Lungimea actuala a barei in functie de procentul de viata
    float currentBarWidth = healthPercentage / 100.0f;

    // Bara completa
    glm::mat3 modelMatrixFrame = glm::mat3(1.0f);
    modelMatrixFrame *= transform2D::Translate(tankPosX, tankPosY);
    modelMatrixFrame *= transform2D::Scale(1, 1);
    RenderMesh2D(meshes["healthBarFrame"], shaders["VertexColor"], modelMatrixFrame);

    // Bara pentru viata curenta
    glm::mat3 modelMatrixFill = glm::mat3(1.0f);

    modelMatrixFill *= transform2D::Translate(tankPosX, tankPosY);
    modelMatrixFill *= transform2D::Translate(40, healthBarHeight);
    modelMatrixFill *= transform2D::Scale(currentBarWidth, 1);
    modelMatrixFill *= transform2D::Translate(-40, -healthBarHeight);
    RenderMesh2D(meshes["healthBarFill"], shaders["VertexColor"], modelMatrixFill);
}

void Tema1::CalculateHealthBar()
{
    if (tank1IsAlive == true) {
        // Obtinem pozitia si unghiul tancului 1
        float tank1PosY, tank1Angle;
        GetTankPositionAndAngle(tank1PosX, tank1PosY, tank1Angle);

        DrawHealthBar(tank1PosX, tank1PosY, tank1Health, glm::vec3(0, 1, 0));
    }

    if (tank2IsAlive == true) {
        // Obtinem pozitia si unghiul tancului 2
        float tank2PosY, tank2Angle;
        GetTankPositionAndAngle(tank2PosX, tank2PosY, tank2Angle);

        DrawHealthBar(tank2PosX, tank2PosY, tank2Health, glm::vec3(1, 0, 0));
    }
}

void Tema1::UpdateExplosions(float deltaTimeSeconds)
{
    for (auto& explosion : explosions) {
        if (!explosion.active) {
            continue;
        }

        // Timpul scurs
        explosion.elapsedTime += deltaTimeSeconds;

        explosion.currentRadius = (explosion.elapsedTime / explosion.duration) * explosion.maxRadius;

        if (explosion.elapsedTime >= explosion.duration) {
            explosion.active = false;
        }
    }

    // Stergem exploziile inactive
    explosions.erase(std::remove_if(explosions.begin(), explosions.end(),
        [](const Explosion& e) { return !e.active; }), explosions.end());
}

void Tema1::DrawExplosions()
{
    for (const auto& explosion : explosions)
    {
        if (!explosion.active) {
            continue;
        }

        glm::mat3 modelMatrix = glm::mat3(1.0f);
        modelMatrix *= transform2D::Translate(explosion.position.x, explosion.position.y);
        modelMatrix *= transform2D::Scale(explosion.currentRadius, explosion.currentRadius);

        RenderMesh2D(meshes["explosion"], shaders["VertexColor"], modelMatrix);
    }
}

}