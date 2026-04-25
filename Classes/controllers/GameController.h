#ifndef __GAME_CONTROLLER_H__
#define __GAME_CONTROLLER_H__

#include <string>
#include "models/GameModel.h"
#include "models/UndoModel.h"
#include "managers/UndoManager.h"
#include "configs/loaders/LevelConfigLoader.h"
#include "services/GameModelFromLevelGenerator.h"

/**
 * @brief 游戏主控制器。
 * @details 协调配置加载、模型更新、卡牌匹配、抽牌与回退等核心流程，
 * 作为视图输入事件与数据模型之间的桥梁。
 */
class GameController
{
public:
    /** @brief 构造控制器，创建默认空运行时状态。 */
    GameController();

    /**
     * @brief 使用内置演示数据初始化游戏状态。
     * @return true 初始化成功；false 初始化失败。
     */
    bool initDemoData();
    /**
     * @brief 从关卡配置文件初始化游戏状态。
     * @param levelFile 位于 Resources 下的关卡 JSON 相对路径。
     * @return true 加载并转换成功；false 加载或转换失败。
     */
    bool initFromLevelFile(const std::string& levelFile);

    /**
     * @brief 获取只读的当前游戏模型。
     * @return 当前 GameModel 的常量引用。
     */
    const GameModel& getGameModel() const;

    /**
     * @brief 统一处理卡牌点击输入。
     * @param cardId 被点击卡牌 ID。
     * @param outAnimRecord 可选输出参数，返回正向动画记录。
     * @return true 点击被业务层接受并完成状态更新；false 点击无效。
     */
    bool handleCardClick(int cardId, UndoRecordModel* outAnimRecord);
    /**
     * @brief 统一处理回退按钮点击输入。
     * @param outUndoRecord 可选输出参数，返回回退动画记录。
     * @return true 回退成功；false 无可回退操作。
     */
    bool handleUndoClick(UndoRecordModel* outUndoRecord);

    /**
     * @brief 处理主牌区卡牌点击事件。
     * @param cardId 被点击的主牌区卡牌 ID。
     * @param outAnimRecord 可选输出参数，返回用于正向动画/回退的数据记录。
     * @return true 操作被接受且模型更新成功；false 规则不满足或状态异常。
     */
    bool onPlayfieldCardClicked(int cardId, UndoRecordModel* outAnimRecord);
    /**
     * @brief 从备用牌堆抽取顶部卡牌并替换当前顶部牌。
     * @param outAnimRecord 可选输出参数，返回用于正向动画/回退的数据记录。
     * @return true 抽牌成功并完成状态更新；false 牌堆为空或状态异常。
     */
    bool onDrawFromStack(UndoRecordModel* outAnimRecord);

    /**
     * @brief 判断当前是否存在可回退操作。
     * @return true 存在可回退记录；false 无可回退记录。
     */
    bool canUndo() const;
    /**
     * @brief 回退最近一次有效操作。
     * @param outUndoRecord 可选输出参数，返回用于反向动画的回退记录。
     * @return true 回退成功；false 当前没有可回退记录。
     */
    bool undoLast(UndoRecordModel* outUndoRecord);

private:
    /** @brief 运行时游戏模型，保存所有可变业务状态。 */
    GameModel _gameModel;
    /** @brief 回退管理器，以栈结构维护回退历史。 */
    UndoManager _undoManager;

    /** @brief 关卡配置加载器，用于读取静态配置文件。 */
    LevelConfigLoader _levelConfigLoader;
    /** @brief 模型生成服务，用于将静态配置转换为运行时模型。 */
    GameModelFromLevelGenerator _modelGenerator;
};

#endif // __GAME_CONTROLLER_H__