#include "CameraNormalState.h"
#include "CameraTopDownState.h"
#include "CameraBottomUpState.h"
#include "Camera.h"
#include "Input.h"

void CameraNormalState::Update(Camera* camera, const Vector3& targetPosition)
{
	// 座標と回転の計算（元の TargetUpdate の処理）
	const Vector3& offset = camera->GetOffset();
	camera->SetTranslate({
		targetPosition.x + offset.x,
		targetPosition.y + offset.y,
		targetPosition.z + offset.z
		});
	camera->SetRotate({ 0.3f, 0.0f, 0.0f });

	// キー入力による状態遷移（状態クラス自身が次の状態を決める）
	if (!Input::GetInstance()->PushKey(DIK_E))
	{
		if (Input::GetInstance()->TriggerKey(DIK_2))
		{
			camera->ChangeState(std::make_unique<CameraTopDownState>());
			return;
		}
		if (Input::GetInstance()->TriggerKey(DIK_3))
		{
			camera->ChangeState(std::make_unique<CameraBottomUpState>());
			return;
		}
	}
}