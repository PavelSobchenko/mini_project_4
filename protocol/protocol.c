#include "protocol.h"
#include "string.h"

uint8_t checksum(const void *data, uint32_t len) {
	const uint8_t *b = (const uint8_t *)data;
	uint8_t sum = 0;
	while(len--) sum += *b++;
	return sum;
}

bool parser_feed(Parser *p, uint8_t byte, uint32_t now) {
	if (now - p->last_byte_at > BYTE_TIMEOUT_MS) p->state = RX_START;
	p->last_byte_at = now;

	switch(p->state) {
		case RX_START:
			if (byte == FRAME_START) p->state = RX_TYPE;
			break;
		case RX_TYPE:
			p->type = byte;
			p->sum = byte;
			p->state = RX_SIZE;
			break;
		case RX_SIZE:
			if (byte > MAX_DATA_SIZE) {
				p->state = RX_START;
				break;
			}
			p->size = byte;
			p->sum += byte;
			p->pos = 0;
			p->state = byte > 0 ? RX_DATA : RX_CHECKSUM;
			break;
		case RX_DATA:
			p->data[p->pos++] = byte;
			p->sum += byte;
			if (p->pos == p->size) p->state = RX_CHECKSUM;
			break;
		case RX_CHECKSUM:
			p->state = RX_START;
			return byte == p->sum;
	}

	return false;
}

size_t frame_build(uint8_t *out, MsgType type, const void *data, uint8_t size) {
	out[0] = FRAME_START;
	out[1] = type;
	out[2] = size;
	if (size > 0) memcpy(out + 3, data, size);
	out[3 + size] = checksum(out + 1, 2 + size);
	return 4 + size;
}
