#include "GameModel.h"
#include "json/document.h"
#include "json/stringbuffer.h"
#include "json/writer.h"

namespace
{
    void appendCardArrayJson(
        const std::vector<CardModel>& cards,
        rapidjson::Value* outArray,
        rapidjson::Document::AllocatorType& allocator)
    {
        outArray->SetArray();
        std::size_t i = 0;
        for (i = 0; i < cards.size(); ++i)
        {
            rapidjson::Value cardNode(rapidjson::kObjectType);
            cards[i].toJson(&cardNode, allocator);
            outArray->PushBack(cardNode, allocator);
        }
    }

    bool parseCardArrayJson(const rapidjson::Value& arrayNode, std::vector<CardModel>* outCards)
    {
        if (!outCards || !arrayNode.IsArray())
        {
            return false;
        }

        outCards->clear();
        rapidjson::SizeType i = 0;
        for (i = 0; i < arrayNode.Size(); ++i)
        {
            CardModel card;
            if (!CardModel::fromJson(arrayNode[i], &card))
            {
                return false;
            }
            outCards->push_back(card);
        }
        return true;
    }

    bool parseIdArray(const rapidjson::Value& arrayNode, std::vector<int>* outIds)
    {
        if (!outIds || !arrayNode.IsArray())
        {
            return false;
        }

        outIds->clear();
        rapidjson::SizeType i = 0;
        for (i = 0; i < arrayNode.Size(); ++i)
        {
            if (!arrayNode[i].IsInt())
            {
                return false;
            }
            outIds->push_back(arrayNode[i].GetInt());
        }
        return true;
    }

    void buildCardCollectionByIds(
        const std::vector<CardModel>& allCards,
        const std::vector<int>& ids,
        std::vector<CardModel>* outCollection)
    {
        outCollection->clear();
        std::size_t i = 0;
        std::size_t j = 0;
        for (i = 0; i < ids.size(); ++i)
        {
            for (j = 0; j < allCards.size(); ++j)
            {
                if (allCards[j].cardId == ids[i])
                {
                    outCollection->push_back(allCards[j]);
                    break;
                }
            }
        }
    }
}

GameModel::GameModel()
{
    reset();
}

void GameModel::reset()
{
    topCardId = -1;
    playfieldCards.clear();
    stackCards.clear();
    allCards.clear();
}

CardModel* GameModel::findCardById(int cardId)
{
    std::size_t i = 0;
    for (i = 0; i < allCards.size(); ++i)
    {
        if (allCards[i].cardId == cardId)
        {
            return &allCards[i];
        }
    }
    return 0;
}

const CardModel* GameModel::findCardById(int cardId) const
{
    std::size_t i = 0;
    for (i = 0; i < allCards.size(); ++i)
    {
        if (allCards[i].cardId == cardId)
        {
            return &allCards[i];
        }
    }
    return 0;
}

bool GameModel::removePlayfieldCard(int cardId)
{
    std::size_t i = 0;
    for (i = 0; i < playfieldCards.size(); ++i)
    {
        if (playfieldCards[i].cardId == cardId)
        {
            playfieldCards.erase(playfieldCards.begin() + i);
            return true;
        }
    }
    return false;
}

bool GameModel::popStackTop(int* outCardId)
{
    if (stackCards.empty())
    {
        return false;
    }

    CardModel card = stackCards.back();
    stackCards.pop_back();

    if (outCardId)
    {
        *outCardId = card.cardId;
    }
    return true;
}

bool GameModel::toJsonString(std::string* outJson) const
{
    if (!outJson)
    {
        return false;
    }

    rapidjson::Document doc;
    doc.SetObject();
    rapidjson::Document::AllocatorType& allocator = doc.GetAllocator();

    doc.AddMember("TopCardId", topCardId, allocator);

    rapidjson::Value allCardsNode(rapidjson::kArrayType);
    appendCardArrayJson(allCards, &allCardsNode, allocator);
    doc.AddMember("AllCards", allCardsNode, allocator);

    rapidjson::Value playfieldIds(rapidjson::kArrayType);
    std::size_t i = 0;
    for (i = 0; i < playfieldCards.size(); ++i)
    {
        playfieldIds.PushBack(playfieldCards[i].cardId, allocator);
    }
    doc.AddMember("PlayfieldCardIds", playfieldIds, allocator);

    rapidjson::Value stackIds(rapidjson::kArrayType);
    for (i = 0; i < stackCards.size(); ++i)
    {
        stackIds.PushBack(stackCards[i].cardId, allocator);
    }
    doc.AddMember("StackCardIds", stackIds, allocator);

    rapidjson::StringBuffer buffer;
    rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
    if (!doc.Accept(writer))
    {
        return false;
    }

    *outJson = buffer.GetString();
    return true;
}

bool GameModel::fromJsonString(const std::string& json)
{
    rapidjson::Document doc;
    doc.Parse<0>(json.c_str());
    if (doc.HasParseError() || !doc.IsObject())
    {
        return false;
    }

    if (!doc.HasMember("TopCardId") || !doc["TopCardId"].IsInt())
    {
        return false;
    }
    if (!doc.HasMember("AllCards") || !doc["AllCards"].IsArray())
    {
        return false;
    }
    if (!doc.HasMember("PlayfieldCardIds") || !doc["PlayfieldCardIds"].IsArray())
    {
        return false;
    }
    if (!doc.HasMember("StackCardIds") || !doc["StackCardIds"].IsArray())
    {
        return false;
    }

    std::vector<CardModel> parsedAllCards;
    std::vector<int> playfieldIds;
    std::vector<int> stackIds;
    if (!parseCardArrayJson(doc["AllCards"], &parsedAllCards))
    {
        return false;
    }
    if (!parseIdArray(doc["PlayfieldCardIds"], &playfieldIds))
    {
        return false;
    }
    if (!parseIdArray(doc["StackCardIds"], &stackIds))
    {
        return false;
    }

    topCardId = doc["TopCardId"].GetInt();
    allCards = parsedAllCards;
    buildCardCollectionByIds(allCards, playfieldIds, &playfieldCards);
    buildCardCollectionByIds(allCards, stackIds, &stackCards);
    return true;
}