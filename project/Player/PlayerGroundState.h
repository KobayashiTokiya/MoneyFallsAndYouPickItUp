#pragma once
#include "IPlayerState.h"

class PlayerGroundState:public IPlayerState
{
public:
	void Enter(Player* player)override;
	void Update(Player* player, float timeScale)override;
};

