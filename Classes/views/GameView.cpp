#include "views/GameView.h"

USING_NS_CC;

GameView::GameView()
    : _model(0)
    , _playfieldArea(0)
    , _stackArea(0)
    , _titleLabel(0)
{
}

GameView::~GameView()
{
}

GameView* GameView::createGameView(const GameModel* model, const GameViewCallbacks& callbacks)
{
    GameView* ret = new (std::nothrow) GameView();
    if (ret && ret->_initGameView(model, callbacks))
    {
        ret->autorelease();
        return ret;
    }
    CC_SAFE_DELETE(ret);
    return 0;
}

bool GameView::_initGameView(const GameModel* model, const GameViewCallbacks& callbacks)
{
    if (!Layer::init())
    {
        return false;
    }

    _model = model;
    if (!_model)
    {
        return false;
    }
    _callbacks = callbacks;
    if (!_callbacks.onCardClicked || !_callbacks.onUndoClicked)
    {
        return false;
    }

    _createBaseUi();
    _createCardViewsFromModel();
    _refreshByModel();

    return true;
}

void GameView::_createBaseUi()
{
    Size visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();

    LayerColor* bg = LayerColor::create(Color4B(20, 100, 40, 255));
    this->addChild(bg, 0);

    _playfieldArea = LayerColor::create(Color4B(30, 130, 60, 255), 1080, 1500);
    _playfieldArea->setIgnoreAnchorPointForPosition(false);
    _playfieldArea->setAnchorPoint(Vec2(0.5f, 0.5f));
    _playfieldArea->setPosition(Vec2(origin.x + visibleSize.width * 0.5f, origin.y + 580.0f + 750.0f));
    this->addChild(_playfieldArea, 1);

    _stackArea = LayerColor::create(Color4B(15, 80, 35, 255), 1080, 580);
    _stackArea->setIgnoreAnchorPointForPosition(false);
    _stackArea->setAnchorPoint(Vec2(0.5f, 0.5f));
    _stackArea->setPosition(Vec2(origin.x + visibleSize.width * 0.5f, origin.y + 290.0f));
    this->addChild(_stackArea, 1);

    //_titleLabel = Label::createWithSystemFont("Card Demo - Step3", "Arial", 48);
    //_titleLabel->setPosition(Vec2(origin.x + visibleSize.width * 0.5f, origin.y + visibleSize.height - 60.0f));
    //this->addChild(_titleLabel, 2);

    MenuItemLabel* undoItem = MenuItemLabel::create(
        Label::createWithSystemFont("UNDO", "Arial", 44),
        CC_CALLBACK_1(GameView::_onUndoClicked, this));
    undoItem->setColor(Color3B::YELLOW);

    Menu* menu = Menu::create(undoItem, NULL);
    menu->setPosition(Vec2(origin.x + visibleSize.width - 130.0f, origin.y + 120.0f));
    this->addChild(menu, 10);
}

void GameView::_createCardViewsFromModel()
{
    if (!_model)
    {
        return;
    }

    std::size_t i = 0;
    for (i = 0; i < _model->allCards.size(); ++i)
    {
        const CardModel& card = _model->allCards[i];

        CardView* cardView = CardView::createCardView(card.cardId, card.face, card.suit);
        if (!cardView)
        {
            continue;
        }
        cardView->setPosition(card.position);
        cardView->setCardClickCallback(CC_CALLBACK_1(GameView::_onCardClicked, this));

        this->addChild(cardView, 5);
        _cardViewMap[card.cardId] = cardView;
    }
}

void GameView::_refreshByModel()
{
    if (!_model)
    {
        return;
    }

    const GameModel& model = *_model;
    int stackTopId = _getStackTopCardId();

    std::map<int, CardView*>::iterator it = _cardViewMap.begin();
    for (; it != _cardViewMap.end(); ++it)
    {
        _refreshCardViewByModel(it->first, it->second, model, stackTopId);
    }
}

void GameView::_refreshCardViewByModel(int cardId, CardView* cardView, const GameModel& model, int stackTopId)
{
    if (!cardView)
    {
        return;
    }

    const CardModel* cardModel = model.findCardById(cardId);
    if (!cardModel)
    {
        cardView->setVisible(false);
        return;
    }

    cardView->setPosition(cardModel->position);
    cardView->setCardData(cardModel->face, cardModel->suit);

    bool visible = false;
    bool clickable = false;
    bool isTop = false;
    _resolveCardDisplayState(cardModel, cardId, stackTopId, model, &visible, &clickable, &isTop);

    cardView->setAsTop(isTop);
    cardView->setVisible(visible);
    cardView->setClickable(clickable);
}

void GameView::_resolveCardDisplayState(
    const CardModel* cardModel,
    int cardId,
    int stackTopId,
    const GameModel& model,
    bool* outVisible,
    bool* outClickable,
    bool* outIsTop) const
{
    if (!cardModel || !outVisible || !outClickable || !outIsTop)
    {
        return;
    }

    if (cardId == model.topCardId)
    {
        *outVisible = true;
        *outClickable = false;
        *outIsTop = true;
        return;
    }

    *outIsTop = false;

    if (cardModel->isPlayfieldCard)
    {
        *outVisible = true;
        *outClickable = true;
        return;
    }

    if (cardId == stackTopId)
    {
        *outVisible = true;
        *outClickable = true;
        return;
    }

    *outVisible = false;
    *outClickable = false;
}

void GameView::_onCardClicked(int cardId)
{
    if (!_callbacks.onCardClicked)
    {
        return;
    }

    UndoRecordModel record;
    bool handled = _callbacks.onCardClicked(cardId, &record);
    if (handled)
    {
        _playForwardAnimation(record);
    }
}

void GameView::_onUndoClicked(Ref* sender)
{
    CC_UNUSED_PARAM(sender);

    if (!_callbacks.onUndoClicked)
    {
        return;
    }

    UndoRecordModel record;
    bool ok = _callbacks.onUndoClicked(&record);
    if (ok)
    {
        _playUndoAnimation(record);
    }
}

void GameView::_playForwardAnimation(const UndoRecordModel& record)
{
    CardView* movedCardView = _getCardView(record.movedCardId);
    if (!movedCardView)
    {
        _refreshByModel();
        return;
    }

    movedCardView->stopAllActions();
    ActionInterval* move = MoveTo::create(0.2f, record.movedToPos);
    CallFunc* endCall = CallFunc::create(CC_CALLBACK_0(GameView::_refreshByModel, this));
    movedCardView->runAction(Sequence::create(move, endCall, NULL));
}

void GameView::_playUndoAnimation(const UndoRecordModel& record)
{
    CardView* movedCardView = _getCardView(record.movedCardId);
    if (!movedCardView)
    {
        _refreshByModel();
        return;
    }

    movedCardView->stopAllActions();
    ActionInterval* move = MoveTo::create(0.2f, record.movedFromPos);
    CallFunc* endCall = CallFunc::create(CC_CALLBACK_0(GameView::_refreshByModel, this));
    movedCardView->runAction(Sequence::create(move, endCall, NULL));
}

int GameView::_getStackTopCardId() const
{
    if (!_model)
    {
        return -1;
    }

    if (_model->stackCards.empty())
    {
        return -1;
    }

    const CardModel& top = _model->stackCards.back();
    return top.cardId;
}

CardView* GameView::_getCardView(int cardId) const
{
    std::map<int, CardView*>::const_iterator it = _cardViewMap.find(cardId);
    if (it == _cardViewMap.end())
    {
        return 0;
    }
    return it->second;
}
