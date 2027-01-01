#pragma once
#include <stddef.h>
#include <stdbool.h>
#include "protocol.h"

void init_stm_bridge(void);
void handle_stm_bridge_loop(void);
bool stm_bridge_send(MsgType type, const void *data, size_t size);