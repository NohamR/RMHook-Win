#include "common.h"

win_sparkle_dll win_sparkle;

extern "C" {
#define DEFINE_FORWARDER_TARGET(name) FARPROC Original_##name = nullptr;
	WIN_SPARKLE_FORWARDER_EXPORTS(DEFINE_FORWARDER_TARGET)
#undef DEFINE_FORWARDER_TARGET
}
