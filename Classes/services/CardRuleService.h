#ifndef __CARD_RULE_SERVICE_H__
#define __CARD_RULE_SERVICE_H__

#include "models/CardModel.h"

/**
 * @brief 卡牌规则服务类（无状态）。
 * @details 提供可复用的卡牌规则判断逻辑，不持有运行时数据状态。
 */
class CardRuleService
{
public:
    /**
     * @brief 判断候选卡牌是否可与当前顶部牌匹配。
     * @param trayFace 当前顶部牌点数。
     * @param candidateFace 候选卡牌点数。
     * @return true 点数满足差值为 1 的匹配规则；false 不满足。
     */
    static bool canMatch(CardFaceType trayFace, CardFaceType candidateFace);
};

#endif // __CARD_RULE_SERVICE_H__