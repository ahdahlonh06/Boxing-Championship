#pragma once
#include "PlayerFighter.h"


enum class CombatType {
	None,
	LeftHook,
	RightHook,
	Uppercut,
	Jab
};



class Combat {
protected:
	PlayerFighter fighter;
public:
	virtual void combat_type(PlayerFighter F);
};

