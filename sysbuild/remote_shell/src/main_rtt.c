/*
 * Copyright (c) 2022 Nordic Semiconductor ASA
 * RTT version for remote_shell
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

#include <stdio.h>
#include <string.h>
#include <zephyr/device.h>
#include <zephyr/kernel.h>
#include <SEGGER_RTT.h>

#include "shell_ipc_host.h"

#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(remote_shell_rtt);

#define RTT_CHANNEL 0
#define RTT_POLL_MS 5

static void ipc_host_receive(const uint8_t *data, size_t len, void *context)
{
	ARG_UNUSED(context);

	if (!data || (len == 0)) {
		return;
	}

	SEGGER_RTT_Write(RTT_CHANNEL, data, len);
}

int main(void)
{
	int err;
	uint8_t buf[64];
	int bytes_read;

	printk("\n*** RTT Shell Bridge ***\n");
	printk("Connecting to network core...\n");

	err = shell_ipc_host_init(ipc_host_receive, NULL);
	if (err) {
		printk("IPC init failed: %d\n", err);
		return 0;
	}

	printk("Connected! Type 'help' for commands.\n\n");

	for (;;) {
		bytes_read = SEGGER_RTT_Read(RTT_CHANNEL, buf, sizeof(buf));
		if (bytes_read > 0) {
			shell_ipc_host_write(buf, bytes_read);
		}
		k_msleep(RTT_POLL_MS);
	}

	return 0;
}
