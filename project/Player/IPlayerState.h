#pragma once

class Player;

class IPlayerState
{
public:
	virtual ~IPlayerState() = default;

	virtual void Enter(Player* player) {};

	virtual void Update(Player* player, float timeScale) = 0;

	virtual void Exit(Player* player) {};
};