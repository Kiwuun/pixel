#include <stdlib.h>
#include <string.h>
#include "vector.h"

static void *slot(const Vector *v, size_t i) {
  return (char *)v->data + i * v->elem_size;
}

void vector_init(Vector *v, size_t elem_size) {
  v->data = NULL;
  v->size = 0;
  v->capacity = 0;
  v->elem_size = elem_size;
}

void vector_free(Vector *v) {
  if(v->data != NULL) {
    free(v->data);
  }

  v->data = NULL;
  v->capacity = 0;
  v->size = 0;
}

int vector_push(Vector *v, const void *elem) {
  size_t new_capacity = 0;
  if(v->size == v->capacity) {
    if(v->capacity == 0) {
      v->capacity = 256;
    } else {
      new_capacity = v->capacity *= 2;
    }

    void *new_data = realloc(v->data, v->capacity * v->elem_size);
    if(new_data == NULL) {
      return -1;
    }

    v->data = new_data;
  }

  memcpy(slot(v, v->size), elem, v->elem_size);
  v->size++;
  return 0;
}

void* vector_get(Vector *v, size_t i) {
  if(i >= v->size) {
    return NULL;
  }
  
  return slot(v, i);
}
