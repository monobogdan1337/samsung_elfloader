#define FUNC_MALLOC 0xE0042020 | 1 // We use Java heap allocatlr
#define FUNC_FREE 0xE003CD28 | 1
#define FUNC_FOPEN 0xE003CBD0 | 1
#define FUNC_FREAD 0xE003CC80 | 1
#define FUNC_FCLOSE 0xE003C97C | 1

// Address of global variable where we store pointer to ELFLoader
// Usually it's somewhere near ER_RAM_NOTZI_CB segment end (which is cacheable, but not zero initialized).
#define GLOBAL_VARIABLE 0xA8C27480

#define MODEL_DEFINED 1