#define FUNC_STRCMP 0x9056D818 | 1
#define FUNC_SPRINTF 0x905687B4 | 1
#define FUNC_MALLOC 0x9076727C | 1 // We use Java heap allocatlr
#define FUNC_FREE 0x9076732C | 1
#define FUNC_FOPEN 0x90566880 | 1
#define FUNC_FREAD 0x90598460 | 1
#define FUNC_FCLOSE 0x9057E9FC | 1

// Address of global variable where we store pointer to ELFLoader
// Usually it's somewhere near ER_RAM_NOTZI_CB segment end (which is cacheable, but not zero initialized).
#define GLOBAL_VARIABLE 0xA8C27480

#define MODEL_DEFINED 1