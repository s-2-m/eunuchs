
size_t strlen(const char* str);

const char *byte2hex(uint8_t b, char *buf);
const char *short2hex(uint16_t sh, char *buf);
const char *int2hex(uint32_t in, char *buf);
const char *long2hex(uint64_t l, char *buf);

void dbglong(long long a);
void dbgint(int a);
void dbgshort(short a);
void dbgbyte(char a);

uint32_t mcp(void *src, void *dst, uint32_t size);

const char *int2dec(uint32_t in, char *buf);
