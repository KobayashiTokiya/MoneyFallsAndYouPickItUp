#pragma once
#include "ICameraState.h"

class CameraNormalState : public ICameraState
{
public:
	void Update(Camera* camera, const Vector3& targetPosition) override;
};