#ifndef ITEM_H
#define ITEM_H
#include "raylib.h"

class Player ;

class Item{
public:
    Item(float x, float y);

    void Update(Player& player);
    void Draw() const ;

    void Reset() ; 

private :
    Rectangle bounds ; 
    bool collected = false ;
    const int healAmount = 30 ;
};

#endif