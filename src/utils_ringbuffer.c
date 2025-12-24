#include "utils_ringbuffer.h"

/* ---------- Internal helpers ---------- */

static inline bool is_power_of_two(uint16_t x) {
    return (x != 0U) && ((x & (x - 1U)) == 0U);
}

static inline uint16_t advance_index(const ringbuffer_t *rb, uint16_t index) {
    if (rb->mask != 0U) {
        return (index + 1U) & rb->mask;      // fast path
    } else {
        return (index + 1U) % rb->max_size;  // generic path
    }
}

/* ---------- Public API ---------- */

void ringbuffer_init(ringbuffer_t *rb, uint8_t *buffer, uint16_t size) {
    rb->buffer   = buffer;
    rb->max_size = size;
    rb->head     = 0U;
    rb->tail     = 0U;
    rb->full     = false;

    rb->mask = is_power_of_two(size) ? (size - 1U) : 0U;
}

bool ringbuffer_push(ringbuffer_t *rb, uint8_t data) {
    rb->buffer[rb->head] = data;

    if (rb->full) {
        rb->tail = advance_index(rb, rb->tail);
    }

    rb->head = advance_index(rb, rb->head);
    rb->full = (rb->head == rb->tail);

    return true;
}

bool ringbuffer_pop(ringbuffer_t *rb, uint8_t *data) {
    if (ringbuffer_is_empty(rb)) {
        return false;
    }

    *data = rb->buffer[rb->tail];
    rb->full = false;
    rb->tail = advance_index(rb, rb->tail);

    return true;
}

bool ringbuffer_peek(const ringbuffer_t *rb, uint8_t *data) {
    if (ringbuffer_is_empty(rb)) {
        return false;
    }

    *data = rb->buffer[rb->tail];
    return true;
}

bool ringbuffer_is_empty(const ringbuffer_t *rb) {
    return (!rb->full && (rb->head == rb->tail));
}

bool ringbuffer_is_full(const ringbuffer_t *rb) {
    return rb->full;
}

uint16_t ringbuffer_size(const ringbuffer_t *rb) {
    if (rb->full) {
        return rb->max_size;
    }

    if (rb->head >= rb->tail) {
        return rb->head - rb->tail;
    } else {
        return rb->max_size + rb->head - rb->tail;
    }
}