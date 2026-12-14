#pragma once
#include "LiteEngine.h"

class GameObject
{
public:
	glm::vec2 Position = { 0.0f, 0.0f };
	glm::vec2 Size     = { 50.0f, 50.0f };
	glm::vec2 Velocity = { 0.0f, 0.0f };
	glm::vec4 Color    = { 1.0f, 1.0f, 1.0f, 1.0f };
	bool Active        = true;

	LiteEngine::Ref<LiteEngine::Texture2D> Sprite = nullptr;

	GameObject() {}
	GameObject(glm::vec2 pos, glm::vec2 size, glm::vec4 color = { 1.0f, 1.0f, 1.0f, 1.0f },
		LiteEngine::Ref<LiteEngine::Texture2D> sprite = nullptr);

	virtual void Update(float dt);
	virtual void Draw();
};