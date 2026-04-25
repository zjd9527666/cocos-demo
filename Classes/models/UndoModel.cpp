#include "models/UndoModel.h"

bool UndoRecordModel::toJson(rapidjson::Value* outValue, rapidjson::Document::AllocatorType& allocator) const
{
    if (!outValue)
    {
        return false;
    }

    outValue->SetObject();
    outValue->AddMember("OpType", static_cast<int>(opType), allocator);
    outValue->AddMember("MovedCardId", movedCardId, allocator);
    outValue->AddMember("PrevTopCardId", prevTopCardId, allocator);

    rapidjson::Value fromPos(rapidjson::kObjectType);
    fromPos.AddMember("x", movedFromPos.x, allocator);
    fromPos.AddMember("y", movedFromPos.y, allocator);
    outValue->AddMember("MovedFromPos", fromPos, allocator);

    rapidjson::Value toPos(rapidjson::kObjectType);
    toPos.AddMember("x", movedToPos.x, allocator);
    toPos.AddMember("y", movedToPos.y, allocator);
    outValue->AddMember("MovedToPos", toPos, allocator);
    return true;
}

bool UndoRecordModel::fromJson(const rapidjson::Value& inValue, UndoRecordModel* outRecord)
{
    if (!outRecord || !inValue.IsObject())
    {
        return false;
    }

    if (!inValue.HasMember("OpType") || !inValue["OpType"].IsInt())
    {
        return false;
    }
    if (!inValue.HasMember("MovedCardId") || !inValue["MovedCardId"].IsInt())
    {
        return false;
    }
    if (!inValue.HasMember("PrevTopCardId") || !inValue["PrevTopCardId"].IsInt())
    {
        return false;
    }
    if (!inValue.HasMember("MovedFromPos") || !inValue["MovedFromPos"].IsObject())
    {
        return false;
    }
    if (!inValue.HasMember("MovedToPos") || !inValue["MovedToPos"].IsObject())
    {
        return false;
    }

    const rapidjson::Value& fromPos = inValue["MovedFromPos"];
    const rapidjson::Value& toPos = inValue["MovedToPos"];
    if (!fromPos.HasMember("x") || !fromPos["x"].IsNumber() ||
        !fromPos.HasMember("y") || !fromPos["y"].IsNumber())
    {
        return false;
    }
    if (!toPos.HasMember("x") || !toPos["x"].IsNumber() ||
        !toPos.HasMember("y") || !toPos["y"].IsNumber())
    {
        return false;
    }

    outRecord->opType = static_cast<UndoOpType>(inValue["OpType"].GetInt());
    outRecord->movedCardId = inValue["MovedCardId"].GetInt();
    outRecord->prevTopCardId = inValue["PrevTopCardId"].GetInt();
    outRecord->movedFromPos = cocos2d::Vec2(fromPos["x"].GetFloat(), fromPos["y"].GetFloat());
    outRecord->movedToPos = cocos2d::Vec2(toPos["x"].GetFloat(), toPos["y"].GetFloat());
    return true;
}
