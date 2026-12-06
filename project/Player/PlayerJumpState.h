#pragma once
#include "IPlayerState.h"

class PlayerJumpState :public IPlayerState
{
public:
	void Enter(Player* player)override;
	void Update(Player* player, float timeScale)override;

private:
	float velocityY_ = 0.0f;
	const float jumpInitialSpeed_ = 0.5f;
	const float gravity_ = 0.02f;
};

