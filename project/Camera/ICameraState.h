#pragma once
#include "Vector.h"

class Camera;

class ICameraState
{
public:
	virtual ~ICameraState() = default;

	virtual void Enter(Camera* camera) {};
	virtual void Update(Camera* camera, const Vector3& targetPosition) = 0;
	virtual void Exit(Camera* camera) {};

	//BottomUp状態かどうかを判定するための関数
	virtual bool IsBottomUp()const { return false; }
};