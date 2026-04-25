#ifndef __CARD_MODEL_H__
#define __CARD_MODEL_H__

#include "cocos2d.h"
#include "json/document.h"

/**
 * @brief 卡牌花色枚举。
 */
enum CardSuitType
{
    CST_NONE = -1,
    CST_CLUBS,
    CST_DIAMONDS,
    CST_HEARTS,
    CST_SPADES,
    CST_NUM_CARD_SUIT_TYPES
};

/**
 * @brief 卡牌点数枚举。
 */
enum CardFaceType
{
    CFT_NONE = -1,
    CFT_ACE = 0,
    CFT_TWO,
    CFT_THREE,
    CFT_FOUR,
    CFT_FIVE,
    CFT_SIX,
    CFT_SEVEN,
    CFT_EIGHT,
    CFT_NINE,
    CFT_TEN,
    CFT_JACK,
    CFT_QUEEN,
    CFT_KING,
    CFT_NUM_CARD_FACE_TYPES
};

/**
 * @brief 运行时卡牌数据结构。
 * @details 存储卡牌唯一标识、点数花色、运行时位置及状态标记，
 * 作为控制器与视图共享的卡牌基础数据模型。
 */
struct CardModel
{
    /** @brief 当前对局中的卡牌唯一 ID。 */
    int cardId;
    /** @brief 卡牌点数（A、2...K）。 */
    CardFaceType face;
    /** @brief 卡牌花色（梅花/方块/红桃/黑桃）。 */
    CardSuitType suit;
    /** @brief 卡牌当前世界坐标（场景坐标）。 */
    cocos2d::Vec2 position;
    /** @brief 是否为翻开可操作状态。 */
    bool isOpen;
    /** @brief 是否已从主牌区移除。 */
    bool isRemoved;
    /** @brief 是否属于主牌区卡牌（否则为牌堆/顶部牌区域卡牌）。 */
    bool isPlayfieldCard;

    /**
     * @brief 将当前卡牌序列化为 JSON 对象。
     * @param outValue 输出 JSON 节点，要求为对象类型。
     * @param allocator RapidJSON 分配器。
     * @return true 序列化成功；false 参数非法。
     */
    bool toJson(rapidjson::Value* outValue, rapidjson::Document::AllocatorType& allocator) const;
    /**
     * @brief 从 JSON 对象反序列化卡牌数据。
     * @param inValue 输入 JSON 节点。
     * @param outCard 输出参数，接收反序列化结果。
     * @return true 反序列化成功；false 数据缺失或类型不合法。
     */
    static bool fromJson(const rapidjson::Value& inValue, CardModel* outCard);

    CardModel()
        : cardId(-1)
        , face(CFT_NONE)
        , suit(CST_NONE)
        , position(cocos2d::Vec2::ZERO)
        , isOpen(true)
        , isRemoved(false)
        , isPlayfieldCard(false)
    {
    }
};

#endif // __CARD_MODEL_H__