#include "XPlaneClient.h"
#include <winsock2.h>
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <math.h>


static SOCKET udp_socket = INVALID_SOCKET;
static struct sockaddr_in xplane_address;
static bool winsock_started = false;

static Dataref datarefs[RREFID_COUNT] = {
    [RREFID_HEADING] = { .name = "sim/cockpit2/autopilot/heading_dial_deg_mag_pilot", .min = 0.0f, .max = 360.0f, .step = 1.0f, .tolerance = HEADING_TOLERANCE, .wrap = true, .UDPfrecuency = RREF_RATE_FAST},
    [RREFID_HEADING_B738] = { .name = "laminar/B738/autopilot/mcp_hdg_dial", .min = 0.0f, .max = 360.0f, .step = 1.0f, .tolerance = HEADING_TOLERANCE, .wrap = true, .UDPfrecuency = RREF_RATE_FAST },
    [RREFID_OBS1_1]  = { .name = "sim/cockpit/radios/nav1_obs_degm", .master = RREFID_OBS1_2, .min = 0.0f, .max = 360.0f, .step = 1.0f, .tolerance = HEADING_TOLERANCE, .wrap = true, .UDPfrecuency = RREF_RATE_FAST },
    [RREFID_OBS1_2]  = { .name = "sim/cockpit2/radios/actuators/nav1_course_deg_mag_pilot", .min = 0.0f, .max = 360.0f, .step = 1.0f, .tolerance = HEADING_TOLERANCE, .wrap = true, .UDPfrecuency = RREF_RATE_FAST },
    [RREFID_ALT_B738] = { .name = "laminar/B738/autopilot/mcp_alt_dial", .min = 0.0f, .max = 50000.0f, .step = 100.0f, .tolerance = 10.0f, .wrap = false , .UDPfrecuency = RREF_RATE_NORMAL},
    [RREFID_SPD_B738] = { .name = "laminar/B738/autopilot/mcp_speed_dial_kts_mach", .min = 0.0f, .max = 340.0f, .step = 1.0f, .tolerance = 0.005f, .wrap = false, .UDPfrecuency = RREF_RATE_NORMAL },
    [RREFID_ALT_SR22] = { .name = "sim/cockpit/autopilot/altitude", .min = -1000.0f, .max = 100000.0f, .step = 100.0f, .tolerance = 0.5f, .wrap = false, .UDPfrecuency = RREF_RATE_NORMAL },
    [RREFID_ALT_GENERIC] = { .name = "sim/cockpit/autopilot/altitude", .min = 0.0f, .max = 50000.0f,  .step = 100.0f, .tolerance = 1.0f, .wrap = false, .UDPfrecuency = RREF_RATE_NORMAL }
};

static DWORD last_rref_activity = 0;

static bool send_packet(const char *packet, int length){
    if (udp_socket == INVALID_SOCKET) {
        return false;
    }

    return sendto(
        udp_socket,
        packet,
        length,
        0,
        (struct sockaddr *)&xplane_address,
        sizeof(xplane_address)
    ) != SOCKET_ERROR;
}


static float dataref_apply_limits(const Dataref *d, float value){
    if (d->wrap) {
        float range = d->max - d->min;

        value = fmodf(value - d->min, range);

        if (value < 0.0f) {
            value += range;
        }

        return value + d->min;
    }

    if (value < d->min) {
        return d->min;
    }

    if (value > d->max) {
        return d->max;
    }

    return value;
}

static float dataref_delta(const Dataref *d, float a, float b){
    float difference = a - b;

    if (d->wrap) {
        float range = d->max - d->min;

        difference = fmodf(difference, range);

        if (difference > range / 2.0f) {
            difference -= range;
        } else if (difference < -range / 2.0f) {
            difference += range;
        }
    }

    return difference;
}


static bool request_rreff(RREFID id, int freq){
    char packet[RREF_PACKET_SIZE] = {0};

    int32_t frequency = freq;
    int32_t index = id;

    memcpy(packet, "RREF", 4);
    packet[4] = '\0';

    memcpy(packet + 5, &frequency, sizeof(frequency));
    memcpy(packet + 9, &index, sizeof(index));

    if (id <= 0 || id >= RREFID_COUNT || !datarefs[id].name){
        printf("invalid RREF id for UDP request\n");
        return false;
    }
    memcpy(packet + 13, datarefs[id].name, strlen(datarefs[id].name));

    return send_packet(packet, sizeof(packet));
}

