/**
 * @file driver_config.h
 * @brief 驱动编译时配置宏 (Driver Compile-time Configuration)
 * @note  通过修改此文件可配置驱动的最大支持数量、资源限制等
 */

#ifndef _DRIVER_CONFIG_H_
#define _DRIVER_CONFIG_H_

/* ========================================================================
 * 设备数量配置 (Device Count Configuration)
 * ======================================================================== */

/** @brief 系统支持的最大设备数量 */
#define PDA_MAX_DEVICES           32

/** @brief 系统支持的最大引脚数量 */
#define PDA_MAX_PINS             128

/** @brief 系统支持的最大外设实例数量 (如多个I2C/SPI实例) */
#define PDA_MAX_PERIPHERAL_INSTANCES  8


/* ========================================================================
 * MCU平台配置 (MCU Platform Configuration)
 * ======================================================================== */

/** @brief STM32平台 */
#define PDA_PLATFORM_STM32        1

/** @brief ESP32平台 */
#define PDA_PLATFORM_ESP32        2

/** @brief NRF52平台 */
#define PDA_PLATFORM_NRF52        3

/** @brief Linux用户态平台 */
#define PDA_PLATFORM_LINUX        4

/** @brief 通用8位MCU平台 */
#define PDA_PLATFORM_GENERIC_8BIT 5


/* ========================================================================
 * 调试与日志配置 (Debug & Logging Configuration)
 * ======================================================================== */

/** @brief 使能调试输出 */
#define PDA_DEBUG_ENABLE          0

/** @brief 调试输出缓冲区大小 */
#define PDA_DEBUG_BUFFER_SIZE    256

/** @brief 使用断言检查 */
#define PDA_ASSERT_ENABLE         0


/* ========================================================================
 * 内存池配置 (Memory Pool Configuration)
 * ======================================================================== */

/** @brief 通用缓冲区大小 (用于临时数据存储) */
#define PDA_BUFFER_SIZE           512

/** @brief 异步操作最大数量 */
#define PDA_MAX_ASYNC_OPS         16

/** @brief 回调函数最大队列深度 */
#define PDA_CALLBACK_QUEUE_DEPTH   8


/* ========================================================================
 * 超时配置 (Timeout Configuration)
 * ======================================================================== */

/** @brief I2C默认超时时间 (毫秒) */
#define PDA_I2C_TIMEOUT_MS        100

/** @brief SPI默认超时时间 (毫秒) */
#define PDA_SPI_TIMEOUT_MS        100

/** @brief UART默认超时时间 (毫秒) */
#define PDA_UART_TIMEOUT_MS       100

/** @brief CAN默认超时时间 (毫秒) */
#define PDA_CAN_TIMEOUT_MS        100


/* ========================================================================
 * 版本信息 (Version Information)
 * ======================================================================== */

/** @brief PDA驱动库主版本号 */
#define PDA_VERSION_MAJOR         1

/** @brief PDA驱动库次版本号 */
#define PDA_VERSION_MINOR         0

/** @brief PDA驱动库修订版本号 */
#define PDA_VERSION_PATCH         0

/** @brief PDA驱动库版本字符串 */
#define PDA_VERSION_STRING        "1.0.0"


/* ========================================================================
 * 编译时条件编译宏 (Compile-time Conditional Compilation)
 * ======================================================================== */

#if PDA_DEBUG_ENABLE
    #define PDA_DEBUG(fmt, ...)    printf("[PDA DEBUG] " fmt "\n", ##__VA_ARGS__)
#else
    #define PDA_DEBUG(fmt, ...)    ((void)0)
#endif

#if PDA_ASSERT_ENABLE
    #include <assert.h>
    #define PDA_ASSERT(cond)       assert(cond)
#else
    #define PDA_ASSERT(cond)       ((void)0)
#endif

#endif /* _DRIVER_CONFIG_H_ */
