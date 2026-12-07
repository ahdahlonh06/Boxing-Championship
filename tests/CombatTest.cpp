#include <iostream>
#include "PlayerFighter.h"
#include "Attack.h"
#include "Block.h"

int main() {
    PlayerFighter P1("Player 1");
    PlayerFighter P2("Player 2");

    attack A(P1);
    block B(P2);

    // Select attack and block
    A.leftH();
    B.blockLeftH();

    // Determine if block was successful
    if (A == B) {
        std::cout << "Successful Block!" << std::endl;
    }
    else {
        std::cout << "Attack Landed!" << std::endl;
    }

    // Calculate and apply damage
    int damage = A - B;

    P2.takeDamage(damage);

    std::cout << "Damage Dealt: " << damage << std::endl;

    // Reset for next turn
    A.reset();
    B.reset();

    return 0;
}