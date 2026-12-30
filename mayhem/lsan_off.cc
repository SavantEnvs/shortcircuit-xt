// Leak detection is off for every target (SPEC §6.2 item 15); ASan and UBSan stay active.
// Default visibility: the project builds with -fvisibility=hidden, which would otherwise make this symbol local.
extern "C" __attribute__((visibility("default"), used)) int __lsan_is_turned_off() { return 1; }
