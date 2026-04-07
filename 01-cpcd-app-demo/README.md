# CPC Get-Version Demo

A minimal demo that uses **libcpc** to send the `CPC_COMMAND_GET_CUST_VERSION`
command to a secondary MCU through the CPCd daemon, following the same protocol
as `custom_cpc_host --cust_version`.

The app opens user endpoint 0 (ID 90), sends the 1-byte command `0x01`, reads
the binary reply, prints it as hex, and exits.

## Prerequisites

| Requirement | Notes |
|-------------|-------|
| **CPCd** built & running | `cpcd -c /usr/local/etc/cpcd.conf` |
| **libcpc** installed | `make install && ldconfig` in `cpc_daemon/build/` |
| **pkg-config** | Must find `libcpc` (`pkg-config --libs libcpc`) |
| **Secondary firmware** | Must have endpoint 90 (`SL_CPC_ENDPOINT_USER_ID_0`) open and handling `CustCpcCommand` messages |

## Files

| File | Purpose |
|------|---------|
| `cpcd_app.c` | Get-version application source |
| `cpc_commands.h` | `CustCpcCommand` enum (shared with secondary firmware) |
| `Makefile` | Build via `gcc` + `pkg-config` |
| `README.md` | This file |

## Build

```bash
make
```

## Run

```bash
# Use the default instance name (cpcd_0)
./cpcd_app

# Or specify a different instance
./cpcd_app cpcd_1
```

## Expected Output

```text
Connected to CPCd, endpoint 90 opened
Sent command: CPC_COMMAND_GET_CUST_VERSION (0x01)
Reply to command 0x1, len=4: 0x01 0x00 0x00 0x00
```

*(Actual reply bytes depend on the `CUSTOMER_VERSION` defined in the secondary
MCU firmware.)*

## How It Works

1. **`cpc_init()`** — connects to the CPCd daemon over a Unix socket (retries
   up to 5 s).
2. **`cpc_open_endpoint()`** — opens endpoint 90 with TX window 1.
3. **`sendCmd()`** — writes a single byte `0x01`
   (`CPC_COMMAND_GET_CUST_VERSION`) to the endpoint.
4. **`getReply()`** — polls with non-blocking reads at 100 ms intervals (up to
   5 s) until the secondary replies.
5. **Print** — dumps the reply as hex bytes.
6. **`disconnectcpc()`** — closes the endpoint and waits for it to reach
   `SL_CPC_STATE_CLOSED`.

## Protocol Reference

The command byte values are defined in `cpc_commands.h` and must match the
`CustCpcCommand` enum in the secondary MCU firmware (see `custom_cpc`).

| Command | Value | Description |
|---------|-------|-------------|
| `CPC_COMMAND_GET_CUST_VERSION` | `0x01` | Get 32-bit customer version |
| `CPC_COMMAND_GET_SE_VERSION` | `0x02` | Get Secure Element version |
| `CPC_COMMAND_GET_CTUNE_TOKEN` | `0x03` | Read CTUNE manufacturing token |
| … | … | See `cpc_commands.h` for full list |

## Troubleshooting

| Symptom | Likely cause |
|---------|-------------|
| `cpc_init returned with -N` | CPCd is not running or wrong instance name |
| `cpc_open_endpoint returned with -N` | Endpoint 90 not enabled on secondary firmware |
| `read timeout!` | Secondary is not responding (check firmware handles command 0x01) |
| `pkg-config: libcpc not found` | Run `sudo ldconfig` or check `PKG_CONFIG_PATH` |
