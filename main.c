#include "vb.h"

#define MEM_SZ 			(4 * 1024 * 1024)
#define MEM_ALIGN 		4
#define TOKEN_COUNT_ESTIMATE 	1024

typedef enum {
	UNKNOWN,

	PREPROC,
	STRLIT,
	INTLIT,
	IDENT,

	// KW
	TYPEDEF,
	ENUM,
	INT,
	CHAR,
	IF,
	RETURN,

	// SYM
	STAR,
	LCURLY,
	RCURLY,
	LSQUARE,
	RSQUARE,
	LPAREN,
	RPAREN,
	LANGLE,
	RANGLE,
	SEMICOL,
	AND,
	ANDAND,
	OR,
	OROR,
	EQ,
	EQEQ,

	DONE,
} TokenType;

// GENERATED
const char* TokenType_names[] = {
	"UNKNOWN",

	"PREPROC",
	"STRLIT",
	"INTLIT",
	"IDENT",

	// KW
	"TYPEDEF",
	"ENUM",
	"INT",
	"CHAR",
	"IF",
	"RETURN",

	// SYM
	"STAR",
	"LCURLY",
	"RCURLY",
	"LSQUARE",
	"RSQUARE",
	"LPAREN",
	"RPAREN",
	"LANGLE",
	"RANGLE",
	"SEMICOL",
	"AND",
	"ANDAND",
	"OR",
	"OROR",
	"EQ",
	"EQEQ",

	"DONE",
};

typedef struct {
	size_t ptr;
	size_t len;
	TokenType type;
} Token;

typedef struct {
	Token *ptr;
	size_t sz;
	size_t cap;
} TokenArray;

TokenArray token_array_init(size_t cap, Mem *mem) {
	TokenArray res = {0};
	Token *ptr = (Token *)mem_alloc(mem, cap * sizeof(Token));
	if (ptr == NULL) return res;
	res.ptr = ptr;
	res.sz = 0;
	res.cap = cap;
	return res;
}

int token_array_push(TokenArray *array, Token token, Mem *mem) {
	assert(mem_get_curr_ptr(mem) == (uintptr_t)(array->ptr + array->cap));
	if (array->sz == array->cap) {
		LOG_DEBUG("duplicating capacity");
		Token *ptr = (Token *)mem_alloc(mem, array->cap * sizeof(Token));
		if (ptr == NULL) return 1;
		array->cap *= 2;
	}
	array->ptr[array->sz++] = token;
	return 0;
}

TokenArray scan_string8(String8 str, size_t token_count_estimate, Mem *mem) {
	TokenArray array = token_array_init(token_count_estimate, mem);
	// todo
	return array;
}

int main(int argc, char *argv[]) {
	if (argc < 2) {
		printf("usage: vl [file]\n");
		return 1;
	}

	Mem mem;
	if (mem_init(&mem, MEM_SZ, MEM_ALIGN)) {
		LOG_ERROR("mem_init");
		return 1;
	}

	String8 file_str = string8_from_file(argv[1], &mem);
	if (file_str.ptr == NULL) {
		LOG_ERROR2("string8_from_file", argv[1]);
		return 1;
	}

	TokenArray tokens = scan_string8(file_str, 1024, &mem);
	for (size_t i = 0; i < tokens.sz; ++i) {
		Token t = tokens.ptr[i];
		printf("%s - ptr %zu len %zu\n", TokenType_names[t.type], t.ptr, t.len);
	}

	return 0;
}

