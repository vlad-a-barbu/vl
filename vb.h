#ifndef VB_H
#define VB_H

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <assert.h>

// BEGIN LOG

#define LOG(lvl, m1) 			printf("[%s @ %s @ %d] %s | %s\n", lvl, __FILE__, __LINE__,  __func__, m1);
#define LOG2(lvl, m1, m2) 		printf("[%s @ %s @ %d] %s | %s | %s\n", lvl, __FILE__, __LINE__, __func__, m1, m2);
#define LOG3(lvl, m1, m2, m3) 		printf("[%s @ %s @ %d] %s | %s | %s | %s\n", lvl, __FILE__, __LINE__, __func__, m1, m2, m3);

#define LOG_DEBUG(m1) 			LOG("DEBUG", m1);
#define LOG_DEBUG2(m1, m2) 		LOG2("DEBUG", m1, m2);
#define LOG_DEBUG3(m1, m2, m3) 		LOG3("DEBUG", m1, m2, m3);

#define LOG_INFO(m1) 			LOG("INFO", m1);
#define LOG_INFO2(m1, m2) 		LOG2("INFO", m1, m2);
#define LOG_INFO3(m1, m2, m3) 		LOG3("INFO", m1, m2, m3);

#define LOG_WARNING(m1) 		LOG("WARNING", m1);
#define LOG_WARNING2(m1, m2)		LOG2("WARNING", m1, m2);
#define LOG_WARNING3(m1, m2, m3) 	LOG3("WARNING", m1, m2, m3);

#define LOG_ERROR(m1) 			LOG("ERROR", m1);
#define LOG_ERROR2(m1, m2) 		LOG2("ERROR", m1, m2);
#define LOG_ERROR3(m1, m2, m3) 		LOG3("ERROR", m1, m2, m3);

// END LOG

// BEGIN MEM

#define ALIGN_BY(sz, by) (((sz) + (by) - 1) / (by) * (by))

typedef struct {
	char   *ptr;
	size_t sz;
	size_t curr;
	size_t prev;
	size_t align;
} Mem;

int mem_init(Mem *mem, size_t sz, size_t align) {
	char *buff = (char *)calloc(sz, sizeof(char));
	if (buff == NULL) return 1;
	Mem res = { 
		.ptr = buff, 
		.sz = sz, 
		.curr = 0, 
		.prev = 0, 
		.align = align 
	};
	*mem = res;
	return 0;
}

Mem mem_from_buff(char *buff, size_t sz, size_t align) {
	memset(buff, 0, sz);
	Mem mem = { 
		.ptr = buff, 
		.sz = sz, 
		.curr = 0, 
		.prev = 0, 
		.align = align 
	};
	return mem;
}

void mem_deinit(Mem *mem) {
	free(mem->ptr);
	mem->ptr = NULL;
	mem->sz = 0;
	mem->curr = 0;
	mem->prev = 0;
	mem->align = 0;
}

void *mem_alloc(Mem *mem, size_t sz) {
	sz = ALIGN_BY(sz, mem->align);
	if (mem->curr + sz > mem->sz) return NULL;
	void *res = (void *)(mem->ptr + mem->curr);
	mem->curr += sz;
	return res;
}

Mem *mem_child(Mem *mem, size_t sz, size_t align) {
	Mem *child = (Mem *)mem_alloc(mem, sizeof(Mem) + sz);
	if (child == NULL) return NULL;
	child->ptr = (char *)child + sizeof(Mem);
	child->sz = sz;
	child->curr = 0;
	child->prev = 0;
	child->align = align;
	return child;
}

void mem_reset(Mem *mem) {
	mem->curr = 0;
	mem->prev = 0;
}

static inline void mem_save_state(Mem *mem) {
	mem->prev = mem->curr;
}

static inline void mem_restore_state(Mem *mem) {
	mem->curr = mem->prev;
}

static inline uintptr_t mem_get_curr_ptr(Mem *mem) {
	return (uintptr_t)(mem->ptr + mem->curr);
}

// END MEM

// BEGIN STRING

typedef struct {
	char *ptr;
	size_t len;
} String8;

String8 string8_from_file(const char *path, Mem *mem) {
	String8 res = {0};
	FILE *f = fopen(path, "r");
	if (f == NULL) return res;
	fseek(f, 0, SEEK_END);
	size_t sz = ftell(f);
	fseek(f, 0, SEEK_SET);
	mem_save_state(mem);
	char *buff = (char *)mem_alloc(mem, sz);
	if (buff == NULL) {
		fclose(f);
		return res;
	}
	size_t read_sz = fread(buff, sizeof(char), sz, f);
	if (read_sz < sz) {
		mem_restore_state(mem);
		fclose(f);
		return res;
	}
	res.ptr = buff;
	res.len = sz;
	return res;
}

// END STRING

#endif
