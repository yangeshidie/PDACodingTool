/**
 * @file driver_context.h
 * @brief 统一设备上下文结构 (Unified Device Context)
 * @note  提供统一的硬件接口指针集合，便于驱动层访问硬件能力
 *
 * @section design_principles 设计原则
 * - 严格的能力注入：所有硬件能力通过函数指针注入
 * - 上下文传递：第一个参数必须传递上下文指针
 * - 资源映射表：预留硬件句柄槽位，用于映射物理硬件资源
 */

#ifndef _DRIVER_CONTEXT_H_
#define _DRIVER_CONTEXT_H_

#include "driver_interfaces.h"

/**
 * @brief 硬件句柄索引枚举
 * @note  用于索引 hardware_handles 数组中的硬件句柄
 */
typedef enum {
    HW_HANDLE_TIME   = 0,   /**< 时间/延时句柄 */
    HW_HANDLE_GPIO   = 1,   /**< GPIO句柄 */
    HW_HANDLE_I2C1   = 2,   /**< I2C1句柄 */
    HW_HANDLE_I2C2   = 3,   /**< I2C2句柄 */
    HW_HANDLE_I2C3   = 4,   /**< I2C3句柄 */
    HW_HANDLE_SPI1   = 5,   /**< SPI1句柄 */
    HW_HANDLE_SPI2   = 6,   /**< SPI2句柄 */
    HW_HANDLE_SPI3   = 7,   /**< SPI3句柄 */
    HW_HANDLE_UART1  = 8,   /**< UART1句柄 */
    HW_HANDLE_UART2  = 9,   /**< UART2句柄 */
    HW_HANDLE_UART3  = 10,  /**< UART3句柄 */
    HW_HANDLE_TIM1   = 11,  /**< TIM1句柄 */
    HW_HANDLE_TIM2   = 12,  /**< TIM2句柄 */
    HW_HANDLE_TIM3   = 13,  /**< TIM3句柄 */
    HW_HANDLE_EXTI   = 14,  /**< EXTI句柄 */
    HW_HANDLE_ADC    = 15,  /**< ADC句柄 */
    HW_HANDLE_DAC    = 16,  /**< DAC句柄 */
    HW_HANDLE_CAN    = 17,  /**< CAN句柄 */
    HW_HANDLE_WDG    = 18,  /**< 看门狗句柄 */
} hardware_handle_index_t;

/**
 * @brief 硬件资源映射表大小
 */
#define HW_HANDLE_MAX_COUNT   32

/**
 * @brief 驱动上下文结构
 * @note  包含所有硬件接口指针和硬件资源映射表
 */
typedef struct {
    /* --- 硬件接口指针集合 (Hardware Interface Pointers) --- */
    const driver_time_ops_t  *time_ops;   /**< 时间/延时接口 */
    const driver_gpio_ops_t  *gpio_ops;   /**< GPIO接口 */
    const driver_i2c_ops_t   *i2c_ops;    /**< I2C总线接口 */
    const driver_spi_ops_t   *spi_ops;    /**< SPI总线接口 */
    const driver_uart_ops_t  *uart_ops;   /**< UART接口 */
    const driver_timer_ops_t *timer_ops;  /**< 定时器/PWM接口 */
    const driver_exti_ops_t  *exti_ops;   /**< 外部中断接口 */
    const driver_adc_ops_t   *adc_ops;    /**< ADC接口 */
    const driver_dac_ops_t   *dac_ops;    /**< DAC接口 */
    const driver_can_ops_t   *can_ops;    /**< CAN总线接口 */
    const driver_wdg_ops_t   *wdg_ops;    /**< 看门狗接口 */

    /* --- 硬件资源映射表 (Hardware Resource Mapping Table) --- */
    /**
     * @brief 硬件句柄数组
     * @note  存储实际的硬件句柄指针，通过 hardware_handle_index_t 索引访问
     * @note  调用者负责填充此数组，驱动层通过索引获取对应的硬件句柄
     */
    void *hardware_handles[HW_HANDLE_MAX_COUNT];

    /* --- 平台信息 (Platform Information) --- */
    uint32_t platform_id;           /**< 平台标识 (STM32/ESP32/NRF52等) */
    uint32_t clock_mhz;              /**< 系统时钟频率 (MHz) */

    /* --- 预留字段 (Reserved Fields) --- */
    void *reserved[8];              /**< 预留8个指针，用于未来扩展 */

} driver_context_t;

/**
 * @brief 初始化驱动上下文
 * @param ctx 上下文结构指针
 * @note  将所有字段初始化为NULL，调用者随后填充相应的接口指针和硬件句柄
 */
static inline void driver_context_init(driver_context_t *ctx)
{
    if (ctx == NULL) {
        return;
    }

    ctx->time_ops  = NULL;
    ctx->gpio_ops  = NULL;
    ctx->i2c_ops   = NULL;
    ctx->spi_ops   = NULL;
    ctx->uart_ops  = NULL;
    ctx->timer_ops = NULL;
    ctx->exti_ops  = NULL;
    ctx->adc_ops   = NULL;
    ctx->dac_ops   = NULL;
    ctx->can_ops   = NULL;
    ctx->wdg_ops   = NULL;

    for (int i = 0; i < HW_HANDLE_MAX_COUNT; i++) {
        ctx->hardware_handles[i] = NULL;
    }

    ctx->platform_id = 0;
    ctx->clock_mhz = 0;

    for (int i = 0; i < 8; i++) {
        ctx->reserved[i] = NULL;
    }
}

/**
 * @brief 设置硬件句柄
 * @param ctx 上下文结构指针
 * @param index 句柄索引
 * @param handle 硬件句柄指针
 * @return driver_status_t
 */
static inline driver_status_t driver_context_set_handle(driver_context_t *ctx,
                                                         hardware_handle_index_t index,
                                                         void *handle)
{
    if (ctx == NULL || index >= HW_HANDLE_MAX_COUNT) {
        return DRV_ERR_INVALID_VAL;
    }

    ctx->hardware_handles[index] = handle;
    return DRV_OK;
}

/**
 * @brief 获取硬件句柄
 * @param ctx 上下文结构指针
 * @param index 句柄索引
 * @return 硬件句柄指针，失败返回NULL
 */
static inline void* driver_context_get_handle(const driver_context_t *ctx,
                                               hardware_handle_index_t index)
{
    if (ctx == NULL || index >= HW_HANDLE_MAX_COUNT) {
        return NULL;
    }

    return ctx->hardware_handles[index];
}

#endif /* _DRIVER_CONTEXT_H_ */
