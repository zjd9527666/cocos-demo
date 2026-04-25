#include "services/DemoGameModelBuilder.h"

namespace
{
    CardModel makeCard(
        int cardId,
        CardFaceType face,
        CardSuitType suit,
        const cocos2d::Vec2& pos,
        bool isPlayfieldCard)
    {
        CardModel card;
        card.cardId = cardId;
        card.face = face;
        card.suit = suit;
        card.position = pos;
        card.isOpen = true;
        card.isRemoved = false;
        card.isPlayfieldCard = isPlayfieldCard;
        return card;
    }
}

bool DemoGameModelBuilder::build(GameModel* outGameModel)
{
    if (!outGameModel)
    {
        return false;
    }

    outGameModel->reset();

    CardModel tray = makeCard(1, CFT_FOUR, CST_CLUBS, cocos2d::Vec2(540.0f, 250.0f), false);
    outGameModel->allCards.push_back(tray);
    outGameModel->topCardId = tray.cardId;

    CardModel p1 = makeCard(2, CFT_THREE, CST_SPADES, cocos2d::Vec2(300.0f, 1200.0f), true);
    CardModel p2 = makeCard(3, CFT_FIVE, CST_HEARTS, cocos2d::Vec2(780.0f, 1200.0f), true);
    outGameModel->allCards.push_back(p1);
    outGameModel->allCards.push_back(p2);
    outGameModel->playfieldCards.push_back(p1);
    outGameModel->playfieldCards.push_back(p2);

    CardModel s1 = makeCard(4, CFT_ACE, CST_HEARTS, cocos2d::Vec2(220.0f, 250.0f), false);
    outGameModel->allCards.push_back(s1);
    outGameModel->stackCards.push_back(s1);

    return true;
}
