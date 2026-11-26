#ifndef VECTOR_H
#define VECTOR_H

#include <stddef.h>

typedef struct { 
  int *data;
  size_t size;
  size_t capacity;
  size_t elem_size;
} Vector;

void vector_init(Vector *v, size_t elem_size);
void vector_free(Vector *v);

// status code x < 0 == failure
int vector_push(Vector *v, const void *elem);
void* vector_get(Vector *v, size_t i);

#endif
