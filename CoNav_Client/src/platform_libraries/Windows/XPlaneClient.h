#ifndef XPLANECLIENT_H
#define XPLANECLIENT_H

#include <stdbool.h>
#include <winsock2.h>
#include <windows.h>
#include <stdint.h>

// VALUES

#define LOCAL_UDP_PORT 49005
#define XPLANE_UDP_PORT 49000
#define UDP_BUFFER_SIZE 2048

#define RREF_PACKET_SIZE 413
#define DREF_PACKET_SIZE 509
#define CMND_PACKET_SIZE 260

#define RREF_RATE_FAST  20
#define RREF_RATE_NORMAL 10
#define RREF_RATE_SLOW   1

typedef struct {
    const char *name;
    int master;
    float min;
    float max;
    float step;
    float tolerance;
    bool wrap;
    float current;
    bool valid;
    float pending;
    bool pending_active;
    DWORD pending_since;
    uint8_t UDPfrecuency;
} Dataref;

typedef enum {
    RREFID_HEADING = 1,
    RREFID_HEADING_B738,
    RREFID_COM1,
    RREFID_COM2,
    RREFID_OBS1_1,
    RREFID_OBS1_2,
    RREFID_ALT_B738,
    RREFID_SPD_B738,
    RREFID_ALT_SR22,
    RREFID_ALT_GENERIC,
    RREFID_COUNT
} RREFID;

#define CONFIRM_TIMEOUT 2000
#define RESUBSCRIBE_TIMEOUT 2000
#define HEADING_TOLERANCE 0.25f


// FUNCTIONS


bool XPlaneClient_init(const char *ip, unsigned short port);
bool XPlaneClient_send_command(const char *command);

bool XPlaneClient_adjust_dataref(RREFID id, int direction);
bool XPlaneClient_get_value(RREFID id, float *value);

void XPlaneClient_poll(void);
void XPlaneClient_close(void);

uint64_t winMicros(void);

#endif