static bool write_dref(RREFID id, float value){
    char packet[DREF_PACKET_SIZE] = {0};

    memcpy(packet, "DREF", 4);
    packet[4] = '\0';

    memcpy(packet + 5, &value, sizeof(value));

    if (id <= 0 || id >= RREFID_COUNT || !datarefs[id].name){
        printf("invalid RREF id for DREF write\n");
        return false;
    }
    memcpy(packet + 9, datarefs[id].name, strlen(datarefs[id].name));

    return send_packet(packet, sizeof(packet));
}

static bool XPlaneClient_init_subscriptions(void){
    last_rref_activity = GetTickCount();

    for (int id = 1; id < RREFID_COUNT; id++){
        if (!datarefs[id].name){
            continue;
        }
        if (!request_rreff((RREFID)id, datarefs[id].UDPfrecuency)){
            printf("Failed to request dataref %s.\n", datarefs[id].name);
            return false;
        }
    }

    return true;
}

bool XPlaneClient_init(const char *ip, unsigned short port){
    WSADATA wsa;

    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        printf("Winsock initialization failed.\n");
        return false;
    }

    winsock_started = true;

    udp_socket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);

    if (udp_socket == INVALID_SOCKET) {
        printf("UDP socket creation failed: %d\n", WSAGetLastError());
        XPlaneClient_close();
        return false;
    }

    struct sockaddr_in local_address = {0};

    local_address.sin_family = AF_INET;
    local_address.sin_port = htons(LOCAL_UDP_PORT);
    local_address.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(udp_socket, (struct sockaddr *)&local_address, sizeof(local_address)) == SOCKET_ERROR){
        printf("UDP bind failed: %d\n", WSAGetLastError());
        XPlaneClient_close();
        return false;
    }

    memset(&xplane_address, 0, sizeof(xplane_address));
    xplane_address.sin_family = AF_INET;
    xplane_address.sin_port = htons(port);
    xplane_address.sin_addr.s_addr = inet_addr(ip);

    if (xplane_address.sin_addr.s_addr == INADDR_NONE) {
        printf("Invalid X-Plane IP address.\n");
        XPlaneClient_close();
        return false;
    }

    u_long nonblocking = 1;

    if (ioctlsocket(udp_socket, FIONBIO, &nonblocking)
        == SOCKET_ERROR) {

        printf("Failed to configure nonblocking UDP socket: %d\n", WSAGetLastError());

        XPlaneClient_close();
        return false;
    }

    if (!XPlaneClient_init_subscriptions()) {
        XPlaneClient_close();
        return false;
    }

    return true;
}


bool XPlaneClient_send_command(const char *command){
    if (udp_socket == INVALID_SOCKET || command == NULL) {
        return false;
    }

    char packet[CMND_PACKET_SIZE];
    size_t command_length = strlen(command);

    if (command_length > sizeof(packet) - 6) {
        return false;
    }

    memcpy(packet, "CMND", 4);
    packet[4] = '\0';
    memcpy(packet + 5, command, command_length + 1);

    return send_packet(packet, (int)(6 + command_length));
}


static void process_rref_packet(const char *packet, int received){
    if (received < 13) {
        return;
    }

    for (int offset = 5; offset + 8 <= received; offset += 8) {

        int32_t index;
        float value;

        memcpy(&index, packet + offset, sizeof(index));
        memcpy(&value, packet + offset + 4, sizeof(value));
        
        // BEGINING OF DIFERENTIAL PROCESSING

        if (index > 0 && index < RREFID_COUNT && datarefs[index].name && value >= datarefs[index].min && value <= datarefs[index].max) {
            Dataref *d = &datarefs[index];
            d->current = value;
            d->valid = true;

            if (d->pending_active && fabsf(dataref_delta(d, value, d->pending)) <= d->tolerance) {
                d->pending_active = false;
            }
        }
    }
    return;
}


