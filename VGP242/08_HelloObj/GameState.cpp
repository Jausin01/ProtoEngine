#include "GameState.h"

using namespace ProtoEngine;
using namespace ProtoEngine::Input;
using namespace ProtoEngine::Graphics;


void GameState::Initialize()
{
	mCamera.SetPosition({ 0.0f, 1.0f, -3.0f });
	mCamera.SetLookAt({ 0.0f, 0.0f, 0.0f });

	// load model data
	MeshPX mesh = MeshBuilder::CreateOBJPX(L"../../Assets/Models/Trex/trex.obj", 1.0f);
	mMeshBuffer.Initialize(mesh);
	mMeshTextureId = TextureManager::Get()->LoadTexture(L"../../Assets/Models/Trex/trex_diff.png", false);

	// load shader data
	mTransformBuffer.Initialize(sizeof(Math::Matrix4));

	std::filesystem::path shaderFile = L"../../Assets/Shaders/DoTexture.fx";
	mVertexShader.Initialize<VertexPX>(shaderFile);
	mPixelShader.Initialize(shaderFile);
	mSampler.Initialize(Sampler::Filter::Linear, Sampler::AddressMode::Wrap);

	//render target stuff
	const uint32_t size = 4096;
	mRenderTarget.Initialize(size, size, RenderTarget::Format::RGBA_U8);

}

void GameState::Terminate()
{
	mSampler.Terminate();
	mPixelShader.Terminate();
	mVertexShader.Terminate();
	mTransformBuffer.Terminate();
	TextureManager::Get()->ReleaseTexture(mMeshTextureId);
	mMeshBuffer.Terminate();
}

void GameState::Update(float deltaTime)
{
	UpdateCamera(deltaTime);
}

void GameState::Render()
{
	// begin render
	mVertexShader.Bind();
	mPixelShader.Bind();
	mTransformBuffer.BindVS(0);
	mSampler.BindPS(0);

	// pre render prep
	// world matrxit = matRotation * matTranslation 
	Math::Matrix4 matWorld = Math::Matrix4::RotationY(mRotation * Math::Constants::DegToRad) * Math::Matrix4::Translation(mPos);
	Math::Matrix4 matView = mCamera.GetViewMatrix();
	Math::Matrix4 matProj = mCamera.GetProjectionMatrix();
	Math::Matrix4 matFinal = matWorld * matView * matProj;
	Math::Matrix4 wvp = Math::Transpose(matFinal);
	mTransformBuffer.Update(&wvp);

	TextureManager::Get()->BindPS(mMeshTextureId, 0);

	// render
	mMeshBuffer.Render();
}

void GameState::DebugUI()
{
	ImGui::Begin("Debug", nullptr, ImGuiWindowFlags_AlwaysAutoResize);
	ImGui::DragFloat3("MeshPos", &mPos.x);
	ImGui::DragFloat("MeshRot(Deg)", &mRotation);




	ImGui::End();

}

void GameState::UpdateCamera(float deltaTime)
{
	
	InputSystem* input = InputSystem::Get();
	const float moveSpeed = (input->IsKeyDown(KeyCode::LSHIFT)) ? 10.0f : 1.0f;
	const float turnSpeed = 1.0f;

	if (input->IsKeyDown(KeyCode::W))
	{
		mCamera.Walk(moveSpeed * deltaTime);
	}
	if (input->IsKeyDown(KeyCode::S))
	{
		mCamera.Walk(-moveSpeed * deltaTime);
	}
	if (input->IsKeyDown(KeyCode::D))
	{
		mCamera.Strafe(moveSpeed * deltaTime);
	}
	if (input->IsKeyDown(KeyCode::A))
	{
		mCamera.Strafe(-moveSpeed * deltaTime);
	}
	if (input->IsKeyDown(KeyCode::E))
	{
		mCamera.Rise(moveSpeed * deltaTime);
	}
	if (input->IsKeyDown(KeyCode::Q))
	{
		mCamera.Rise(-moveSpeed * deltaTime);
	}
	if (input->IsMouseDown(MouseButton::RBUTTON))
	{
		mCamera.Yaw(input->GetMouseMoveX() * turnSpeed * deltaTime);
		mCamera.Pitch(input->GetMouseMoveY() * turnSpeed * deltaTime);
	}
}