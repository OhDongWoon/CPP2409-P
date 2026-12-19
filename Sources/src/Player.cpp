#include "Player.h"
#include "raylib.h"
#include "World.h"
#include <algorithm>

// Player::Update : Player 클래스에 속한 Update 함수
void Player::Update(float deltaTime, const World &world)
{
    invincibleTime = std::max(0.0f, invincibleTime - deltaTime); // 남은 무적 시간을 줄이되 0 아래로 내려가지 않도록 한다
    // 공격 표시 시간 감소
    attackTime = std::max(0.0f, attackTime - deltaTime);
    const float oldX = playerX; // 방향키 처리 전의 x좌표

    // 키 입력에 따른 위치 변경과 방향 전환
    // IsKeyDown : 키를 누르고 있는 동안 계속 true 반환
    if (IsKeyDown(KEY_RIGHT))
    {
        // 프레임 시간이 달라져도 이동 속도를 일정하게 유지하도록
        // 초당 이동 거리에 deltaTime을 곱한다
        playerX += playerSpeed * deltaTime;
        facingRight = true;
    }

    if (IsKeyDown(KEY_LEFT))
    {
        playerX -= playerSpeed * deltaTime;
        facingRight = false;
    }

    // 캐릭터가 화면 밖으로 나가지 않도록 제한
    if (playerX < 0.0f)
    {
        playerX = 0.0f;
    }

    // 맵의 오른쪽 끝에서 캐릭터 너비만큼 뺀 위치가 이동 한계다.
    const float maxX = world.GetWidth() - playerWidth;
    if (playerX > maxX)
    {
        playerX = maxX;
    }
    // 장애물 충돌
    playerX = world.ResolvePlayerX(oldX, playerX, playerY, playerWidth, playerHeight);

    // C입력 -> 공격 / F입력 -> 스킬 공격
    if (attackTime <= 0.0f && hp > 0)
    {
        if (IsKeyPressed(KEY_X) && hp > specialCost)
        {
            hp -= specialCost;
            specialAttack = true;
            attackTime = attackDuration;
            attackFacingRight = facingRight;
            attackNumber++;
        }
        else if (IsKeyPressed(KEY_C))
        {
            specialAttack = false;
            attackTime = attackDuration;
            attackFacingRight = facingRight;
            attackNumber++;
        }
    }

    // 점프 구현
    // 바닥에 있을 때 Space를 누르면 점프
    // IsKeyPressed : 키를 누른 순간만 true 반환
    // && : 두 조건이 모두 참일 때만 실행
    if (IsKeyPressed(KEY_SPACE) && onGround)
    {
        velocityY = jumpSpeed;
        onGround = false;
    }

    // 세로 이동 전의 머리와 발 위치를 기록한다.
    float oldHeadY = playerY;
    float oldFeetY = playerY + playerHeight;

    // 중력을 적용하고 세로 위치를 변경한다.
    velocityY += gravity * deltaTime;
    playerY += velocityY * deltaTime;

    onGround = false;

    if (velocityY < 0.0f)
    {
        // 위로 움직일 때는 머리와 지형 밑면의 충돌을 검사한다.
        float ceilingY = 0.0f;

        if (world.FindCeilingY(
                playerX, playerX + playerWidth,
                oldHeadY, playerY, ceilingY))
        {
            playerY = ceilingY;
            velocityY = 0.0f;
        }
    }
    else
    {
        // 내려올 때는 발과 지형 윗면의 충돌을 검사한다.
        float newFeetY = playerY + playerHeight;
        float landingY = 0.0f;

        if (world.FindLandingY(
                playerX, playerX + playerWidth,
                oldFeetY, newFeetY, landingY))
        {
            playerY = landingY - playerHeight;
            velocityY = 0.0f;
            onGround = true;
        }
    }
}

