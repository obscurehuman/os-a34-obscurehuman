#ifndef VMSTAT_H
#define VMSTAT_H
struct vmstat {
  uint64 sz;
  uint64 resident;
  uint64 lazy;
  uint64 ptpages;
  uint64 freepages;
};
#endif
