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

void Enemy::Draw(Texture2D characters) const
{
    // 죽은 몬스터는 그리지 않는다.
    if (!IsAlive())
    {
        return;
    }

    // 일반 몬스터 이미지 영역
    Rectangle source = {600, 315, 525, 535};

    // 강화 몬스터 이미지 영역
    if (strong)
    {
        source = {1140, 185, 620, 665};
    }

    // 원본 몬스터가 왼쪽을 바라보므로
    // 오른쪽으로 이동할 때 좌우 반전
    if (movingRight)
    {
        source.width = -source.width;
    }

    Rectangle body = GetBounds();

    // 몬스터 이미지 그리기
    DrawTexturePro(
        characters,
        source,
        body,
        {0, 0},
        0.0f,
        WHITE);

    // 몬스터 체력 표시
    DrawText(
        TextFormat("%d", hp),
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