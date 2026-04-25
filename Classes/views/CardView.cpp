#include "views/CardView.h"

USING_NS_CC;

CardView::CardView()
    : _cardId(-1)
    , _face(CFT_NONE)
    , _suit(CST_NONE)
    , _clickable(false)
    , _cardBg(0)
    , _smallNumTopLeft(0)
    , _smallSuitTopLeft(0)
    , _bigNumCenter(0)
    , _suitCenter(0)
    , _touchListener(0)
{
}

CardView::~CardView()
{
}

CardView* CardView::createCardView(int cardId, CardFaceType face, CardSuitType suit)
{
    CardView* ret = new (std::nothrow) CardView();
    if (ret && ret->_initCardView(cardId, face, suit))
    {
        ret->autorelease();
        return ret;
    }
    CC_SAFE_DELETE(ret);
    return 0;
}

bool CardView::_initCardView(int cardId, CardFaceType face, CardSuitType suit)
{
    if (!Layer::init())
    {
        return false;
    }

    _cardId = cardId;
    _face = face;
    _suit = suit;

    this->setIgnoreAnchorPointForPosition(false);
    this->setAnchorPoint(Vec2(0.5f, 0.5f));

    if (!_initCardBackground())
    {
        return false;
    }

    _initCardFaceSprites();
    _refreshVisual();
    _initTouchListener();

    return true;
}

bool CardView::_initCardBackground()
{
    _cardBg = Sprite::create("card_resources/res/card_general.png");
    if (!_cardBg)
    {
        return false;
    }
    _cardBg->setAnchorPoint(Vec2(0.5f, 0.5f));

    this->setContentSize(_cardBg->getContentSize());
    _cardBg->setPosition(Vec2(this->getContentSize().width * 0.5f,
        this->getContentSize().height * 0.5f));
    this->addChild(_cardBg, 0);
    return true;
}

void CardView::_initCardFaceSprites()
{
    _smallNumTopLeft = Sprite::create();
    _smallNumTopLeft->setAnchorPoint(Vec2(0.5f, 0.5f));
    this->addChild(_smallNumTopLeft, 1);

    _smallSuitTopLeft = Sprite::create();
    _smallSuitTopLeft->setAnchorPoint(Vec2(0.5f, 0.5f));
    this->addChild(_smallSuitTopLeft, 1);

    _bigNumCenter = Sprite::create();
    _bigNumCenter->setAnchorPoint(Vec2(0.5f, 0.5f));
    this->addChild(_bigNumCenter, 1);

    _suitCenter = Sprite::create();
    _suitCenter->setAnchorPoint(Vec2(0.5f, 0.5f));
    this->addChild(_suitCenter, 1);
}

void CardView::_initTouchListener()
{
    _touchListener = EventListenerTouchOneByOne::create();
    _touchListener->setSwallowTouches(true);
    _touchListener->onTouchBegan = CC_CALLBACK_2(CardView::_onTouchBegan, this);
    _touchListener->onTouchEnded = CC_CALLBACK_2(CardView::_onTouchEnded, this);
    _eventDispatcher->addEventListenerWithSceneGraphPriority(_touchListener, this);
}

void CardView::setCardData(CardFaceType face, CardSuitType suit)
{
    _face = face;
    _suit = suit;
    _refreshVisual();
}

void CardView::setCardClickCallback(const std::function<void(int)>& callback)
{
    _onCardClick = callback;
}

void CardView::setClickable(bool clickable)
{
    _clickable = clickable;
    this->setOpacity(_clickable ? 255 : 200);
}

void CardView::setAsTop(bool isTop)
{
    this->setScale(isTop ? 1.05f : 1.0f);
    this->setLocalZOrder(isTop ? 50 : 5);
}

int CardView::getCardId() const
{
    return _cardId;
}

void CardView::_refreshVisual()
{
    bool red = _isRedSuit(_suit);
    _applyCardTextures(red);
    _smallSuitTopLeft->setVisible(true);
    _suitCenter->setVisible(false);

    cocos2d::Size sz = this->getContentSize();
    _updateSpriteScales(sz);
    _updateSpritePositions(sz);
}

