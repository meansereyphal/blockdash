#include "raylib.h"
#include <random>
#include <vector>

typedef struct {
    Vector2 v1;
    Vector2 v2;
    Vector2 v3;
    int height;
    int base;
} Obstacle;


Obstacle generateObstacle() {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_int_distribution<> dis(0, 1);
    static std::uniform_int_distribution<> height(50, 75);
    static std::uniform_int_distribution<> base(50, 75);

    if (dis(gen) < 1) {
        Obstacle obs;
        int curbase = base(gen);
        int curheight = height(gen);
        obs.v2 = {1000.0f, 600.0f};
        obs.v3 = {1000.0f + static_cast<float>(curbase), 600.0f};
        obs.v1 = {1000.0f + static_cast<float>(curbase/2), 600.0f - static_cast<float>(curheight)};
        obs.height = curheight;
        obs.base = curbase;
        return obs;
    }
    return {{0,0},{0,0},{0,0},0,0};
}

bool collisionHandler(int& px, int& py, Obstacle obs) {
    Vector2 player = {static_cast<float>(px) + 25.0f,static_cast<float>(py) + 25.0f};
    Vector2 hurtbox = {obs.v2.x + static_cast<float>(obs.base/4), 600 - static_cast<float>(obs.height/2)};
    float size = static_cast<float>(obs.base/2);
    if ((player.x > hurtbox.x && player.x < hurtbox.x + size) && (player.y > hurtbox.y)) {
        return true;
    }
    return false;
}

void obshandler(int& px, int& py, Obstacle obs, Obstacle obslist[5], bool& cooldown, int& timer, bool& collide) {
    bool insert = false;
    if (timer == 0) {
        cooldown = false;
    } else {
        timer -= 1;
    }
    for (int i = 0; i < 5; i++) {
        if (obslist[i].height == 0 && !insert && obs.height != 0 && !cooldown) {
            obslist[i] = obs;
            insert = true;
            continue;
        }
        if (obslist[i].height != 0) {
            obslist[i].v3.x -= 10.0f;
            obslist[i].v2.x -= 10.0f;
            obslist[i].v1.x -= 10.0f;
            if(collisionHandler(px, py, obslist[i])) {
                collide = true;
            }
        }
        if (obslist[i].v2.x < 0.0f - (static_cast<float>(obslist[i].base))) {
            obslist[i] = {{0,0},{0,0},{0,0},0,0};
        }
    }
    if (!cooldown && generateObstacle().height == 0) {
        cooldown = true;
        timer = 60;
    }
}


int main() {
    InitWindow(1000, 800, "Block Dash");
    SetTargetFPS(60);
    int player[2] = { 50, 550 };
    bool isJumping = false;
    bool whileJumping = false;
    bool cooldown = true;
    int timer = 0;
    bool collide = false;
    bool togglehitbox = false;

    Obstacle obslist[5];
    for (int i = 0; i < sizeof(obslist)/sizeof(obslist[0]); i++) {
        obslist[i] = {{0,0},{0,0},{0,0},0, 0};
    }
    while(!WindowShouldClose()) {
        if (((IsMouseButtonDown(MOUSE_LEFT_BUTTON) || IsKeyPressed(KEY_SPACE)) && !isJumping && !whileJumping && !collide) || whileJumping) {
            whileJumping = true;
            player[1] -= 15;
            if (player[1] <= 300) {
                player[1] = 300;
                isJumping = true;
                whileJumping = false;
            }
        }
        if (IsKeyPressed(KEY_F5)) {
            togglehitbox = !togglehitbox;
        }
        if (collide && IsKeyPressed(KEY_SPACE)) {
            collide = false;
        }
        if (isJumping) {
            player[1] += 10;
            if (player[1] >= 550) {
                player[1] = 550;
                isJumping = false;
            }
        }

        if (!collide){
            obshandler(player[0], player[1], generateObstacle(),obslist, cooldown, timer, collide);
        } else {
            for (int i = 0; i < sizeof(obslist)/sizeof(obslist[0]); i++) {
                obslist[i] = {{0,0},{0,0},{0,0},0, 0};
            }
        }
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("Welcome to Block Dash!", 10, 10, 20, BLACK);
        DrawText("Click F5 to see hitbox", 10, 40, 20, BLACK);
        DrawRectangle(0, 600, 1000, 200, GRAY);
        for (int i = 0; i < sizeof(obslist)/sizeof(obslist[0]); i++) {
            if (obslist[i].height != 0) {
                DrawTriangle(obslist[i].v1,obslist[i].v2,obslist[i].v3, GRAY);
                if (togglehitbox) {
                    Vector2 hurtbox = {obslist[i].v2.x + static_cast<float>(obslist[i].base/4), 600 - static_cast<float>(obslist[i].height/2)};
                    DrawRectangle(hurtbox.x, hurtbox.y, obslist[i].base/2,obslist[i].height/2, RED);
                }
            }
        }
        if (collide) {
            DrawText("GAME OVER", 100, 300, 100, BLACK);
            DrawText("Press Space to restart", 300, 400, 50, BLACK);
        }
        DrawRectangle(player[0], player[1], 50, 50, DARKGRAY);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}