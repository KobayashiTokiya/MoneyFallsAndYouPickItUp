#pragma once
#include <vector>
#include <memory>
#include "ICommand.h"

class PlayerInputHandler
{
public:
	// 現在のキー入力に応じたコマンド一覧を生成して返す
	std::vector<std::unique_ptr<ICommand>> HandleInput();
};