# cpcd-app Overview

This directory contains host-side CPC application demos that communicate with a
secondary MCU through `cpcd` and `libcpc`.

## Folder / Project Usage

| Folder | Purpose | How to use |
|---|---|---|
| `01-cpcd-app-demo/` | Minimal custom-CPC host demo that sends `CPC_COMMAND_GET_CUST_VERSION (0x01)` on endpoint 90 and prints the reply bytes. | `cd 01-cpcd-app-demo && make && ./cpcd_app` |

## Quick Notes

1. Ensure `cpcd` is running and reachable by the selected instance (default: `cpcd_0`).
2. Ensure `libcpc` is installed and discoverable by `pkg-config`.
3. Ensure secondary firmware supports the `CustCpcCommand` protocol on endpoint 90.

## Project Details

- `01-cpcd-app-demo/README.md` — complete setup, protocol notes, expected output, and troubleshooting.

## custom-CPC Reference URL

- Upstream custom-CPC repository: https://github.com/silabs-KrisY/custom_cpc.git
