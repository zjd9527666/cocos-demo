#ifndef __CARD_VIEW_H__
#define __CARD_VIEW_H__

#include <functional>
#include "cocos2d.h"
#include "models/CardModel.h"

/**
 * @brief 单张卡牌视图组件。
 * @details 负责展示单张卡牌并接收触摸输入，通过回调上抛点击事件。
 * 该类仅处理表现层逻辑，不负责业务规则判断。
 */
class CardView : public cocos2d::Layer
{
public:
    /**
     * @brief 创建卡牌视图节点。
     * @param cardId 卡牌唯一 ID。
     * @param face 卡牌初始点数。
     * @param suit 卡牌初始花色。
     * @return 创建成功返回 CardView 指针；失败返回空指针。
     */
    static CardView* createCardView(int cardId, CardFaceType face, CardSuitType suit);

    /**
     * @brief 更新卡牌数据并刷新显示。
     * @param face 新的卡牌点数。
     * @param suit 新的卡牌花色。
     */
    void setCardData(CardFaceType face, CardSuitType suit);
    /**
     * @brief 设置卡牌点击回调。
     * @param callback 点击后触发的回调，参数为卡牌 ID。
     */
    void setCardClickCallback(const std::function<void(int)>& callback);
    /**
     * @brief 设置卡牌是否可点击。
     * @param clickable true 可点击；false 不可点击。
     */
    void setClickable(bool clickable);
    /**
     * @brief 设置是否以顶部牌样式显示。
     * @param isTop true 使用顶部牌高亮样式；false 使用普通样式。
     */
    void setAsTop(bool isTop);

    /**
     * @brief 获取当前视图绑定的卡牌 ID。
     * @return 卡牌 ID。
     */
    int getCardId() const;

private:
    CardView();
    virtual ~CardView();

    bool _initCardView(int cardId, CardFaceType face, CardSuitType suit);
    bool _initCardBackground();
    void _initCardFaceSprites();
    void _initTouchListener();
    void _refreshVisual();
    void _applyCardTextures(bool isRed);
    void _updateSpriteScales(const cocos2d::Size& cardSize);
    void _updateSpritePositions(const cocos2d::Size& cardSize);
    bool _isRedSuit(CardSuitType suit) const;
    std::string _getFaceToken(CardFaceType face) const;
    std::string _getSuitImagePath(CardSuitType suit) const;
    std::string _getNumberImagePath(bool isBig, bool isRed, CardFaceType face) const;

    bool _onTouchBegan(cocos2d::Touch* touch, cocos2d::Event* event);
    void _onTouchEnded(cocos2d::Touch* touch, cocos2d::Event* event);

private:
    /** @brief 当前视图绑定的卡牌唯一 ID。 */
    int _cardId;
    /** @brief 当前显示的卡牌点数。 */
    CardFaceType _face;
    /** @brief 当前显示的卡牌花色。 */
    CardSuitType _suit;
    /** @brief 当前是否响应点击输入。 */
    bool _clickable;

    /** @brief 卡牌底图精灵。 */
    cocos2d::Sprite* _cardBg;
    /** @brief 左上角小点数字体精灵。 */
    cocos2d::Sprite* _smallNumTopLeft;
    /** @brief 左上角花色精灵。 */
    cocos2d::Sprite* _smallSuitTopLeft;
    /** @brief 中间大点数字体精灵。 */
    cocos2d::Sprite* _bigNumCenter;
    /** @brief 中间花色精灵（可按资源风格隐藏）。 */
    cocos2d::Sprite* _suitCenter;

    /** @brief 单点触摸监听器。 */
    cocos2d::EventListenerTouchOneByOne* _touchListener;
    /** @brief 点击事件回调，参数为卡牌 ID。 */
    std::function<void(int)> _onCardClick;
};

#endif // __CARD_VIEW_H__