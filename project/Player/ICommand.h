#pragma once

class Player;

class ICommand
{
public:
	virtual ~ICommand() = default;
	// プレイヤーに対して命令を実行する
	virtual void Execute(Player* player, float timeScale) = 0;
};