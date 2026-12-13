#include <cstdint>

#if defined(__ANDROID__)
#include <android/log.h>
#define LOG_TAG "EspChest"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#else
#define LOGI(...) ((void)0)
#endif

extern "C" __attribute__((visibility("default")))
const char* espchest_version() {
    return "1.0.0";
}

extern "C" __attribute__((visibility("default")))
bool espchest_is_enabled() {
    return false;
}
