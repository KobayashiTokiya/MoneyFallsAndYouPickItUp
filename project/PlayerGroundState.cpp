#include "PlayerGroundState.h"
#include "PlayerJumpState.h"
#include "Player.h"
#include "Input.h"

void PlayerGroundState::Enter(Player* player)
{
	Vector3 pos = player->GetPosition();
	pos.y = 0.0f;
	player->SetPosition(pos);
}

void PlayerGroundState::Update(Player* player, float timeScale)
{
	if (Input::GetInstance()->PushKey(DIK_SPACE))
	{
		player->ChangeState(std::make_unique<PlayerJumpState>());
	}
}