void CardView::_applyCardTextures(bool isRed)
{
    std::string bigNumPath = _getNumberImagePath(true, isRed, _face);
    std::string suitPath = _getSuitImagePath(_suit);

    _smallNumTopLeft->setTexture(bigNumPath);
    _bigNumCenter->setTexture(bigNumPath);
    _smallSuitTopLeft->setTexture(suitPath);
}

void CardView::_updateSpriteScales(const cocos2d::Size& cardSize)
{
    float smallNumTargetH = cardSize.height * 0.12f;
    float suitTargetH = cardSize.height * 0.08f;
    float bigNumTargetH = cardSize.height * 0.45f;

    if (_smallNumTopLeft->getContentSize().height > 0)
    {
        _smallNumTopLeft->setScale(smallNumTargetH / _smallNumTopLeft->getContentSize().height);
    }
    if (_smallSuitTopLeft->getContentSize().height > 0)
    {
        _smallSuitTopLeft->setScale(suitTargetH / _smallSuitTopLeft->getContentSize().height);
    }
    if (_bigNumCenter->getContentSize().height > 0)
    {
        _bigNumCenter->setScale(bigNumTargetH / _bigNumCenter->getContentSize().height);
    }
}

void CardView::_updateSpritePositions(const cocos2d::Size& cardSize)
{
    _smallNumTopLeft->setAnchorPoint(cocos2d::Vec2(0.0f, 1.0f));
    _smallNumTopLeft->setPosition(cocos2d::Vec2(10.0f, cardSize.height - 10.0f));

    _smallSuitTopLeft->setAnchorPoint(cocos2d::Vec2(1.0f, 1.0f));
    _smallSuitTopLeft->setPosition(cocos2d::Vec2(cardSize.width - 10.0f, cardSize.height - 10.0f));

    _bigNumCenter->setAnchorPoint(cocos2d::Vec2(0.5f, 0.5f));
    _bigNumCenter->setPosition(cocos2d::Vec2(cardSize.width * 0.5f, cardSize.height * 0.48f));
}

bool CardView::_isRedSuit(CardSuitType suit) const
{
    return (suit == CST_DIAMONDS || suit == CST_HEARTS);
}

std::string CardView::_getFaceToken(CardFaceType face) const
{
    switch (face)
    {
    case CFT_ACE: return "A";
    case CFT_TWO: return "2";
    case CFT_THREE: return "3";
    case CFT_FOUR: return "4";
    case CFT_FIVE: return "5";
    case CFT_SIX: return "6";
    case CFT_SEVEN: return "7";
    case CFT_EIGHT: return "8";
    case CFT_NINE: return "9";
    case CFT_TEN: return "10";
    case CFT_JACK: return "J";
    case CFT_QUEEN: return "Q";
    case CFT_KING: return "K";
    default: return "A";
    }
}

std::string CardView::_getSuitImagePath(CardSuitType suit) const
{
    switch (suit)
    {
    case CST_CLUBS: return "card_resources/res/suits/club.png";
    case CST_DIAMONDS: return "card_resources/res/suits/diamond.png";
    case CST_HEARTS: return "card_resources/res/suits/heart.png";
    case CST_SPADES: return "card_resources/res/suits/spade.png";
    default: return "card_resources/res/suits/spade.png";
    }
}

std::string CardView::_getNumberImagePath(bool isBig, bool isRed, CardFaceType face) const
{
    std::string prefix = isBig ? "big_" : "small_";
    std::string color = isRed ? "red_" : "black_";
    std::string faceToken = _getFaceToken(face);

    return "card_resources/res/number/" + prefix + color + faceToken + ".png";
}

bool CardView::_onTouchBegan(Touch* touch, Event* event)
{
    CC_UNUSED_PARAM(event);

    if (!_clickable || !this->isVisible())
    {
        return false;
    }

    Vec2 localPos = this->convertToNodeSpace(touch->getLocation());
    Rect rect(0, 0, this->getContentSize().width, this->getContentSize().height);
    if (!rect.containsPoint(localPos))
    {
        return false;
    }

    return true;
}

void CardView::_onTouchEnded(Touch* touch, Event* event)
{
    CC_UNUSED_PARAM(event);

    Vec2 localPos = this->convertToNodeSpace(touch->getLocation());
    Rect rect(0, 0, this->getContentSize().width, this->getContentSize().height);
    if (!rect.containsPoint(localPos))
    {
        return;
    }

    if (_onCardClick)
    {
        _onCardClick(_cardId);
    }
}