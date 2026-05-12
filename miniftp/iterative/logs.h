#ifndef LOGS_H
#define LOGS_H

#include <syslog.h>

/*
 * log_init  – Abre la conexión con syslog.
 *             ident   : prefijo que aparece en cada línea del log (ej: "ftpd")
 *             facility: LOG_DAEMON para demonios, LOG_USER para pruebas
 */
void log_init(const char *ident, int facility);

/*
 * log_close – Cierra la conexión con syslog. Llamar al salir del proceso.
 */
void log_close(void);

/*
 * Macros que envuelven syslog() con cada nivel de severidad.
 * Se usan exactamente igual que printf:
 *
 *   log_info("Listening on %s:%d", ip, port);
 *   log_err("bind failed: %m");   <- %m inserta strerror(errno) automático
 */
#define log_debug(fmt, ...)   syslog(LOG_DEBUG,   fmt, ##__VA_ARGS__)
#define log_info(fmt, ...)    syslog(LOG_INFO,    fmt, ##__VA_ARGS__)
#define log_warning(fmt, ...) syslog(LOG_WARNING, fmt, ##__VA_ARGS__)
#define log_err(fmt, ...)     syslog(LOG_ERR,     fmt, ##__VA_ARGS__)

#endif /* LOGS_H */