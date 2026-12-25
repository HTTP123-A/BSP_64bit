/* fake_nvml.c - a stand-in for NVIDIA's libnvidia-ml.so.1 (run.py): two cards, 17 % and 63 % busy */
#include <string.h>
int nvmlInit_v2(void) { return 0; }
int nvmlDeviceGetCount_v2(unsigned* n) { *n = 2; return 0; }
int nvmlDeviceGetHandleByIndex_v2(unsigned i, void** d) { *d = (void*)(size_t)(i + 1); return i > 1; }
int nvmlDeviceGetName(void* d, char* b, unsigned n) { (void)n; strcpy(b, d == (void*)1 ? "NVIDIA First" : "NVIDIA Second"); return 0; }
int nvmlDeviceGetUtilizationRates(void* d, unsigned* r) { r[0] = d == (void*)1 ? 17 : 63; r[1] = 99; return 0; }
