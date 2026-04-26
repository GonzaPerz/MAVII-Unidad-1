#include "raylib.h"
#include <box2d.h>
#include <vector>

struct PhysicsBox {
    b2Body* body;
    float width;
    float height;
    Color color;
};

int main(void) {
    const int screenWidth = 1000;
    const int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "MAVI II - Unidad 1");
    SetTargetFPS(60);

    b2Vec2 gravity(0.0f, 9.8f);
    b2World world(gravity);

    b2BodyDef groundDef;
    groundDef.position.Set(screenWidth / 2.0f, screenHeight - 20.0f);
    b2Body* groundBody = world.CreateBody(&groundDef);
    b2PolygonShape groundShape;
    groundShape.SetAsBox(screenWidth / 2.0f, 20.0f);
    groundBody->CreateFixture(&groundShape, 0.0f);

    std::vector<PhysicsBox> boxes;
    
    float currentRotation = 0.0f;

    while (!WindowShouldClose()) {

        if (IsKeyDown(KEY_LEFT)) currentRotation -= 2.0f;
        if (IsKeyDown(KEY_RIGHT)) currentRotation += 2.0f;

        if (IsKeyPressed(KEY_SPACE)) {
            b2BodyDef boxDef;
            boxDef.type = b2_dynamicBody;
            boxDef.position.Set(screenWidth / 2.0f, 50.0f);
            
            boxDef.angle = currentRotation * DEG2RAD; 

            b2Body* newBoxBody = world.CreateBody(&boxDef);

            b2PolygonShape boxShape;
            boxShape.SetAsBox(25.0f, 25.0f);

            b2FixtureDef boxFixture;
            boxFixture.shape = &boxShape;
            boxFixture.density = 1.0f;   
            boxFixture.friction = 0.3f;  
            boxFixture.restitution = 0.4f;

            newBoxBody->CreateFixture(&boxFixture);

            boxes.push_back({ newBoxBody, 50.0f, 50.0f, SKYBLUE });
        }

        world.Step(1.0f / 60.0f, 8, 3);

        BeginDrawing();
        ClearBackground(DARKGRAY);

        for (const auto& box : boxes) {
            b2Vec2 pos = box.body->GetPosition(); 
            float angle = box.body->GetAngle() * RAD2DEG; 

            Rectangle rect = { pos.x, pos.y, box.width, box.height };
            Vector2 origin = { box.width / 2.0f, box.height / 2.0f };
            
            DrawRectanglePro(rect, origin, angle, box.color);
        }

        DrawRectangle(0, screenHeight - 40, screenWidth, 40, GREEN);

        DrawText("ESPACIO: Crear Caja | FLECHAS: Rotar", 10, 10, 20, RAYWHITE);
        DrawText(TextFormat("Angulo proxima caja: %.2f", currentRotation), 10, 40, 20, YELLOW);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}