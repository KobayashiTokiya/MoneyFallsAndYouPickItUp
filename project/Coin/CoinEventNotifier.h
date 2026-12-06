#pragma once
#include <vector>
#include <algorithm>
#include "ICoinObserver.h"

class CoinEventNotifier
{
public:
	// オブザーバー（監視者）を登録する
	void AddObserver(ICoinObserver* observer)
	{
		if (observer)
		{
			observers_.push_back(observer);
		}
	}

	// オブザーバーを解除する
	void RemoveObserver(ICoinObserver* observer)
	{
		observers_.erase(
			std::remove(observers_.begin(), observers_.end(), observer),
			observers_.end()
		);
	}

	// コイン回収イベントを全オブザーバーに通知する
	void NotifyCoinCollected(const Vector3& effectPos, int baseScore, int scoreMultiplier)
	{
		for (auto* observer : observers_)
		{
			observer->OnCoinCollected(effectPos, baseScore, scoreMultiplier);
		}
	}

	// コイン弾きイベントを全オブザーバーに通知する
	void NotifyCoinBounced(const Vector3& bouncePos, const Vector3& bounceDir)
	{
		for (auto* observer : observers_)
		{
			observer->OnCoinBounced(bouncePos, bounceDir);
		}
	}

private:
	std::vector<ICoinObserver*> observers_;
};