void XPlaneClient_poll(void){
    if (udp_socket == INVALID_SOCKET) {
        return;
    }

    char packet[UDP_BUFFER_SIZE];

    for (;;) {
        struct sockaddr_in sender;
        int sender_length = sizeof(sender);

        int received = recvfrom(
            udp_socket,
            packet,
            sizeof(packet),
            0,
            (struct sockaddr *)&sender,
            &sender_length
        );

        if (received == SOCKET_ERROR) {
            int error = WSAGetLastError();

            if (error != WSAEWOULDBLOCK) {
                printf("UDP receive error: %d\n", error);
            }

            break;
        }

        if (sender.sin_addr.s_addr != xplane_address.sin_addr.s_addr) {
            continue;
        }

        if (received >= 4 && memcmp(packet, "RREF", 4) == 0) {
            last_rref_activity = GetTickCount();
            process_rref_packet(packet, received);
        }
    }

    DWORD now = GetTickCount();

    for (int id = 1; id < RREFID_COUNT; id++){
        if (datarefs[id].pending_active && now - datarefs[id].pending_since >= CONFIRM_TIMEOUT) {
            datarefs[id].pending_active = false;
        }
    }

    for (int id = 1; id < RREFID_COUNT; id++){
        Dataref *d = &datarefs[id];

        if (!d->master || !d->valid || d->pending_active) {
            continue;
        }

        Dataref *m = &datarefs[d->master];

        if (!m->valid || m->pending_active) {
            continue;
        }

        if (fabsf(dataref_delta(d, d->current, m->current)) <= d->tolerance) {
            continue;
        }

        if (write_dref((RREFID)id, m->current)) {
            d->pending = m->current;
            d->pending_since = now;
            d->pending_active = true;
        }
    }

    if (now - last_rref_activity >= RESUBSCRIBE_TIMEOUT) {
        XPlaneClient_init_subscriptions();
    }
}


static float get_dataref_step(RREFID id)
{
    if (id == RREFID_SPD_B738) {
        return datarefs[id].current < 10.0f ? 0.01f : 1.0f;
    }

    return datarefs[id].step;
}

bool XPlaneClient_adjust_dataref(RREFID id, int direction){
    if (direction == 0) {
        return true;
    }

    if (id <= 0 || id >= RREFID_COUNT || !datarefs[id].name) {
        return false;
    }

    if (datarefs[id].master) {
        id = (RREFID)datarefs[id].master;
    }

    if (!datarefs[id].valid) {
        return false;
    }

    float base = datarefs[id].pending_active
                    ? datarefs[id].pending
                    : datarefs[id].current;

    if (id == RREFID_SPD_B738 && (base < 10.0f) != (datarefs[id].current < 10.0f)) {
        base = datarefs[id].current;
    }

    float new_value = dataref_apply_limits(
        &datarefs[id],
        base + (float)direction * get_dataref_step(id)
    );

    if (id == RREFID_SPD_B738) {
        if (datarefs[id].current < 10.0f) {
            if (new_value < 0.6f) {
                new_value = 0.6f;
            }

            if (new_value > 0.82f) {
                new_value = 0.82f;
            }
        } else if (new_value < 100.0f) {
            new_value = 100.0f;
        }
    }

    DWORD now = GetTickCount();
    bool success = true;

    for (int i = 1; i < RREFID_COUNT; i++) {
        if (!datarefs[i].name || (i != (int)id && datarefs[i].master != (int)id)) {
            continue;
        }

        if (!write_dref((RREFID)i, new_value)) {
            success = false;
            continue;
        }

        datarefs[i].pending = new_value;
        datarefs[i].pending_since = now;
        datarefs[i].pending_active = true;
    }

    return success;
}


bool XPlaneClient_get_value(RREFID id, float *value){
    if (id <= 0 || id >= RREFID_COUNT || !datarefs[id].name || !datarefs[id].valid || value == NULL) {
        return false;
    }

    *value = datarefs[id].current;
    return true;
}


void XPlaneClient_close(void){
    if (udp_socket != INVALID_SOCKET) {
        closesocket(udp_socket);
        udp_socket = INVALID_SOCKET;
    }

    if (winsock_started) {
        WSACleanup();
        winsock_started = false;
    }
}


uint64_t winMicros(void){
    static LARGE_INTEGER freq;
    LARGE_INTEGER now;

    if (freq.QuadPart == 0) QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&now);

    uint64_t sec = now.QuadPart / freq.QuadPart;
    uint64_t rem = now.QuadPart % freq.QuadPart;

    return sec * 1000000u + rem * 1000000u / freq.QuadPart; 
}