#include "PlayerInputHandler.h"
#include "PlayerCommands.h"
#include "Input.h"

std::vector<std::unique_ptr<ICommand>> PlayerInputHandler::HandleInput()
{
	std::vector<std::unique_ptr<ICommand>> commands;
	Input* input = Input::GetInstance();

	if (input->PushKey(DIK_LSHIFT) || input->PushKey(DIK_RSHIFT))
	{
		commands.push_back(std::make_unique<DashCommand>());
	}
	if (input->PushKey(DIK_W))
	{
		commands.push_back(std::make_unique<MoveCommand>(Vector3{ 0.0f, 0.0f, 1.0f }));
	}
	if (input->PushKey(DIK_A))
	{
		commands.push_back(std::make_unique<MoveCommand>(Vector3{ -1.0f, 0.0f, 0.0f }));
	}
	if (input->PushKey(DIK_S))
	{
		commands.push_back(std::make_unique<MoveCommand>(Vector3{ 0.0f, 0.0f, -1.0f }));
	}
	if (input->PushKey(DIK_D))
	{
		commands.push_back(std::make_unique<MoveCommand>(Vector3{ 1.0f, 0.0f, 0.0f }));
	}
	if (input->TriggerKey(DIK_SPACE))
	{
		commands.push_back(std::make_unique<JumpCommand>());
	}

	return commands;
}