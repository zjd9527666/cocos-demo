#include "models/CardModel.h"

bool CardModel::toJson(rapidjson::Value* outValue, rapidjson::Document::AllocatorType& allocator) const
{
    if (!outValue)
    {
        return false;
    }

    outValue->SetObject();
    outValue->AddMember("CardId", cardId, allocator);
    outValue->AddMember("Face", static_cast<int>(face), allocator);
    outValue->AddMember("Suit", static_cast<int>(suit), allocator);
    outValue->AddMember("IsOpen", isOpen, allocator);
    outValue->AddMember("IsRemoved", isRemoved, allocator);
    outValue->AddMember("IsPlayfieldCard", isPlayfieldCard, allocator);

    rapidjson::Value posValue(rapidjson::kObjectType);
    posValue.AddMember("x", position.x, allocator);
    posValue.AddMember("y", position.y, allocator);
    outValue->AddMember("Position", posValue, allocator);
    return true;
}

bool CardModel::fromJson(const rapidjson::Value& inValue, CardModel* outCard)
{
    if (!outCard || !inValue.IsObject())
    {
        return false;
    }

    if (!inValue.HasMember("CardId") || !inValue["CardId"].IsInt())
    {
        return false;
    }
    if (!inValue.HasMember("Face") || !inValue["Face"].IsInt())
    {
        return false;
    }
    if (!inValue.HasMember("Suit") || !inValue["Suit"].IsInt())
    {
        return false;
    }
    if (!inValue.HasMember("IsOpen") || !inValue["IsOpen"].IsBool())
    {
        return false;
    }
    if (!inValue.HasMember("IsRemoved") || !inValue["IsRemoved"].IsBool())
    {
        return false;
    }
    if (!inValue.HasMember("IsPlayfieldCard") || !inValue["IsPlayfieldCard"].IsBool())
    {
        return false;
    }
    if (!inValue.HasMember("Position") || !inValue["Position"].IsObject())
    {
        return false;
    }

    const rapidjson::Value& pos = inValue["Position"];
    if (!pos.HasMember("x") || !pos["x"].IsNumber())
    {
        return false;
    }
    if (!pos.HasMember("y") || !pos["y"].IsNumber())
    {
        return false;
    }

    outCard->cardId = inValue["CardId"].GetInt();
    outCard->face = static_cast<CardFaceType>(inValue["Face"].GetInt());
    outCard->suit = static_cast<CardSuitType>(inValue["Suit"].GetInt());
    outCard->isOpen = inValue["IsOpen"].GetBool();
    outCard->isRemoved = inValue["IsRemoved"].GetBool();
    outCard->isPlayfieldCard = inValue["IsPlayfieldCard"].GetBool();
    outCard->position = cocos2d::Vec2(pos["x"].GetFloat(), pos["y"].GetFloat());
    return true;
}
