#pragma once
#include "Vector.h"

class ICoinObserver
{
public:
	virtual ~ICoinObserver() = default;

	// コインを回収したときに呼ばれる
	virtual void OnCoinCollected(const Vector3& effectPos, int baseScore, int scoreMultiplier) {}

	// コインをカップのフチで弾いたときに呼ばれる
	virtual void OnCoinBounced(const Vector3& bouncePos, const Vector3& bounceDir) {}
};