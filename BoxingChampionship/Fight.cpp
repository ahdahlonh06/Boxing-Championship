#include "Fight.h"
#include "Attack.h"
#include "Block.h"
#include "Graphics.h"
#include "Utils.h"
#include <iostream>

//Punch name for the log
std::string combatName(CombatType type) {
    if (type == CombatType::Jab) return "Jab";
    if (type == CombatType::LeftHook) return "Left Hook";
    if (type == CombatType::RightHook) return "Right Hook";
    if (type == CombatType::Uppercut) return "Uppercut";
    return "Rest";
}

//Calls the teammate's attack function
void throwPunch(attack& punch, CombatType type) {
    if (type == CombatType::Jab) punch.jab();
    if (type == CombatType::LeftHook) punch.leftH();
    if (type == CombatType::RightHook) punch.rightH();
    if (type == CombatType::Uppercut) punch.uppcut();
}

//Calls the teammate's block function
void throwBlock(block& guard, CombatType type) {
    if (type == CombatType::Jab) guard.blockJab();
    if (type == CombatType::LeftHook) guard.blockLeftH();
    if (type == CombatType::RightHook) guard.blockRightH();
    if (type == CombatType::Uppercut) guard.blockUppcut();
}

Fight::Fight(Fighter& thePlayer, Fighter& theOpponent, const std::string& fightTitle, int totalRounds)
    : player(thePlayer), opponent(theOpponent), title(fightTitle), rounds(totalRounds) {
}

//Keeps the newest 5 lines
void Fight::addLog(const std::string& message) {
    log.push_back(message);
    if (log.size() > 5) {
        log.erase(log.begin());
    }
}

//One attack, returns damage dealt
int Fight::turn(Fighter& attacker, Fighter& defender, const std::string& header) {
    bool playerAttacking = (&attacker == &player);

    //Shows ring with the attacker winding up
    drawFight(player, opponent, header, log, playerAttacking, !playerAttacking);
    CombatType punchChoice = attacker.chooseAttack(defender);

    //Resting
    if (punchChoice == CombatType::None) {
        attacker.recoverStamina(15);
        addLog(attacker.getName() + " rests.");
        return 0;
    }

    //Tells
    std::string tell = attacker.tellFor(punchChoice);
    if (tell != "") {
        std::cout << "\n  " << tell << "\n";
    }

    //Defender guesses
    CombatType blockChoice = defender.chooseBlock(attacker);
    if (blockChoice == CombatType::None) {
        defender.recoverStamina(8);
    }

    //Teammate's classes spend the stamina
    attack punch(attacker);
    block guard(defender);
    throwPunch(punch, punchChoice);
    throwBlock(guard, blockChoice);

    if (punch.getType() == CombatType::None) {
        addLog(attacker.getName() + " is too tired to punch!");
        return 0;
    }

    //Blocked or landed
    defender.observeAttack(punch.getType());
    if (punch == guard) {
        addLog(attacker.getName() + "'s " + combatName(punch.getType()) + " is BLOCKED!");
        return 0;
    }
    int damage = punch - guard;
    defender.takeDamage(damage);
    addLog(attacker.getName() + "'s " + combatName(punch.getType()) + " lands for " + std::to_string(damage) + "!");
    return damage;
}

int Fight::run() {
    player.restore();
    opponent.restore();
    int playerScore = 0;
    int opponentScore = 0;

    for (int round = 1; round <= rounds; round++) {
        int playerDamage = 0;
        int opponentDamage = 0;

        //4 turns each round
        for (int t = 1; t <= 4; t++) {
            std::string header = title + "   Round " + std::to_string(round) + "/" + std::to_string(rounds)
                               + "   Turn " + std::to_string(t) + "/4";
            playerDamage += turn(player, opponent, header);
            if (opponent.isKnockedOut()) break;
            opponentDamage += turn(opponent, player, header);
            if (player.isKnockedOut()) break;
        }

        //Knockout
        if (player.isKnockedOut() || opponent.isKnockedOut()) {
            bool playerWon = opponent.isKnockedOut();
            drawFight(player, opponent, title, log, playerWon, !playerWon);
            drawKnockout();
            if (playerWon) {
                std::cout << "  " << player.getName() << " wins by knockout!\n";
            }
            else {
                std::cout << "  " << opponent.getName() << " wins by knockout!\n";
            }
            waitForEnter();
            if (playerWon) return 1;
            return 2;
        }

        //Judges give the round 10-9, 10-10 if even
        if (playerDamage >= opponentDamage) playerScore += 10;
        else playerScore += 9;
        if (opponentDamage >= playerDamage) opponentScore += 10;
        else opponentScore += 9;
        addLog("End of round " + std::to_string(round) + ": " + std::to_string(playerScore)
               + "-" + std::to_string(opponentScore));

        //Corner recovery
        player.recoverStamina(30);
        opponent.recoverStamina(30);
        drawFight(player, opponent, title + "   End of round " + std::to_string(round), log, false, false);
        waitForEnter();
    }

    //No knockout, judges decide
    if (playerScore == opponentScore) {
        std::cout << "\n  The judges call it a draw!\n";
        waitForEnter();
        return 0;
    }
    if (playerScore > opponentScore) {
        std::cout << "\n  " << player.getName() << " wins by decision!\n";
        waitForEnter();
        return 1;
    }
    std::cout << "\n  " << opponent.getName() << " wins by decision!\n";
    waitForEnter();
    return 2;
}
