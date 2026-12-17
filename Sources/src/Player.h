#ifndef PLAYER_H
#define PLAYER_H
#include "raylib.h"

class World;

class Player
{
public:
    void CollectKey(); // 키 획득
    bool HasKey() const;

    // 키 입력, 이동, 점프 등 캐릭터 상태 갱신
    void Update(float deltaTime, const World &world);

    // 캐릭터 그리기
    // const : 이 함수에서는 캐릭터의 데이터를 변경하지 않음
    void Draw(Texture2D characters) const;

    // 체력 변수와 함수 선언

    int GetHP() const;           // 현재 체력 반환
    int GetMaxHP() const;        // 최대 체력 반환
    void TakeDamage(int amount); // 피해를 받아 일정 HP 감소
    void Heal(int amount);       // 회복 아이템 -> HP 증가
    Rectangle GetBounds() const; // 플레이어와 몬스터가 닿았는 지 확인하기 위한 사각형

    // 공격 데미지
    bool IsAttacking() const;
    Rectangle GetAttackBounds() const;
    int GetAttackNumber() const;

    // 스킬
    int GetAttackDamage() const;

    // 캐릭터 이동 범위 확장
    float GetX() const
    {
        return playerX;
    }

    // 게임 재시작
    void Reset();

private:
    bool hasKey = false;

    // 플레이어의 너비와 높이
    const float playerWidth = 40.0f;
    const float playerHeight = 60.0f;

    // 캐릭터 위치와 속도
    float playerX = 100.0f;           // 캐릭터의 x좌표
    const float playerSpeed = 300.0f; // 1초에 이동할 캐릭터의 거리

    // 점프에 필요한 변수
    float playerY = 380.0f;          // 캐릭터 세로 위치
    float velocityY = 0.0f;          // 현재 세로 속도
    const float gravity = 1200.0f;   // 아래로 속도를 증가시키는 중력
    const float jumpSpeed = -550.0f; // 점프할 때의 초기 속도
    bool onGround = true;            // 바닥에 있는지 여부

    // true : 오른쪽, false : 왼쪽을 바라봄
    bool facingRight = true;

    // 체력 변수
    const int maxHP = 100; // 최대 체력
    int hp = maxHP;        // 시작할 때 현재 체력 = 최대 체력

    float invincibleTime = 0.0f; // hp 감소 후 일정 시간동안은 닿아도 피해를 안입는 시간

    // 일반 공격의 남은 시간과 범위
    float attackTime = 0.0f;
    const float attackDuration = 0.15f;
    const float attackWidth = 50.0f;
    const float attackHeight = 40.0f;

    // 공격을 시작한 방향
    bool attackFacingRight = true;

    // 공격을 시작할 때마다 증가
    int attackNumber = 0;

    // 스킬 공격
    bool specialAttack = false;
    const int specialCost = 10;

    // 스킬 범위
    const float specialWidth = 150.0f;
    const float specialHeight = 80.0f;
};

#endif