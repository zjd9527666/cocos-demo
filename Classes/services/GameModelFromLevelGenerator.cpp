#include "services/GameModelFromLevelGenerator.h"

namespace
{
    const cocos2d::Vec2 kPlayfieldOffset(0.0f, 580.0f);
    const cocos2d::Vec2 kTrayPos(540.0f, 250.0f);
    const cocos2d::Vec2 kStackBasePos(220.0f, 250.0f);

    CardModel makeCardModel(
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

    void appendPlayfieldCards(const LevelConfig& levelConfig, GameModel* outGameModel, int* inOutNextCardId)
    {
        std::size_t i = 0;
        for (i = 0; i < levelConfig.playfield.size(); ++i)
        {
            const CardConfigItem& cfg = levelConfig.playfield[i];
            CardModel card = makeCardModel(
                (*inOutNextCardId)++,
                cfg.cardFace,
                cfg.cardSuit,
                cfg.position + kPlayfieldOffset,
                true);
            outGameModel->allCards.push_back(card);
            outGameModel->playfieldCards.push_back(card);
        }
    }

    bool appendStackAndTopCards(const LevelConfig& levelConfig, GameModel* outGameModel, int* inOutNextCardId)
    {
        if (levelConfig.stack.empty())
        {
            return false;
        }

        const CardConfigItem& cfgTop = levelConfig.stack[0];
        CardModel topCard = makeCardModel((*inOutNextCardId)++, cfgTop.cardFace, cfgTop.cardSuit, kTrayPos, false);
        outGameModel->allCards.push_back(topCard);
        outGameModel->topCardId = topCard.cardId;

        std::size_t i = 0;
        for (i = 1; i < levelConfig.stack.size(); ++i)
        {
            const CardConfigItem& cfg = levelConfig.stack[i];
            cocos2d::Vec2 stackPos(kStackBasePos.x + (float)(i - 1) * 2.0f, kStackBasePos.y);
            CardModel stackCard = makeCardModel((*inOutNextCardId)++, cfg.cardFace, cfg.cardSuit, stackPos, false);
            outGameModel->allCards.push_back(stackCard);
            outGameModel->stackCards.push_back(stackCard);
        }

        return true;
    }
}

bool GameModelFromLevelGenerator::generateGameModel(const LevelConfig& levelConfig, GameModel* outGameModel) const
{
    if (!outGameModel || !levelConfig.isValid())
    {
        return false;
    }

    outGameModel->reset();

    int nextCardId = 1;
    appendPlayfieldCards(levelConfig, outGameModel, &nextCardId);
    return appendStackAndTopCards(levelConfig, outGameModel, &nextCardId);
}