void Player::Draw(Texture2D characters) const
{
    // 원본 이미지에서 플레이어 영역 선택
    Rectangle source = {40, 250, 500, 600};

    // 왼쪽을 바라보면 이미지 좌우 반전
    if (!facingRight)
    {
        source.width = -source.width;
    }

    // 플레이어의 실제 위치와 크기
    Rectangle destination = GetBounds();

    // 플레이어 이미지 그리기
    DrawTexturePro(
        characters,
        source,
        destination,
        {0, 0},
        0.0f,
        WHITE);

    // 무적 시간에는 노란색 테두리 표시
    if (invincibleTime > 0.0f)
    {
        DrawRectangleLinesEx(destination, 3.0f, YELLOW);
    }

    // 공격 표시
    // 공격 이펙트 표시
    if (IsAttacking())
    {
        Rectangle attack = GetAttackBounds();

        Color attackColor = YELLOW;

        if (specialAttack)
        {
            attackColor = ORANGE;
        }

        // 공격 영역을 20줄로 나누어 초승달 모양 구현
        float lineHeight = attack.height / 20.0f;

        for (int i = 0; i < 20; i++)
        {
            float t = (i - 9.5f) / 10.0f;

            // 위아래로 갈수록 좁아지는 곡선
            float curve = 1.0f - t * t;

            float width = attack.width * 0.25f * curve;
            float x = attack.x + attack.width * curve - width;
            float y = attack.y + i * lineHeight;

            // 왼쪽 공격 시 좌우 반전
            if (!attackFacingRight)
            {
                x = attack.x + attack.width * (1.0f - curve);
            }

            Rectangle slash = {x, y, width, lineHeight};
            DrawRectangleRec(slash, attackColor);

            // 특수 공격은 안쪽에 노란색 검격 추가
            if (specialAttack)
            {
                float innerX = attack.x + attack.width * 0.45f * curve;

                if (!attackFacingRight)
                {
                    innerX = attack.x + attack.width - attack.width * 0.45f * curve - width * 0.6f;
                }

                Rectangle innerSlash = {
                    innerX, y, width * 0.6f, lineHeight};

                DrawRectangleRec(innerSlash, YELLOW);
            }
        }
    }
}

int Player::GetHP() const
{
    return hp;
}

void Player::TakeDamage(int amount)
{
    // 무적 시간이거나 체력이 0이면 추가 피해를 받지 않는다.
    if (amount <= 0 || invincibleTime > 0.0f || hp <= 0)
    {
        return;
    }

    hp = std::max(0, hp - amount);
    invincibleTime = 1.0f;
}

// 플레이어의 현재 위치와 크기를 사각형으로 묶어 돌려주는 역할
Rectangle Player::GetBounds() const
{
    return {playerX, playerY, playerWidth, playerHeight};
}

// 공격
bool Player::IsAttacking() const
{
    return attackTime > 0.0f && hp > 0;
}

Rectangle Player::GetAttackBounds() const
{
    float width = attackWidth;
    float height = attackHeight;

    if (specialAttack)
    {
        width = specialWidth;
        height = specialHeight;
    }

    float attackX = playerX + playerWidth;

    if (!attackFacingRight)
    {
        attackX = playerX - width;
    }

    float attackY = playerY + (playerHeight - height) / 2.0f;

    return {attackX, attackY, width, height};
}

int Player::GetAttackNumber() const
{
    return attackNumber;
}

int Player::GetAttackDamage() const
{
    if (specialAttack)
    {
        return 20;
    }

    return 10;
}

int Player::GetMaxHP() const
{
    return maxHP;
}

void Player::Heal(int amount)
{
    if (amount <= 0 || hp <= 0)
    {
        return;
    }
    hp = std::min(maxHP, hp + amount);
}

// 플레이어가 열쇠를 획득
void Player::CollectKey()
{
    hasKey = true;
}

// 플레이어가 열쇠를 가지고 있는지 확인
bool Player::HasKey() const
{
    return hasKey;
}

// 게임 재시작
void Player::Reset()
{
    playerX = 100.0f;
    playerY = 380.0f;
    velocityY = 0.0f;
    onGround = true;
    facingRight = true;

    hp = maxHP;
    invincibleTime = 0.0f;

    attackTime = 0.0f;
    attackFacingRight = true;
    attackNumber = 0;
    specialAttack = false;

    hasKey = false;
}