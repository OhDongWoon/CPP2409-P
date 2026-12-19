#include "raylib.h"
#include "Player.h"
#include "World.h"
#include "Enemy.h"
#include "Item.h"
#include <algorithm>

int main()
{
    // 게임 창 만들기
    InitWindow(960, 540, "CPP2409-P");

    // 목표 FPS 설정
    SetTargetFPS(60);

    // 캐릭터 이미지
    Texture2D characters = LoadTexture("Sources/assets/characters.png");

    // Player 클래스로 실제 캐릭터 객체 생성
    // 게임 루프 밖에서 생성하여 위치와 상태를 계속 유지
    Player player;
    World world;

    Item potion(450.0f, 410.0f); // 힐팩 생성

    // 열쇠 생성
    Rectangle keyBounds = {1100.0f, 416.0f, 24.0f, 24.0f};

    // 출구 위치 및 클리어
    Rectangle exitBounds = {1870.0f, 360.0f, 50.0f, 80.0f}; // 출구 위치
    bool gameClear = false;
    bool gameOver = false;
    bool gameStarted = false; // 게임 시작 여부

    // 몬스터 4마리 생성
    Enemy enemies[] = {
        {650.0f, 390.0f, 600.0f, 660.0f, false},
        {950.0f, 390.0f, 850.0f, 980.0f, true}, // 강화
        {1550.0f, 390.0f, 1450.0f, 1600.0f, false},
        {1800.0f, 390.0f, 1680.0f, 1860.0f, true} // 강화;
    };
    const int enemyCount = 4;

    Camera2D camera{};
    camera.zoom = 1.0f;

    // 게임 루프 -> 창이 닫히기 전까지 계속 반복
    while (!WindowShouldClose())
    {
        // 이전 프레임부터 지난 시간 (단위 : 초)
        float deltaTime = GetFrameTime();

        // 게임 시작 화면
        if (!gameStarted)
        {
            // Enter를 누르면 게임 시작
            if (IsKeyPressed(KEY_ENTER))
            {
                gameStarted = true;
            }

            BeginDrawing();

            ClearBackground(SKYBLUE);

            // 게임 제목
            DrawText("Side-scroller Game", 235, 70, 50, DARKBLUE);

            // 게임 시작 안내
            DrawRectangle(280, 155, 400, 60, DARKBLUE);
            DrawText("Press ENTER to Start", 315, 170, 30, WHITE);

            // 조작 방법
            DrawText("Move      : Left / Right", 330, 250, 24, DARKGRAY);
            DrawText("Jump      : SPACE", 330, 285, 24, DARKGRAY);
            DrawText("Attack    : C", 330, 320, 24, DARKGRAY);
            DrawText("Special   : x (-10 HP)", 330, 355, 24, DARKGRAY);
            DrawText("Restart   : R after game ends", 330, 390, 24, DARKGRAY);

            // 게임 목표
            DrawText("Collect the key and reach the exit!",
                     250, 465, 24, DARKGREEN);

            EndDrawing();

            continue;
        }

        // R키 -> 게임 재시작
        if ((gameClear || gameOver) && IsKeyPressed(KEY_R))
        {
            player.Reset();
            potion.Reset();

            for (int i = 0; i < enemyCount; i++)
            {
                enemies[i].Reset();
            }

            gameClear = false;
            gameOver = false;
        }

        // 플레이어 입력과 이동을 먼저 갱신한다.
        // 클리어하기 전까지만 게임 상태를 갱신한다.
        if (!gameClear && !gameOver)
        {
            player.Update(deltaTime, world);

            for (int i = 0; i < enemyCount; i++)
            {
                if (!enemies[i].IsAlive())
                {
                    continue;
                }

                enemies[i].Update(deltaTime);

                // 공격이 몬스터에 닿으면 피해 적용
                if (player.IsAttacking() &&
                    CheckCollisionRecs(
                        player.GetAttackBounds(),
                        enemies[i].GetBounds()))
                {
                    enemies[i].TakeDamage(
                        player.GetAttackDamage(),
                        player.GetAttackNumber());
                }

                // 살아 있는 몬스터에 닿으면 접촉 피해 적용
                if (enemies[i].IsAlive() &&
                    CheckCollisionRecs(
                        player.GetBounds(),
                        enemies[i].GetBounds()))
                {
                    player.TakeDamage(enemies[i].GetContactDamage());
                }
            }

            potion.Update(player);

            // 열쇠 획득
            if (!player.HasKey() && player.GetHP() > 0 &&
                CheckCollisionRecs(player.GetBounds(), keyBounds))
            {
                player.CollectKey();
            }

            // 살아 있는 상태에서 열쇠를 가지고 출구에 닿으면 클리어
            if (player.HasKey() && player.GetHP() > 0 &&
                CheckCollisionRecs(player.GetBounds(), exitBounds))
            {
                gameClear = true;
            }

            // 체력이 0이면 게임 끝
            if (player.GetHP() <= 0)
            {
                gameOver = true;
            }
        }

        // 캐릭터의 가운데를 따라가되, 맵 양 끝에서 멈춘다.
        const float screenWidth = static_cast<float>(GetScreenWidth());
        camera.target.x = std::clamp(
            player.GetX() + 20.0f - screenWidth / 2.0f,
            0.0f,
            world.GetWidth() - screenWidth);
        // 화면 그리기 시작
        BeginDrawing();

        // 이전 화면을 지우고 배경색 설정
        ClearBackground(SKYBLUE);

        BeginMode2D(camera);
        // 바닥
        // 변수 : x좌표, y좌표, 너비, 높이, 색상);
        world.Draw();

        // 열쇠 보유 여부에 따라 출구 색상 변경
        Color exitColor = GRAY;

        if (player.HasKey())
        {
            exitColor = GREEN;
        }

        DrawRectangleRec(exitBounds, exitColor);
        // 출구 테두리
        DrawRectangleLinesEx(exitBounds, 4.0f, DARKBROWN);

        // 문의 안쪽 테두리
        Rectangle doorPanel = {
            exitBounds.x + 7,
            exitBounds.y + 7,
            exitBounds.width - 14,
            exitBounds.height - 14};

        DrawRectangleLinesEx(doorPanel, 2.0f, DARKGRAY);

        // 문 손잡이
        DrawCircle(
            exitBounds.x + 37,
            exitBounds.y + 42,
            4,
            GOLD);

        DrawText(
            "EXIT",
            exitBounds.x,
            exitBounds.y - 25,
            20,
            DARKGRAY);

        if (!player.HasKey())
        {
            // 열쇠의 둥근 손잡이
            DrawRing(
                {keyBounds.x + 7, keyBounds.y + 8},
                3.0f, 7.0f,
                0, 360, 24, GOLD);

            // 열쇠 몸통
            Rectangle keyBody = {
                keyBounds.x + 7,
                keyBounds.y + 6,
                17, 5};

            DrawRectangleRec(keyBody, GOLD);

            // 열쇠 이빨
            DrawRectangle(keyBounds.x + 15,
                          keyBounds.y + 10,
                          4, 6, GOLD);

            DrawRectangle(keyBounds.x + 21,
                          keyBounds.y + 10,
                          3, 8, GOLD);

            DrawText(
                "KEY",
                keyBounds.x - 4,
                keyBounds.y - 20,
                16,
                DARKGRAY);
        }
        // 힐팩
        potion.Draw();
        // 갱신된 위치에 캐릭터 그리기
        player.Draw(characters);
        // 몬스터 그리기
        for (int i = 0; i < enemyCount; i++)
        {
            enemies[i].Draw(characters);
        }
        EndMode2D();

        // 제목 표시
        DrawText("Side-scroller Game", 30, 30, 30, DARKGRAY);

        // 체력 표시
        DrawText(TextFormat("HP: %d", player.GetHP()), 30, 70, 24, DARKGRAY);

        // 체력바 표시
        float hpRatio = 1.0f * player.GetHP() / player.GetMaxHP(); // 체력 비율 -> 바에 표시

        if (player.HasKey())
        {
            DrawText("Key : Collected", 30, 130, 22, DARKGRAY);
        }
        else
        {
            DrawText("Key : Not Collected", 30, 130, 22, DARKGRAY);
        }

        Rectangle hpBackground = {30, 100, 200, 18};
        DrawRectangleRec(hpBackground, GRAY);

        // 남은 체력 표시
        Rectangle hpFill = {30, 100, 200 * hpRatio, 18};
        DrawRectangleRec(hpFill, RED);

        // 게임 클리어 메시지 표시
        if (gameClear)
        {
            DrawRectangle(230, 180, 500, 160, RAYWHITE);
            DrawRectangleLines(230, 180, 500, 160, DARKGREEN);

            DrawText("STAGE CLEAR!", 310, 220, 40, DARKGREEN);
            DrawText("You reached the exit with the key.", 285, 280, 20, DARKGRAY);
        }

        // 게임 오버 메시지 표시
        if (gameOver)
        {
            DrawRectangle(230, 180, 500, 160, RAYWHITE);
            DrawRectangleLines(230, 180, 500, 160, RED);

            DrawText("GAME OVER", 350, 220, 40, RED);
            DrawText("Your HP reached zero.", 360, 280, 20, DARKGRAY);
        }

        if (gameClear || gameOver)
        {
            DrawText("Press R to restart", 370, 310, 20, DARKGRAY);
        }

        // 화면 그리기 끝
        EndDrawing();
    }

    // 게임 창과 관련 자원 정리
    CloseWindow();

    // 사용한 이미지 메모리 해제
    UnloadTexture(characters);

    // 프로그램 정상 종료
    return 0;
}
