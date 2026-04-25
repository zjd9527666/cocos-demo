#ifndef __LEVEL_CONFIG_LOADER_H__
#define __LEVEL_CONFIG_LOADER_H__

#include <string>
#include "configs/models/LevelConfig.h"

/**
 * @brief 关卡配置加载器。
 * @details 负责从 Resources 目录读取关卡 JSON 文件并解析为 LevelConfig。
 */
class LevelConfigLoader
{
public:
    /**
     * @brief 从文件加载并解析关卡配置。
     * @param relativePath 相对 Resources 目录的关卡文件路径。
     * @param outConfig 输出参数，接收解析结果。
     * @return true 文件读取与解析成功；false 读取失败或格式错误。
     */
    bool loadFromFile(const std::string& relativePath, LevelConfig* outConfig) const;
};

#endif // __LEVEL_CONFIG_LOADER_H__