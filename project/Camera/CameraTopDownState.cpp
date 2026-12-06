#include "CameraTopDownState.h"
#include "CameraNormalState.h"
#include "CameraBottomUpState.h"
#include "Camera.h"
#include "Input.h"

void CameraTopDownState::Update(Camera* camera, const Vector3& targetPosition)
{
	// 座標と回転の計算（元の TopDownUpdate の処理）
	camera->SetTranslate({ targetPosition.x, 40.0f, targetPosition.z });
	camera->SetRotate({ 1.5708f, 0.0f, 0.0f });

	// キー入力による状態遷移
	if (!Input::GetInstance()->PushKey(DIK_E))
	{
		if (Input::GetInstance()->TriggerKey(DIK_1))
		{
			camera->ChangeState(std::make_unique<CameraNormalState>());
			return;
		}
		if (Input::GetInstance()->TriggerKey(DIK_3))
		{
			camera->ChangeState(std::make_unique<CameraBottomUpState>());
			return;
		}
	}
}