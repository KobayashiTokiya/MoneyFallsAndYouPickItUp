#pragma once
#include "ICoinObserver.h"
#include "ParticleManager.h"

// スコア加算を担当するオブザーバー
class ScoreObserver : public ICoinObserver
{
public:
	explicit ScoreObserver(int& scoreRef) : score_(scoreRef) {}

	void OnCoinCollected(const Vector3& effectPos, int baseScore, int scoreMultiplier) override
	{
		score_ += baseScore * scoreMultiplier;
	}

private:
	int& score_;
};

// パーティクル演出を担当するオブザーバー
class ParticleObserver : public ICoinObserver
{
public:
	void OnCoinCollected(const Vector3& effectPos, int baseScore, int scoreMultiplier) override
	{
		ParticleManager::GetInstance()->EmitCoinGet(effectPos, baseScore);
	}

	void OnCoinBounced(const Vector3& bouncePos, const Vector3& bounceDir) override
	{
		ParticleManager::GetInstance()->EmitCoinBounce(bouncePos, bounceDir);
	}
};