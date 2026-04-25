#ifndef __GAME_MODEL_H__
#define __GAME_MODEL_H__

#include <string>
#include <vector>
#include "CardModel.h"

/**
 * @brief 游戏运行时数据模型。
 * @details 统一维护对局中的卡牌集合与关键状态指针（如当前顶部牌），
 * 只负责数据组织，不包含视图展示逻辑。
 */
class GameModel
{
public:
    /** @brief 构造空的游戏模型并设置默认状态。 */
    GameModel();

    /** @brief 重置模型到初始空状态。 */
    void reset();

    /** @brief 当前顶部牌（底牌）对应的卡牌 ID。 */
    int topCardId;

    /** @brief 主牌区卡牌集合。 */
    std::vector<CardModel> playfieldCards;
    /** @brief 备用牌堆集合（vector 尾部为栈顶）。 */
    std::vector<CardModel> stackCards;
    /** @brief 全量卡牌索引集合，用于按 ID 查找与状态同步。 */
    std::vector<CardModel> allCards;

    /**
     * @brief 根据卡牌 ID 查找可写卡牌数据。
     * @param cardId 目标卡牌 ID。
     * @return 找到时返回卡牌指针；未找到返回空指针。
     */
    CardModel* findCardById(int cardId);
    /**
     * @brief 根据卡牌 ID 查找只读卡牌数据。
     * @param cardId 目标卡牌 ID。
     * @return 找到时返回常量卡牌指针；未找到返回空指针。
     */
    const CardModel* findCardById(int cardId) const;

    /**
     * @brief 从主牌区集合中移除指定卡牌。
     * @param cardId 目标卡牌 ID。
     * @return true 移除成功；false 未找到目标卡牌。
     */
    bool removePlayfieldCard(int cardId);
    /**
     * @brief 从备用牌堆弹出顶部卡牌 ID。
     * @param outCardId 可选输出参数，用于接收弹出的卡牌 ID。
     * @return true 牌堆非空且弹出成功；false 牌堆为空。
     */
    bool popStackTop(int* outCardId);

    /**
     * @brief 将游戏模型序列化为 JSON 字符串。
     * @param outJson 输出参数，接收序列化后的 JSON 字符串。
     * @return true 序列化成功；false 参数非法或序列化失败。
     */
    bool toJsonString(std::string* outJson) const;
    /**
     * @brief 从 JSON 字符串反序列化并覆盖当前模型。
     * @param json 输入 JSON 字符串。
     * @return true 反序列化成功；false 字符串无效或字段非法。
     */
    bool fromJsonString(const std::string& json);
};

#endif // __GAME_MODEL_H__