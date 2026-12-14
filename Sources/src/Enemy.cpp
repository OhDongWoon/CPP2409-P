#include "Enemy.h"
#include "raylib.h"

Enemy::Enemy(float x, float y, float left, float right, bool strong)
{
    this->x = x;
    this->y = y;

    startX = x;
    startY = y;

    patrolLeft = left;
    patrolRight = right;

    this->strong = strong;

    if (strong)
    {
        hp = 60;
    }
}

// 몬스터가 왼쪽 오른쪽으로 왔다갔다 움직임
void Enemy::Update(float deltaTime)
{
    if (!IsAlive())
    {
        return;
    }
    if (movingRight)
    {
        x += moveSpeed * deltaTime;

        if (x >= patrolRight)
        {
            x = patrolRight;
            movingRight = false;
        }
    }
    else
    { // movingRight == false

        x -= moveSpeed * deltaTime;

        if (x <= patrolLeft)
        {
            x = patrolLeft;
            movingRight = true;
        }
    }
}

void Enemy::Draw() const
{
    if (!IsAlive())
    {
        return;
    }
    Color bodyColor = RED;

    if (strong)
    {
        bodyColor = PURPLE;
    }

    Rectangle body = {x, y, enemyWidth, enemyHeight};
    DrawRectangleRec(body, bodyColor);

    // 몬스터 체력바
    DrawText(TextFormat("%d", hp),
             body.x,
             body.y - 20,
             18,
             DARKGRAY);
}

Rectangle Enemy::GetBounds() const
{
    return {x, y, enemyWidth, enemyHeight};
}

int Enemy::GetContactDamage() const
{
    if (strong)
    {
        return 20;
    }
    return 10;
}

bool Enemy::IsAlive() const
{
    return hp > 0;
}

void Enemy::TakeDamage(int amount, int attackNumber)
{
    // 죽었거나 같은 공격으로 이미 피해를 받았다면 종료
    if (!IsAlive() || amount <= 0 ||
        lastHitAttackNumber == attackNumber)
    {
        return;
    }

    lastHitAttackNumber = attackNumber;
    hp -= amount;

    if (hp < 0)
    {
        hp = 0;
    }
}

// 게임 재시작 시 몬스터 위치 체력 초기화
// 몬스터의 위치와 체력을 초기화한다.
void Enemy::Reset()
{
    x = startX;
    y = startY;
    movingRight = true;
    lastHitAttackNumber = 0;

    if (strong)
    {
        hp = 60;
    }
    else
    {
        hp = 30;
    }
}