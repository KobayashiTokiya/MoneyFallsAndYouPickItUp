#pragma once
#include "ICommand.h"
#include "Player.h"
#include "Vector.h"

// 移動コマンド（方向ベクトルを保持して実行する）
class MoveCommand : public ICommand
{
public:
	explicit MoveCommand(const Vector3& direction) : direction_(direction) {}

	void Execute(Player* player, float timeScale) override
	{
		if (player)
		{
			player->Move(direction_, timeScale);
		}
	}

private:
	Vector3 direction_;
};

// ジャンプコマンド
class JumpCommand : public ICommand
{
public:
	void Execute(Player* player, float timeScale) override
	{
		if (player)
		{
			player->RequestJump();
		}
	}
};

// ダッシュコマンド（押している間ダッシュ状態にする）
class DashCommand : public ICommand
{
public:
	void Execute(Player* player, float timeScale) override
	{
		if (player)
		{
			player->SetDashing(true);
		}
	}
};