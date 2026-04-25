#ifndef __CARD_GAME_SCENE_H__
#define __CARD_GAME_SCENE_H__

#include "cocos2d.h"
#include "controllers/GameController.h"

class GameView;

/**
 * @brief 纸牌游戏主场景类。
 * @details 负责创建并持有游戏控制器与主视图，作为从 AppDelegate
 * 启动后的首个业务场景使用。
 */
class CardGameScene : public cocos2d::Scene
{
public:
    /**
     * @brief 创建场景实例。
     * @return 新创建的场景对象指针。
     */
    static cocos2d::Scene* createScene();
    /**
     * @brief 初始化场景节点与游戏模块。
     * @return true 初始化成功；false 初始化失败。
     */
    virtual bool init();
    /** @brief Cocos2d-x 标准工厂宏。 */
    CREATE_FUNC(CardGameScene);

private:
    /** @brief 游戏控制器，负责规则处理与模型状态更新。 */
    GameController _gameController;
    /** @brief 游戏主视图对象，挂载在当前场景。 */
    GameView* _gameView;
};

#endif // __CARD_GAME_SCENE_H__