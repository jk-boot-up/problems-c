#ifndef DEFANG_IP_ADDRESS_H
#define DEFANG_IP_ADDRESS_H

/* Replaces every "." of a valid IPv4 address by "[.]". The caller frees the result. */
char *defang_ip_addr(const char *address);

#endif
