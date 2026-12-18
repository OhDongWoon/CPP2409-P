#include "Item.h"
#include "Player.h"

Item::Item(float x, float y)
{
    bounds = {x, y, 24.0f, 30.0f};
}

void Item::Update(Player &player)
{
    if (collected || player.GetHP() <= 0)
    {
        return;
    }
    if (CheckCollisionRecs(bounds, player.GetBounds()))
    {
        player.Heal(healAmount);
        collected = true;
    }
}

void Item::Draw() const
{
    if (collected)
    {
        return;
    }
    DrawRectangleRec(bounds, GREEN);

    Rectangle cap = {
        bounds.x + 6,
        bounds.y - 5,
        12, 5};
    DrawRectangleRec(cap, WHITE);

    // 체력 회복 아이템을 나타내는 십자가 표시
    Rectangle vertical = {
        bounds.x + 10, bounds.y + 6, 4, 18};

    Rectangle horizontal = {
        bounds.x + 3, bounds.y + 13, 18, 4};

    DrawRectangleRec(vertical, WHITE);
    DrawRectangleRec(horizontal, WHITE);

    // 포션 테두리
    DrawRectangleLinesEx(bounds, 2.0f, DARKGREEN);

    // 포션의 회복량 안내
    DrawText(
        TextFormat("+%d HP", healAmount),
        bounds.x - 12,
        bounds.y - 28,
        16,
        DARKGREEN);
}

// 게임 재시작시 아이템 초기화
void Item::Reset()
{
    collected = false;
}