#include "GameManager.h"
#include "IScene.h"
#include "TitleScene.h"
#include "StageScene.h"
#include "ClearScene.h"
#include <Novice.h>
#include <cstring>

GameManager::GameManager() {
    sceneArr_[0] = std::make_unique<TitleScene>();
    sceneArr_[1] = std::make_unique<StageScene>();
    sceneArr_[2] = std::make_unique<ClearScene>();

    currentSceneNo_ = 0;
    prevSceneNo_ = -1;

    sceneArr_[currentSceneNo_]->Initialize();
}

GameManager::~GameManager() {}

int GameManager::Run() {
    char keys[256] = { 0 };
    char preKeys[256] = { 0 };

    while (Novice::ProcessMessage() == 0) {
        Novice::BeginFrame();
        memcpy(preKeys, keys, 256);
        Novice::GetHitKeyStateAll(keys);

        sceneArr_[currentSceneNo_]->Update(keys, preKeys);

        if (currentSceneNo_ != sceneArr_[currentSceneNo_]->GetSceneNo()) {
            prevSceneNo_ = currentSceneNo_;
            currentSceneNo_ = sceneArr_[currentSceneNo_]->GetSceneNo();
            sceneArr_[currentSceneNo_]->Initialize();
        }

        sceneArr_[currentSceneNo_]->Draw();

        Novice::EndFrame();

        if (keys[DIK_ESCAPE]) break;
    }
    return 0;
}
