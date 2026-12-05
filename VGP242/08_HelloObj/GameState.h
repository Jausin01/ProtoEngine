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
	

	// object data
	ProtoEngine::Graphics::MeshBuffer mMeshBuffer; // what are we going to render
	ProtoEngine::Graphics::TextureId mMeshTextureId; // wwhat id of texture are we using 


	// shader objects
	
	ProtoEngine::Graphics::ConstantBuffer mTransformBuffer; // position data sent to gpu
	ProtoEngine::Graphics::VertexShader mVertexShader; // what vertex shader function are we using ("VS" in .fx file)
	ProtoEngine::Graphics::PixelShader mPixelShader; // what pixel function are we using ("PS" in .fx file)
	ProtoEngine::Graphics::Sampler mSampler; // how do we read pixel data from a texture 
	
	// extra info
	ProtoEngine::Math::Vector3 mPos;
	float mRotation = 0.0f;

	ProtoEngine::Graphics::RenderTarget mRenderTarget;
};