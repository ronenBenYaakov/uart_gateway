#include "gateway.h"
#include "logger.h"
#include "device_registry.h"
#include "monitor.h"
#include "uart_driver.h"
#include "db_engine.h"
#include "wifi.h"
#include "http_server.h"

void app_main(void)
{
    /*
     * SYSTEM BOOT SEQUENCE
     */

    logger_init(LOG_LEVEL_DEBUG);
    LOG_INFO("Booting UART Gateway system...");
    wifi_init();
    http_server_start();
    /*
     * Initialize core subsystems
     */

    uart_init(115200);
    LOG_INFO("UART initialized");

    device_registry_init();
    LOG_INFO("Device registry ready");

    monitor_init();
    LOG_INFO("Monitor ready");

    /*
     * Start main gateway loop (never returns)
     */

    db_init();
    LOG_INFO("Starting gateway runtime loop");
    gateway_run();
}