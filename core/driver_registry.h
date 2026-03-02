/**
 * @file driver_registry.h
 * @brief 驱动注册与发现机制 (Driver Registration and Discovery)
 * @note  提供驱动的动态注册、查找和管理功能
 */

#ifndef _DRIVER_REGISTRY_H_
#define _DRIVER_REGISTRY_H_

#include "driver_types.h"

/* ========================================================================
 * 驱动描述符 (Driver Descriptor)
 * ======================================================================== */

/**
 * @brief 驱动状态枚举
 */
typedef enum {
    DRIVER_STATE_UNINITIALIZED = 0,   /**< 未初始化 */
    DRIVER_STATE_INITIALIZED   = 1,   /**< 已初始化 */
    DRIVER_STATE_RUNNING       = 2,   /**< 运行中 */
    DRIVER_STATE_ERROR         = 3,   /**< 错误状态 */
    DRIVER_STATE_DEINITIALIZED = 4    /**< 已释放 */
} driver_state_t;

/**
 * @brief 驱动描述符结构
 * @note  每个驱动在注册时需要提供此描述符
 */
typedef struct {
    const char *name;                    /**< 驱动名称 (唯一标识) */
    const char *version;                 /**< 驱动版本字符串 */
    const char *author;                   /**< 驱动作者 */

    /**
     * @brief 驱动初始化函数
     * @param ctx 驱动上下文
     * @return driver_status_t
     */
    driver_status_t (*init)(void *ctx);

    /**
     * @brief 驱动去初始化函数
     * @param ctx 驱动上下文
     * @return driver_status_t
     */
    driver_status_t (*deinit)(void *ctx);

    /**
     * @brief 驱动控制函数 (可选，用于ioctl风格的控制接口)
     * @param ctx 驱动上下文
     * @param cmd 控制命令
     * @param arg 命令参数
     * @return driver_status_t
     */
    driver_status_t (*ioctl)(void *ctx, uint32_t cmd, void *arg);

    void *reserved[4];                   /**< 预留字段，用于扩展 */

} driver_descriptor_t;

/**
 * @brief 驱动实例结构
 * @note  注册后创建的驱动实例
 */
typedef struct {
    const driver_descriptor_t *desc;     /**< 驱动描述符指针 */
    void *context;                       /**< 驱动上下文指针 */
    driver_state_t state;                /**< 驱动状态 */
    uint32_t instance_id;                /**< 实例ID (用于区分同一驱动的多个实例) */
    void *reserved[4];                   /**< 预留字段 */
} driver_instance_t;


/* ========================================================================
 * 驱动注册表 (Driver Registry)
 * ======================================================================== */

/**
 * @brief 驱动注册表结构
 * @note  内部使用，对用户透明
 */
typedef struct {
    driver_instance_t instances[PDA_MAX_DEVICES];  /**< 驱动实例数组 */
    uint32_t instance_count;                       /**< 当前实例数量 */
    uint32_t next_instance_id;                     /**< 下一个实例ID */
    void *reserved[8];                             /**< 预留字段 */
} driver_registry_t;


/* ========================================================================
 * 驱动注册API (Driver Registration API)
 * ======================================================================== */

/**
 * @brief 初始化驱动注册表
 * @note  系统启动时调用一次，清空注册表
 * @return driver_status_t
 */
driver_status_t driver_registry_init(void);

/**
 * @brief 注册驱动
 * @param desc 驱动描述符指针
 * @param ctx 驱动上下文指针
 * @return driver_status_t，返回实例ID
 */
driver_status_t driver_register(const driver_descriptor_t *desc, void *ctx);

/**
 * @brief 注销驱动
 * @param instance_id 实例ID
 * @return driver_status_t
 */
driver_status_t driver_unregister(uint32_t instance_id);

/**
 * @brief 根据名称查找驱动实例
 * @param name 驱动名称
 * @param instance_id 输出：实例ID
 * @return driver_status_t
 */
driver_status_t driver_find_by_name(const char *name, uint32_t *instance_id);

/**
 * @brief 获取驱动实例
 * @param instance_id 实例ID
 * @return 驱动实例指针，失败返回NULL
 */
driver_instance_t* driver_get_instance(uint32_t instance_id);

/**
 * @brief 初始化指定驱动实例
 * @param instance_id 实例ID
 * @return driver_status_t
 */
driver_status_t driver_init_instance(uint32_t instance_id);

/**
 * @brief 去初始化指定驱动实例
 * @param instance_id 实例ID
 * @return driver_status_t
 */
driver_status_t driver_deinit_instance(uint32_t instance_id);

/**
 * @brief 获取当前已注册的驱动数量
 * @return 驱动数量
 */
uint32_t driver_get_instance_count(void);

/**
 * @brief 遍历所有已注册的驱动实例
 * @param callback 回调函数，参数：实例指针、用户数据
 * @param user_data 用户数据
 * @return driver_status_t
 */
driver_status_t driver_for_each_instance(driver_status_t (*callback)(driver_instance_t*, void*), void *user_data);


/* ========================================================================
 * 驱动管理宏 (Driver Management Macros)
 * ======================================================================== */

/**
 * @brief 定义驱动描述符 (编译时静态注册)
 * @note  使用方法：
 *       DRIVER_DESCRIPTOR_DECLARE(my_driver) = {
 *           .name = "my_driver",
 *           .version = "1.0.0",
 *           .init = my_driver_init,
 *           .deinit = my_driver_deinit,
 *       };
 */
#define DRIVER_DESCRIPTOR_DECLARE(name) \
    const driver_descriptor_t name __attribute__((section(".drivers")))

/**
 * @brief 定义驱动自动注册辅助宏
 * @note  在驱动源文件末尾使用，实现自动注册
 */
#define DRIVER_REGISTER(name, desc) \
    static driver_status_t __driver_register_##name(void) { \
        return driver_register(&desc, NULL); \
    } \
    __attribute__((constructor)) \
    static void __driver_auto_register_##name(void) { \
        __driver_register_##name(); \
    }


/* ========================================================================
 * 驱动控制命令定义 (Driver Control Commands)
 * ======================================================================== */

/** @brief 获取驱动信息 */
#define DRIVER_IOCTL_GET_INFO      0x0001

/** @brief 重置驱动 */
#define DRIVER_IOCTL_RESET         0x0002

/** @brief 获取驱动状态 */
#define DRIVER_IOCTL_GET_STATUS    0x0003

/** @brief 启动驱动 */
#define DRIVER_IOCTL_START         0x0004

/** @brief 停止驱动 */
#define DRIVER_IOCTL_STOP          0x0005

/** @brief 配置驱动 */
#define DRIVER_IOCTL_CONFIG        0x0100


/* ========================================================================
 * 驱动信息结构 (Driver Info Structure)
 * ======================================================================== */

/**
 * @brief 驱动信息结构 (用于DRIVER_IOCTL_GET_INFO)
 */
typedef struct {
    const char *name;
    const char *version;
    const char *author;
    driver_state_t state;
    uint32_t instance_id;
} driver_info_t;

#endif /* _DRIVER_REGISTRY_H_ */
