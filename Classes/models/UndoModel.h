#ifndef __UNDO_MODEL_H__
#define __UNDO_MODEL_H__

#include "cocos2d.h"
#include "json/document.h"

/**
 * @brief 回退操作类型枚举。
 */
enum UndoOpType
{
    UOT_NONE = 0,
    UOT_STACK_TO_TRAY,      // 从备用牌堆抽牌到顶部牌区域。
    UOT_PLAYFIELD_TO_TRAY   // 主牌区卡牌匹配后移动到顶部牌区域。
};

/**
 * @brief 单次回退记录数据模型。
 * @details 记录一次有效操作的关键状态，用于执行回退逻辑与反向动画。
 */
struct UndoRecordModel
{
    /** @brief 本记录对应的回退操作类型。 */
    UndoOpType opType;
    /** @brief 原操作中发生位移的卡牌 ID。 */
    int movedCardId;
    /** @brief 原操作执行前的顶部牌 ID。 */
    int prevTopCardId;
    /** @brief 原操作执行前的位置。 */
    cocos2d::Vec2 movedFromPos;
    /** @brief 原操作执行后的目标位置。 */
    cocos2d::Vec2 movedToPos;

    /**
     * @brief 将回退记录序列化为 JSON 对象。
     * @param outValue 输出 JSON 节点。
     * @param allocator RapidJSON 分配器。
     * @return true 序列化成功；false 参数非法。
     */
    bool toJson(rapidjson::Value* outValue, rapidjson::Document::AllocatorType& allocator) const;
    /**
     * @brief 从 JSON 对象反序列化回退记录。
     * @param inValue 输入 JSON 节点。
     * @param outRecord 输出参数，接收反序列化结果。
     * @return true 反序列化成功；false 数据非法。
     */
    static bool fromJson(const rapidjson::Value& inValue, UndoRecordModel* outRecord);

    UndoRecordModel()
        : opType(UOT_NONE)
        , movedCardId(-1)
        , prevTopCardId(-1)
        , movedFromPos(cocos2d::Vec2::ZERO)
        , movedToPos(cocos2d::Vec2::ZERO)
    {
    }
};

#endif // __UNDO_MODEL_H__