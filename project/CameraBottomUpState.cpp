#include "CameraBottomUpState.h"
#include "CameraNormalState.h"
#include "CameraTopDownState.h"
#include "Camera.h"
#include "Input.h"

void CameraBottomUpState::Update(Camera* camera, const Vector3& targetPosition)
{
	// 座標と回転の計算（元の BottomUpUpdate の処理）
	camera->SetTranslate({ targetPosition.x, 7.0f, targetPosition.z });
	camera->SetRotate({ -1.5708f, 0.0f, 0.0f });

	// キー入力による状態遷移
	if (!Input::GetInstance()->PushKey(DIK_E))
	{
		if (Input::GetInstance()->TriggerKey(DIK_1))
		{
			camera->ChangeState(std::make_unique<CameraNormalState>());
			return;
		}
		if (Input::GetInstance()->TriggerKey(DIK_2))
		{
			camera->ChangeState(std::make_unique<CameraTopDownState>());
			return;
		}
	}
}