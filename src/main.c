/*
 * Copyright 2026 kujo-ren
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "raylib.h"
#include <math.h>

int main(void) {
    const int screenwidt = 1280;
    const int screenHeight = 720;
    
    SetConfigFlags(FLAG_WINDOW_HIGHDPI);
    InitWindow(screenwidt, screenHeight, "FPS - sample");

    Camera3D camera = { 0 };

    camera.position = (Vector3) { 0.0f, 2.0f, 5.0f };
    camera.target = (Vector3) { 0.0f, 2.0f, 0.0f };
    camera.up = (Vector3) { 0.0f, 1.0f, 0.0f };
    camera.fovy = 70.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    DisableCursor();

    float yaw = 0.0f;
    float pitch = 0.0f;

    float sensitivity = 0.003f;

    bool invertX = false;
    bool invertY = false;
    
    float moveSpeed = 5.0f;

    SetTargetFPS(60);

    while (!WindowShouldClose()){
        float deltaTime = GetFrameTime();

        if (IsKeyPressed(KEY_X))
            invertX = !invertX;
        if (IsKeyPressed(KEY_Y))
            invertX = !invertY;
        
        //マウスをロックする
        Vector2 mouseDelta = GetMouseDelta();

        float directionX = invertX ? -1.0f : 1.0f;
        float directionY = invertY ? -1.0f : 1.0f;

        yaw += mouseDelta.x * sensitivity * directionX;
        pitch += mouseDelta.y * sensitivity * directionY;

        if (pitch > 1.5f) pitch = 1.5f;
        if (pitch < -1.5f) pitch = -1.5f;


        //前方向ベクトル
        Vector3 forward = {
            sinf(yaw),
            0.0f,
            -cosf(yaw)
        };

        //右方向ベクトル
        Vector3 right = {
            cosf(yaw),
            0.0f,
            sinf(yaw)
        };

        //Wキーを押したらカメラ視点を変える
        if (IsKeyDown(KEY_W)){
            camera.position.x += forward.x * moveSpeed * deltaTime;
            camera.position.z += forward.z * moveSpeed * deltaTime;
        }
         //Sキーを押したらカメラ視点変える
        if (IsKeyDown(KEY_S)){
            camera.position.x -= forward.x * moveSpeed * deltaTime;
            camera.position.z -= forward.z * moveSpeed * deltaTime;
        }

        //Aキーを押す
        if (IsKeyDown(KEY_A)){
            camera.position.x -= right.x * moveSpeed * deltaTime;
            camera.position.z -= right.z * moveSpeed * deltaTime;
        }

        if (IsKeyDown(KEY_D)){
            camera.position.x += right.x * moveSpeed * deltaTime;
            camera.position.z += right.z * moveSpeed * deltaTime;
        }
        
        camera.target.x = camera.position.x
            + sinf(yaw) * cosf(pitch);
        camera.target.y = camera.position.y
            + sinf(pitch);
        camera.target.z = camera.position.z
            - cosf(yaw) * cosf(pitch);
        
        BeginDrawing();

        ClearBackground(SKYBLUE);

        BeginMode3D(camera);

        DrawPlane(
            (Vector3) { 0.0f, 0.0f, 0.0f },
            (Vector2) { 20.0f, 20.0f },
            GREEN
        );

        DrawCube (
            (Vector3) { 0.0f, 0.0f, 0.0f },
            2.0f, 2.0f, 2.0f,
            RED
        );

        DrawGrid(20, 1.0f);
        EndMode3D();

        DrawText("FPS", 20, 20, 25, BLACK);
        DrawFPS(20, 55);

        DrawText("WSAD: Move",20, 90, 20, BLACK);
        DrawText("Mouse: Look", 20, 115, 20, BLACK);

        DrawText("X : Invert Horizontal", 20, 150, 20, BLACK);
        DrawText(invertX ? "ON" : "OFF", 260, 150, 20,
            invertX ? GREEN : RED);
        
        DrawText("Y : Invert Vertical", 20, 180, 20, BLACK);
        DrawText(invertY ? "ON" : "OFF", 260, 180, 20,
            invertY ? GREEN : RED);
        
            EndDrawing();
    }
    CloseWindow();

    return 0;
}
