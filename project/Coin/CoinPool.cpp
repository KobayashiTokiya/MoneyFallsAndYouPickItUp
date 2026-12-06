#include "CoinPool.h"
#include <cstdlib>

void CoinPool::Initialize(size_t countPerType)
{
	pool_.clear();
	coinTypes_.clear();

	const CoinFactory::Type types[] = {
		CoinFactory::Type::kCoin500,
		CoinFactory::Type::kCoin100,
		CoinFactory::Type::kCoin10,
		CoinFactory::Type::kCoinMinus500
	};

	for (CoinFactory::Type type:types)
	{
		for (size_t i=0; i < countPerType; ++i)
		{
			auto coin = CoinFactory::CreateCoin(type, { 0.0f, -100.0f, 0.0f });
			coin->SetIsDead(true); // 待機状態にする
			coinTypes_[coin.get()] = type;
			pool_.push_back(std::move(coin));
		}
	}
}

Coin* CoinPool::SpawnCoin(CoinFactory::Type type, const Vector3& position)
{
	for(auto& coin: pool_)
	{
		if (coin->IsDead() && coinTypes_[coin.get()] == type)
		{
			coin->Initialize("Coin.obj", position, { 1.0f,1.0f,1.0f });
			coin->Update();
			return coin.get();
		}
	}

	auto newCoin = CoinFactory::CreateCoin(type, position);
	Coin* ptr = newCoin.get();
	coinTypes_[ptr] = type;
	pool_.push_back(std::move(newCoin));
	return ptr;
}

Coin* CoinPool::SpawnRandomCoin(const Vector3& position)
{
	int randomVal = rand() % 100;
	CoinFactory::Type selectedType = CoinFactory::Type::kCoin100;

	if (randomVal < 15)      selectedType = CoinFactory::Type::kCoin500;
	else if (randomVal < 45) selectedType = CoinFactory::Type::kCoin100;
	else if (randomVal < 80) selectedType = CoinFactory::Type::kCoin10;
	else                     selectedType = CoinFactory::Type::kCoinMinus500;

	return SpawnCoin(selectedType, position);
}

void CoinPool::UpdateAll(float timeScale)
{
	for (auto& coin : pool_)
	{
		if (!coin->IsDead())
		{
			coin->Update(timeScale);
		}
	}
}

void CoinPool::DrawAll()
{
	for (auto& coin : pool_)
	{
		if (!coin->IsDead())
		{
			coin->Draw();
		}
	}
}

size_t CoinPool::GetActiveCount() const
{
	size_t count = 0;
	for (const auto& coin : pool_)
	{
		if (!coin->IsDead())
		{
			++count;
		}
	}
	return count;
}