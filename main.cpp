#include <Novice.h>
#include "GameManager.h"

const char kWindowTitle[] = "GC2C_**_***_***";

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
    Novice::Initialize(kWindowTitle, 1280, 720);

    GameManager* gameManager = new GameManager();
    gameManager->Run();
    delete gameManager;

    Novice::Finalize();
    return 0;
}