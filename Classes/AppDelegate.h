#ifndef  _APP_DELEGATE_H_
#define  _APP_DELEGATE_H_

#include "cocos2d.h"

/**
 * @brief 游戏应用启动委托类。
 * @details 负责接收 Cocos2d-x 的应用生命周期回调，初始化渲染上下文，
 * 启动首个场景，并处理前后台切换时的暂停与恢复逻辑。
 * @note 该类由平台入口创建，不应承载具体游戏业务逻辑。
 */
class  AppDelegate : private cocos2d::Application
{
public:
    /** @brief 构造应用委托实例。 */
    AppDelegate();
    /** @brief 析构应用委托实例。 */
    virtual ~AppDelegate();

    /**
     * @brief 配置 OpenGL 上下文属性。
     * @details 在创建渲染视图前设置颜色、深度、模板缓冲区位深。
     */
    virtual void initGLContextAttrs();

    /**
     * @brief 初始化 Director/GLView 并启动首个场景。
     * @return true 初始化成功，应用继续运行。
     * @return false 初始化失败，应用退出。
     */
    virtual bool applicationDidFinishLaunching();

    /**
     * @brief 应用进入后台时的回调。
     * @details 暂停动画刷新与音频播放。
     */
    virtual void applicationDidEnterBackground();

    /**
     * @brief 应用回到前台时的回调。
     * @details 恢复动画刷新与音频播放。
     */
    virtual void applicationWillEnterForeground();
};

#endif // _APP_DELEGATE_H_

