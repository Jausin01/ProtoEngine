#pragma once
#include <ProtoEngine/Inc/ProtoEngine.h>

class GameState : public ProtoEngine::AppState
{
public:
	void Initialize() override;
	void Terminate() override;
	void Update(float deltaTime) override;
	void Render() override;
	void DebugUI() override;

private:
	void UpdateCamera(float deltaTime);

	ProtoEngine::Graphics::Camera mCamera;
};