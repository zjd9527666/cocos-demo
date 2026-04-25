#include "CardGameScene.h"
#include "views/GameView.h"

USING_NS_CC;

Scene* CardGameScene::createScene()
{
    return CardGameScene::create();
}

bool CardGameScene::init()
{
    if (!Scene::init())
    {
        return false;
    }

    _gameView = 0;

    bool ok = _gameController.initFromLevelFile("configs/level_1.json");
    if (!ok)
    {
        ok = _gameController.initDemoData(); // 配置失败时兜底
    }
    if (!ok)
    {
        return false;
    }

    GameViewCallbacks callbacks;
    callbacks.onCardClicked = std::bind(
        &GameController::handleCardClick,
        &_gameController,
        std::placeholders::_1,
        std::placeholders::_2);
    callbacks.onUndoClicked = std::bind(
        &GameController::handleUndoClick,
        &_gameController,
        std::placeholders::_1);

    _gameView = GameView::createGameView(&_gameController.getGameModel(), callbacks);
    if (!_gameView)
    {
        return false;
    }

    this->addChild(_gameView);
    return true;
}