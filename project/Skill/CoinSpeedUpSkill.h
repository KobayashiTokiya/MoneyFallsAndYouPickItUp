#pragma once
#include "ISkill.h"

class Player;

class CoinSpeedUpSkill : public ISkill
{
public:
	CoinSpeedUpSkill() = default;
	~CoinSpeedUpSkill() override = default;

	std::string GetName() const override { return "COIN SPEED UP"; }
	int GetCost() const override { return 100; } // スコア100消費

	bool Execute(Player* player, int& currentScore) override;
	void Update(float deltaTime, Player* player) override;

	bool IsActive() const override { return isActive_; }
	float GetRemainingTime() const { return durationTimer_; }

	float GetSpeedMultiplier()const{ return isActive_ ? kSpeedMultiplier_ : 1.0f; }

private:
	bool isActive_ = false;
	float durationTimer_ = 0.0f;
	const float kDuration_ = 6.0f;      // 効果時間（6秒）
	const float kSpeedMultiplier_ = 1.8f; // 1.8倍速
};