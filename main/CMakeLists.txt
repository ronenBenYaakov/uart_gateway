idf_component_register(
    SRCS

        app_main.c

        core/gateway.c
        core/parser.c
        core/router.c
        core/device_registry.c
        core/monitor.c

        drivers/uart_driver.c

        utils/logger.c
        utils/time_utils.c

        core/db_engine.c

    INCLUDE_DIRS

        .
        include
        core
        net
        drivers
        utils
        models
)