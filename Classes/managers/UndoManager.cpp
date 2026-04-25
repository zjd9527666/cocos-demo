#include "UndoManager.h"

void UndoManager::clear()
{
    _records.clear();
}

void UndoManager::pushRecord(const UndoRecordModel& record)
{
    _records.push_back(record);
}

bool UndoManager::popRecord(UndoRecordModel* outRecord)
{
    if (_records.empty())
    {
        return false;
    }

    UndoRecordModel record = _records.back();
    _records.pop_back();

    if (outRecord)
    {
        *outRecord = record;
    }
    return true;
}

bool UndoManager::canUndo() const
{
    return !_records.empty();
}