#ifndef __DEMO_GAME_MODEL_BUILDER_H__
#define __DEMO_GAME_MODEL_BUILDER_H__

#include "models/GameModel.h"

/**
 * @brief 演示对局模型构建服务。
 * @details 负责生成本地调试演示数据，不参与线上关卡解析流程。
 * 该服务为无状态实现，用于降低 GameController 的数据构建职责。
 */
class DemoGameModelBuilder
{
public:
    /**
     * @brief 构建一份可直接运行的演示 GameModel。
     * @param outGameModel 输出参数，接收构建结果。
     * @return true 构建成功；false 输出参数为空。
     */
    static bool build(GameModel* outGameModel);
};

#endif // __DEMO_GAME_MODEL_BUILDER_H__
