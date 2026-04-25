#include "GameController.h"
#include "services/CardRuleService.h"
#include "services/DemoGameModelBuilder.h"

GameController::GameController()
{
}

bool GameController::initFromLevelFile(const std::string& levelFile)
{
    _gameModel.reset();
    _undoManager.clear();

    LevelConfig config;
    if (!_levelConfigLoader.loadFromFile(levelFile, &config))
    {
        return false;
    }

    if (!_modelGenerator.generateGameModel(config, &_gameModel))
    {
        return false;
    }

    return true;
}

bool GameController::initDemoData()
{
    _undoManager.clear();
    return DemoGameModelBuilder::build(&_gameModel);
}

const GameModel& GameController::getGameModel() const
{
    return _gameModel;
}

bool GameController::handleCardClick(int cardId, UndoRecordModel* outAnimRecord)
{
    const CardModel* clicked = _gameModel.findCardById(cardId);
    if (!clicked)
    {
        return false;
    }

    if (clicked->isPlayfieldCard)
    {
        return onPlayfieldCardClicked(cardId, outAnimRecord);
    }

    if (_gameModel.stackCards.empty())
    {
        return false;
    }

    const CardModel& stackTop = _gameModel.stackCards.back();
    if (stackTop.cardId != cardId)
    {
        return false;
    }

    return onDrawFromStack(outAnimRecord);
}

bool GameController::handleUndoClick(UndoRecordModel* outUndoRecord)
{
    return undoLast(outUndoRecord);
}

bool GameController::onPlayfieldCardClicked(int cardId, UndoRecordModel* outAnimRecord)
{
    CardModel* topCard = _gameModel.findCardById(_gameModel.topCardId);
    CardModel* clicked = _gameModel.findCardById(cardId);
    if (!topCard || !clicked || clicked->isRemoved)
    {
        return false;
    }

    if (!CardRuleService::canMatch(topCard->face, clicked->face))
    {
        return false;
    }

    UndoRecordModel rec;
    rec.opType = UOT_PLAYFIELD_TO_TRAY;
    rec.movedCardId = clicked->cardId;
    rec.prevTopCardId = topCard->cardId;
    rec.movedFromPos = clicked->position;
    rec.movedToPos = topCard->position;

    _undoManager.pushRecord(rec);

    _gameModel.topCardId = clicked->cardId;
    clicked->position = rec.movedToPos;
    clicked->isPlayfieldCard = false;
    _gameModel.removePlayfieldCard(clicked->cardId);

    if (outAnimRecord)
    {
        *outAnimRecord = rec;
    }

    return true;
}

bool GameController::onDrawFromStack(UndoRecordModel* outAnimRecord)
{
    int cardId = -1;
    if (!_gameModel.popStackTop(&cardId))
    {
        return false;
    }

    CardModel* oldTop = _gameModel.findCardById(_gameModel.topCardId);
    CardModel* drawn = _gameModel.findCardById(cardId);
    if (!oldTop || !drawn)
    {
        return false;
    }

    UndoRecordModel rec;
    rec.opType = UOT_STACK_TO_TRAY;
    rec.movedCardId = drawn->cardId;
    rec.prevTopCardId = oldTop->cardId;
    rec.movedFromPos = drawn->position;
    rec.movedToPos = oldTop->position;

    _undoManager.pushRecord(rec);

    _gameModel.topCardId = drawn->cardId;
    drawn->position = rec.movedToPos;
    drawn->isPlayfieldCard = false;

    if (outAnimRecord)
    {
        *outAnimRecord = rec;
    }

    return true;
}

bool GameController::canUndo() const
{
    return _undoManager.canUndo();
}

bool GameController::undoLast(UndoRecordModel* outUndoRecord)
{
    UndoRecordModel rec;
    if (!_undoManager.popRecord(&rec))
    {
        return false;
    }

    CardModel* moved = _gameModel.findCardById(rec.movedCardId);
    if (!moved)
    {
        return false;
    }

    _gameModel.topCardId = rec.prevTopCardId;
    moved->position = rec.movedFromPos;

    if (rec.opType == UOT_PLAYFIELD_TO_TRAY)
    {
        moved->isPlayfieldCard = true;
        _gameModel.playfieldCards.push_back(*moved);
    }
    else if (rec.opType == UOT_STACK_TO_TRAY)
    {
        moved->isPlayfieldCard = false;
        _gameModel.stackCards.push_back(*moved);
    }

    if (outUndoRecord)
    {
        *outUndoRecord = rec;
    }

    return true;
}