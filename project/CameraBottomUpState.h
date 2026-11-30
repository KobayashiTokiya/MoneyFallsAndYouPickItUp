#pragma once
#include "ICameraState.h"

class CameraBottomUpState : public ICameraState
{
public:
	void Update(Camera* camera, const Vector3& targetPosition) override;
	bool IsBottomUp() const override { return true; }
};