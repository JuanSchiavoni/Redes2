#include "logs.h"

void log_init(const char *ident, int facility) {
    /*
     * LOG_PID  : incluye el PID en cada mensaje → útil para multiconexión
     * LOG_CONS : si syslog no está disponible, cae a /dev/console
     */
    openlog(ident, LOG_PID | LOG_CONS, facility);
}

void log_close(void) {
    closelog();
}