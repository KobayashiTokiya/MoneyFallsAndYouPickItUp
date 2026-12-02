#include "PlayerGroundState.h"
#include "PlayerJumpState.h"
#include "Player.h"

void PlayerGroundState::Enter(Player* player)
{
	Vector3 pos = player->GetPosition();
	pos.y = 0.0f;
	player->SetPosition(pos);
}

void PlayerGroundState::Update(Player* player, float timeScale)
{
	// キーコードではなく「ジャンプコマンドが実行されたか」で遷移する
	if (player->ConsumeJumpRequest())
	{
		player->ChangeState(std::make_unique<PlayerJumpState>());
	}
}