#ifndef __UNDO_MANAGER_H__
#define __UNDO_MANAGER_H__

#include <vector>
#include "models/UndoModel.h"

/**
 * @brief 回退历史管理器。
 * @details 以栈结构维护回退记录，提供压栈、出栈和可回退查询接口。
 * 该类设计为控制器成员，不使用单例模式。
 */
class UndoManager
{
public:
    /** @brief 清空所有回退历史记录。 */
    void clear();
    /**
     * @brief 压入一条回退记录。
     * @param record 待压入的回退记录。
     */
    void pushRecord(const UndoRecordModel& record);
    /**
     * @brief 弹出最近一条回退记录。
     * @param outRecord 可选输出参数，用于接收弹出的回退记录。
     * @return true 弹出成功；false 当前无可回退记录。
     */
    bool popRecord(UndoRecordModel* outRecord);
    /**
     * @brief 查询当前是否可执行回退。
     * @return true 存在回退记录；false 不可回退。
     */
    bool canUndo() const;

private:
    /** @brief 回退记录栈，末尾元素为最近一次操作。 */
    std::vector<UndoRecordModel> _records;
};

#endif // __UNDO_MANAGER_H__