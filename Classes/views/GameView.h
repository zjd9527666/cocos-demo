#ifndef __GAME_VIEW_H__
#define __GAME_VIEW_H__

#include <functional>
#include <map>
#include "cocos2d.h"
#include "models/GameModel.h"
#include "models/UndoModel.h"
#include "views/CardView.h"

/**
 * @brief 游戏视图输入回调集合。
 * @details 由外部控制器注入，用于将用户操作转发给业务层。
 */
struct GameViewCallbacks
{
    /** @brief 卡牌点击回调，参数为 cardId 和动画记录输出。 */
    std::function<bool(int, UndoRecordModel*)> onCardClicked;
    /** @brief 回退按钮点击回调，参数为回退动画记录输出。 */
    std::function<bool(UndoRecordModel*)> onUndoClicked;
};

/**
 * @brief 游戏主界面视图层。
 * @details 负责搭建游戏 UI、维护卡牌视图节点、捕获用户输入并转发给控制器，
 * 同时执行正向动画与回退动画表现。
 */
class GameView : public cocos2d::Layer
{
public:
    /**
     * @brief 创建并初始化游戏视图。
     * @param model 外部注入的只读游戏模型指针。
     * @param callbacks 外部注入的交互回调集合。
     * @return 创建成功返回 GameView 指针；失败返回空指针。
     */
    static GameView* createGameView(const GameModel* model, const GameViewCallbacks& callbacks);

private:
    GameView();
    virtual ~GameView();

    bool _initGameView(const GameModel* model, const GameViewCallbacks& callbacks);

    void _createBaseUi();
    void _createCardViewsFromModel();
    void _refreshByModel();
    void _refreshCardViewByModel(int cardId, CardView* cardView, const GameModel& model, int stackTopId);
    void _resolveCardDisplayState(
        const CardModel* cardModel,
        int cardId,
        int stackTopId,
        const GameModel& model,
        bool* outVisible,
        bool* outClickable,
        bool* outIsTop) const;

    void _onCardClicked(int cardId);
    void _onUndoClicked(cocos2d::Ref* sender);

    void _playForwardAnimation(const UndoRecordModel& record);
    void _playUndoAnimation(const UndoRecordModel& record);

    int _getStackTopCardId() const;
    CardView* _getCardView(int cardId) const;

private:
    /** @brief 只读游戏模型指针，用于刷新界面显示。 */
    const GameModel* _model;
    /** @brief 交互回调集合，用于与控制器通信。 */
    GameViewCallbacks _callbacks;
    /** @brief 主牌区背景层节点。 */
    cocos2d::LayerColor* _playfieldArea;
    /** @brief 牌堆/顶部牌区域背景层节点。 */
    cocos2d::LayerColor* _stackArea;
    /** @brief 顶部标题文本。 */
    cocos2d::Label* _titleLabel;

    /** @brief 卡牌视图映射表，key 为 cardId，value 为 CardView 指针。 */
    std::map<int, CardView*> _cardViewMap;
};

#endif // __GAME_VIEW_H__