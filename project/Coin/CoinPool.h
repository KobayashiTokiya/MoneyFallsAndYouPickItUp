#pragma once
#include <vector>
#include <memory>
#include <map>
#include "Coin.h"
#include "CoinFactory.h"
#include "Vector.h"

class CoinPool
{
public:
	//最初に各種類のコインをあらかじめ生成
	void Initialize(size_t countPerType = 10);

	//指定した種類のコインをプールから一つ取り出し有効化する
	Coin* SpawnCoin(CoinFactory::Type type, const Vector3& position);

	//ランダムな種類のコインをプールから1つ取り出して有効化する
	Coin* SpawnRandomCoin(const Vector3& position);

	//全コインの更新と描画
	void UpdateAll(float timeScale);
	void DrawAll();

	//現在画面に出ているコイン数を取得
	size_t GetActiveCount()const;

	//当たり判定用に全プールリストを取得
	const std::vector<std::unique_ptr<Coin>>& GetAllCoins()const { return pool_; }

	// 紫のマイナスコイン以外をすべて500円コインに変換する（ゴールドラッシュ用）
	void ConvertPlusCoinsTo500();
private:
	//種類ごとのプールではなく生成済み全リストを保持するリスト
	std::vector<std::unique_ptr<Coin>> pool_;
	//各コインがどの種類かを記録しておく対応表
	std::map<Coin*, CoinFactory::Type> coinTypes_;
};

