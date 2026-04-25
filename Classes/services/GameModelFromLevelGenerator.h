#ifndef __GAME_MODEL_FROM_LEVEL_GENERATOR_H__
#define __GAME_MODEL_FROM_LEVEL_GENERATOR_H__

#include "configs/models/LevelConfig.h"
#include "models/GameModel.h"

/**
 * @brief 关卡配置转运行时模型服务。
 * @details 将静态 LevelConfig 数据转换为可直接参与游戏逻辑的
 * GameModel 运行时数据结构。
 */
class GameModelFromLevelGenerator
{
public:
    /**
     * @brief 根据关卡配置生成运行时游戏模型。
     * @param levelConfig 输入的静态关卡配置。
     * @param outGameModel 输出参数，接收生成后的运行时模型。
     * @return true 生成成功；false 输入无效或生成失败。
     */
    bool generateGameModel(const LevelConfig& levelConfig, GameModel* outGameModel) const;
};

#endif // __GAME_MODEL_FROM_LEVEL_GENERATOR_H__