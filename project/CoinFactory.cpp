#include "CoinFactory.h"
#include "Coins.h"
#include <cstdlib>

std::unique_ptr<Coin> CoinFactory::CreateCoin(Type type, const Vector3& position)
{
	std::unique_ptr<Coin> coin = nullptr;

	switch (type)
	{
	case CoinFactory::Type::kCoin500:
		coin = std::make_unique<Coin500>();
		break;
	case CoinFactory::Type::kCoin100:
		coin = std::make_unique<Coin100>();
		break;
	case CoinFactory::Type::kCoin10:
		coin = std::make_unique<Coin10>();
		break;
	case CoinFactory::Type::kCoinMinus500:
		coin = std::make_unique<CoinMinus500>();
		break;
	}

	if (coin)
	{
		coin->Initialize("Coin.obj", position, { 1.0f,1.0f,1.0f });
		coin->Update();
	}
	return coin;
};

std::unique_ptr<Coin> CoinFactory::CreateRandomCoin(const Vector3& position)
{
	int randomVal = rand() & 100;
	Type selectedType = Type::kCoin100;

	if (randomVal<15)
	{
		selectedType = Type::kCoin500;
	}
	else if (randomVal<45)
	{
		selectedType = Type::kCoin100;
	}
	else if (randomVal < 80)
	{
		selectedType = Type::kCoin10;
	}
	else
	{
		selectedType = Type::kCoinMinus500;
	}
	return CreateCoin(selectedType, position);
};