#include "GameScene.h"

using namespace KujakuEngine;
using namespace ShapeUtil;

GameScene::~GameScene() {}

void GameScene::Initialize() {

	// カメラ
	// ------------------------------------------
	camera_.Initialize();
	camera_.translation_ = {0.0f, 0.0f, 0.0f};
	debugCamera_.Initialize(camera_.rotation_, camera_.translation_);
	// スカイドーム
	// ------------------------------------------
	modelSkydome_ = std::unique_ptr<Model>(Model::CreateFromOBJ("sky_sphere"));
	skydome_ = std::make_unique<Skydome>();
	skydome_->Initialize(modelSkydome_.get(), &camera_);

	// 調整項目を登録
	RegisterAllVariables();
}

void GameScene::Update() {
	// 調整項目を適応
	ApplyAllVariables();

	// 当たり判定更新
	CheckAllCollisions();

	skydome_->Update();
	UpdateCamera();
}

void GameScene::Draw() {
	Model::PreDraw();
	skydome_->Draw();

}

void GameScene::UpdateCamera() {
#ifdef _DEBUG
	if (Input::GetKeyTrigger(DIK_P)) {
		isActiveDebugCamera_ = !isActiveDebugCamera_;
	}

#endif // _DEBUG

	// カメラの処理
	if (isActiveDebugCamera_) {
		debugCamera_.Update();
		debugCamera_.UpdateViewMatrix();
		camera_.matView = debugCamera_.GetViewMatrix();
		camera_.UpdateProjectionMatrix();
		camera_.TransferConstBuffer();

	} else {
		camera_.UpdateMatrix();
	}
}

void GameScene::ApplyAllVariables() {
}

void GameScene::RegisterAllVariables() {
}

void GameScene::CheckAllCollisions() {
}
