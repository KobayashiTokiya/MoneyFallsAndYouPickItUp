#include "TitleEndMenuState.h"
#include "TitleStartMenuState.h"
#include "TitleScene.h"
#include "Input.h"
#include <Windows.h>

void TitleEndMenuState::Update(TitleScene* scene)
{
	// 上キー（W / ↑）が押されたら START 選択状態へ遷移
	if (Input::GetInstance()->TriggerKey(DIK_W) || Input::GetInstance()->TriggerKey(DIK_UP))
	{
		scene->ChangeMenuState(std::make_unique<TitleStartMenuState>());
	}
}

Vector3 TitleEndMenuState::GetTargetCoinPos(const TitleScene* scene, float offsetX) const
{
	const Vector3& endPos = scene->GetEndTranslate();
	return { endPos.x + offsetX, endPos.y, endPos.z };
}

void TitleEndMenuState::Execute(TitleScene* scene)
{
	PostQuitMessage(0);
}