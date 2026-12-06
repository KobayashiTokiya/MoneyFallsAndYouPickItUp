#pragma once
#include <memory>
#include "Coin.h"
#include "Vector.h"

class CoinFactory
{
public:
	enum class Type
	{
		kCoin500,
		kCoin100,
		kCoin10,
		kCoinMinus500
	};

	static std::unique_ptr<Coin> CreateCoin(Type type, const Vector3& position);

	static std::unique_ptr<Coin> CreateRandomCoin(const Vector3& position);
};