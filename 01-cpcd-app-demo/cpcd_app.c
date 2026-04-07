/***************************************************************************//**
 * @file
 * @brief cpcd_app.c – CPC get-version demo
 *
 * Connects to the CPCd daemon via libcpc, opens user endpoint 0 (ID 90),
 * sends the CPC_COMMAND_GET_CUST_VERSION command, reads the reply, and
 * prints the 32-bit customer version. Follows the same protocol as
 * custom_cpc_host --cust_version.
 *
 * Build:  make
 * Usage:  ./cpcd_app [instance_name]
 *         instance_name defaults to "cpcd_0"
 ******************************************************************************/

#include "sl_cpc.h"
#include "cpc_commands.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

/* ------------------------------------------------------------------ */
/*  Configuration                                                       */
/* ------------------------------------------------------------------ */

#define ENABLE_TRACING  false
#define TIMEOUT_SECONDS 5
#define TX_WINDOW_SIZE  1

/* ------------------------------------------------------------------ */
/*  Globals                                                             */
/* ------------------------------------------------------------------ */

static cpc_handle_t   lib_handle;
static cpc_endpoint_t endpoint;

/* ------------------------------------------------------------------ */
/*  Connection helpers (same pattern as custom_cpc_host)                */
/* ------------------------------------------------------------------ */

static void connectcpc(const char *instance)
{
    uint8_t retry = 0;
    int ret;

    do {
        ret = cpc_init(&lib_handle, instance, ENABLE_TRACING, NULL);
        if (ret == 0) {
            break;
        }
        nanosleep((const struct timespec[]){{ 0, 100000000L }}, NULL);
        retry++;
    } while ((ret != 0) && (retry < TIMEOUT_SECONDS));

    if (ret < 0) {
        fprintf(stderr, "cpc_init returned with %d (%s)\n", ret, strerror(-ret));
        exit(EXIT_FAILURE);
    }

    ret = cpc_open_endpoint(lib_handle,
                            &endpoint,
                            SL_CPC_ENDPOINT_USER_ID_0,
                            TX_WINDOW_SIZE);
    if (ret < 0) {
        fprintf(stderr, "cpc_open_endpoint returned with %d\n", ret);
        exit(EXIT_FAILURE);
    }
}

/* ------------------------------------------------------------------ */
/*  Send / Receive helpers                                              */
/* ------------------------------------------------------------------ */

static void sendCmd(uint8_t *buffer, uint8_t len)
{
    cpc_write_endpoint(endpoint, buffer, (size_t)len,
                       CPC_ENDPOINT_WRITE_FLAG_NONE);
}

static ssize_t getReply(uint8_t *buffer)
{
    uint8_t retry = 0;
    ssize_t size;

    do {
        size = cpc_read_endpoint(endpoint,
                                buffer,
                                SL_CPC_READ_MINIMUM_SIZE,
                                CPC_ENDPOINT_READ_FLAG_NON_BLOCKING);
        nanosleep((const struct timespec[]){{ 0, 100000000L }}, NULL);
        retry++;
    } while ((size <= 0) && (retry < TIMEOUT_SECONDS));

    return size;
}

/* ------------------------------------------------------------------ */
/*  Disconnect helper                                                   */
/* ------------------------------------------------------------------ */

static void disconnectcpc(void)
{
    uint8_t retry = 0;
    cpc_endpoint_state_t state;

    cpc_close_endpoint(&endpoint);

    do {
        cpc_get_endpoint_state(lib_handle, SL_CPC_ENDPOINT_USER_ID_0, &state);
        nanosleep((const struct timespec[]){{ 0, 100000000L }}, NULL);
        retry++;
    } while ((state != SL_CPC_STATE_CLOSED) && (retry <= TIMEOUT_SECONDS));
}

/* ------------------------------------------------------------------ */
/*  Main                                                                */
/* ------------------------------------------------------------------ */

int main(int argc, char *argv[])
{
    const char *instance = (argc > 1) ? argv[1] : NULL;
    uint8_t cpc_tx_buf[SL_CPC_READ_MINIMUM_SIZE];
    ssize_t len;

    /* 1. Connect to CPCd and open endpoint 90 */
    connectcpc(instance);
    printf("Connected to CPCd, endpoint 90 opened\n");

    /* 2. Send CPC_COMMAND_GET_CUST_VERSION (0x01) */
    cpc_tx_buf[0] = (uint8_t)CPC_COMMAND_GET_CUST_VERSION;
    sendCmd(cpc_tx_buf, 1);
    printf("Sent command: CPC_COMMAND_GET_CUST_VERSION (0x%02x)\n",
           CPC_COMMAND_GET_CUST_VERSION);

    /* 3. Read reply */
    len = getReply(cpc_tx_buf);
    printf("Reply to command 0x%x, len=%zd: ", CPC_COMMAND_GET_CUST_VERSION, len);

    if (len >= 0) {
        for (ssize_t i = 0; i < len; i++) {
            printf("0x%02x ", cpc_tx_buf[i]);
        }
        printf("\n");
    } else {
        printf("read timeout! cpc_read_endpoint last returned %s\n",
               strerror((int)-len));
    }

    /* 4. Clean disconnect */
    disconnectcpc();

    return EXIT_SUCCESS;
}
