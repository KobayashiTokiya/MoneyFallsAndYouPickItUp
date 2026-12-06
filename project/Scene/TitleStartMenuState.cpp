#include "TitleStartMenuState.h"
#include "TitleEndMenuState.h"
#include "TitleScene.h"
#include "Input.h"
#include "SceneManager.h"

void TitleStartMenuState::Update(TitleScene* scene)
{
	// 下キー（S / ↓）が押されたら END 選択状態へ遷移
	if (Input::GetInstance()->TriggerKey(DIK_S) || Input::GetInstance()->TriggerKey(DIK_DOWN))
	{
		scene->ChangeMenuState(std::make_unique<TitleEndMenuState>());
	}
}

Vector3 TitleStartMenuState::GetTargetCoinPos(const TitleScene* scene, float offsetX) const
{
	const Vector3& startPos = scene->GetStartTranslate();
	return { startPos.x + offsetX, startPos.y, startPos.z };
}

void TitleStartMenuState::Execute(TitleScene* scene)
{
	SceneManager::GetInstance()->ChangeScene("GAMEPLAY");
}