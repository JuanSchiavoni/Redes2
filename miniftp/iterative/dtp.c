#define _GNU_SOURCE
#include "dtp.h"
#include "session.h"
#include "utils.h"
#include "responses.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

int check_credentials(char *user, char *pass) {
  FILE *file;
  char *path = PWDFILE, *line = NULL, cred[100];
  size_t len = 0;
  int found = -1;

  // make the credential string
  sprintf(cred, "%s:%s", user, pass);

  // check if it is present in any ftpusers line
  file = fopen(path, "r");
  if (file == NULL) {
    fprintf(stderr, "Error: no se pudo abrir el archivo de usuarios.\n");
    return -1;
  }

  while (getline(&line, &len, file) != -1) {
    strtok(line, "\n");
    if (strcmp(line, cred) == 0) {
      found = 0;
      break;
    }
  }

  fclose(file);
  if (line) free(line);
  return found;
}

int dtp_open_active(void) {
  ftp_session_t *sess = session_get();

  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("data socket");
    safe_dprintf(sess->control_sock, MSG_425);
    return -1;
  }

  if (connect(sock, (struct sockaddr *)&sess->data_addr,
              sizeof(sess->data_addr)) < 0) {
    perror("data connect");
    close(sock);
    safe_dprintf(sess->control_sock, MSG_425);
    return -1;
  }

  sess->data_sock = sock;
  return 0;
}
