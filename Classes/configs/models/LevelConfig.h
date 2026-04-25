#ifndef __LEVEL_CONFIG_H__
#define __LEVEL_CONFIG_H__

#include <vector>
#include "cocos2d.h"
#include "models/CardModel.h"

/**
 * @brief 关卡配置中的单张卡牌项。
 * @details 描述一张卡牌在关卡中的点数、花色与初始位置，
 * 可用于主牌区或备用牌堆配置列表。
 */
struct CardConfigItem
{
    /** @brief 关卡中配置的卡牌点数。 */
    CardFaceType cardFace;
    /** @brief 关卡中配置的卡牌花色。 */
    CardSuitType cardSuit;
    /** @brief 设计分辨率坐标系下的初始摆放位置。 */
    cocos2d::Vec2 position;

    CardConfigItem()
        : cardFace(CFT_NONE)
        , cardSuit(CST_NONE)
        , position(cocos2d::Vec2::ZERO)
    {
    }
};

/**
 * @brief 静态关卡配置模型。
 * @details 保存从 JSON 解析后的关卡数据，供后续转换为 GameModel 使用。
 */
class LevelConfig
{
public:
    /** @brief 主牌区卡牌配置列表。 */
    std::vector<CardConfigItem> playfield;
    /** @brief 备用牌堆卡牌配置列表。 */
    std::vector<CardConfigItem> stack;

    /**
     * @brief 校验关卡配置的最小完整性。
     * @return true 主牌区与牌堆配置均非空；false 任一配置为空。
     */
    bool isValid() const
    {
        return !playfield.empty() && !stack.empty();
    }
};

#endif // __LEVEL_CONFIG_H__