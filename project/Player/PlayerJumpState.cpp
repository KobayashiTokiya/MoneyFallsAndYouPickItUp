#include "PlayerJumpState.h"
#include "PlayerGroundState.h"
#include "Player.h"

void PlayerJumpState::Enter(Player* player)
{
	velocityY_ = jumpInitialSpeed_;
}

void PlayerJumpState::Update(Player* player, float timeScale)
{
	velocityY_ -= gravity_;

	Vector3 pos = player->GetPosition();
	pos.y += velocityY_;

	if (pos.y<=0.0f)
	{
		pos.y = 0.0f;
		player->SetPosition(pos);
		player->ChangeState(std::make_unique<PlayerGroundState>());
		return;
	}
	player->SetPosition(pos);
}