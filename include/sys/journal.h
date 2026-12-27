#define JOURNAL_BASE 0x8000
#define JOURNAL_SIZEMIN 1024

#define JOURNAL_CREATED 0x0001
#define JOURNAL_ACTIVE  0x0002

#define SECTION_MEMPAGE 0x00000001

struct _journal {
  uint16_t size;
  uint16_t status;
  uint16_t offsets[8];
  //infopage
  struct mempage *memptr;
  //callout *calloutpage;
  //devicepage
  //timerpage
  //allocpage
  //ints
  //
  void *end;
};

int journalwrite(void *src, int size, int section);
