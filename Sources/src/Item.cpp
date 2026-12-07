#include "Item.h"
#include "Player.h"

Item::Item(float x, float y){
    bounds = {x, y, 24.0f, 30.0f} ; 
}

void Item::Update(Player& player){
    if(collected || player.GetHP() <= 0){
        return ; 
    }
    if(CheckCollisionRecs(bounds, player.GetBounds())){
        player.Heal(healAmount) ; 
        collected = true ; 
    }
}

void Item::Draw() const {
    if(collected){
        return ; 
    }
    DrawRectangleRec(bounds, GREEN) ; 

    Rectangle cap = {
        bounds.x +6,
        bounds.y -5,
        12, 5
    };
    DrawRectangleRec(cap, WHITE) ;
}