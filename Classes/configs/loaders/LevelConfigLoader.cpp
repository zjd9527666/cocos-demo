#include "configs/loaders/LevelConfigLoader.h"
#include "cocos2d.h"
#include "json/document.h"

USING_NS_CC;

namespace
{
    bool parseCardItem(const rapidjson::Value& node, CardConfigItem* outItem);

    bool loadJsonDocument(const std::string& relativePath, rapidjson::Document* outDoc)
    {
        if (!outDoc)
        {
            return false;
        }

        std::string content = FileUtils::getInstance()->getStringFromFile(relativePath);
        if (content.empty())
        {
            CCLOG("LevelConfigLoader: file empty or not found: %s", relativePath.c_str());
            return false;
        }

        outDoc->Parse<0>(content.c_str());
        if (outDoc->HasParseError() || !outDoc->IsObject())
        {
            CCLOG("LevelConfigLoader: json parse error: %s", relativePath.c_str());
            return false;
        }

        return true;
    }

    bool getCardArrayNode(
        const rapidjson::Document& doc,
        const char* key,
        const rapidjson::Value** outArray)
    {
        if (!outArray || !key)
        {
            return false;
        }

        if (!doc.HasMember(key) || !doc[key].IsArray())
        {
            CCLOG("LevelConfigLoader: %s invalid", key);
            return false;
        }

        *outArray = &doc[key];
        return true;
    }

    bool parseCardArray(const rapidjson::Value& arrayNode, std::vector<CardConfigItem>* outList)
    {
        if (!outList || !arrayNode.IsArray())
        {
            return false;
        }

        rapidjson::SizeType i = 0;
        for (i = 0; i < arrayNode.Size(); ++i)
        {
            CardConfigItem item;
            if (!parseCardItem(arrayNode[i], &item))
            {
                return false;
            }
            outList->push_back(item);
        }

        return true;
    }

    bool parseCardItem(const rapidjson::Value& node, CardConfigItem* outItem)
    {
        if (!outItem)
        {
            return false;
        }

        if (!node.IsObject())
        {
            return false;
        }

        if (!node.HasMember("CardFace") || !node["CardFace"].IsInt())
        {
            return false;
        }
        if (!node.HasMember("CardSuit") || !node["CardSuit"].IsInt())
        {
            return false;
        }
        if (!node.HasMember("Position") || !node["Position"].IsObject())
        {
            return false;
        }

        const rapidjson::Value& pos = node["Position"];
        if (!pos.HasMember("x") || !pos["x"].IsNumber())
        {
            return false;
        }
        if (!pos.HasMember("y") || !pos["y"].IsNumber())
        {
            return false;
        }

        outItem->cardFace = static_cast<CardFaceType>(node["CardFace"].GetInt());
        outItem->cardSuit = static_cast<CardSuitType>(node["CardSuit"].GetInt());
        outItem->position = Vec2(pos["x"].GetFloat(), pos["y"].GetFloat());

        return true;
    }
}

bool LevelConfigLoader::loadFromFile(const std::string& relativePath, LevelConfig* outConfig) const
{
    if (!outConfig)
    {
        return false;
    }

    outConfig->playfield.clear();
    outConfig->stack.clear();

    rapidjson::Document doc;
    if (!loadJsonDocument(relativePath, &doc))
    {
        return false;
    }

    const rapidjson::Value* playfieldArr = 0;
    const rapidjson::Value* stackArr = 0;
    if (!getCardArrayNode(doc, "Playfield", &playfieldArr))
    {
        return false;
    }
    if (!getCardArrayNode(doc, "Stack", &stackArr))
    {
        return false;
    }

    if (!parseCardArray(*playfieldArr, &outConfig->playfield))
    {
        return false;
    }
    if (!parseCardArray(*stackArr, &outConfig->stack))
    {
        return false;
    }

    return outConfig->isValid();
}