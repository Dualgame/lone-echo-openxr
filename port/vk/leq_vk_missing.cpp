// The functions of the renderer that are not written yet (stubs.S). Each logs its name and its caller once and answers 0, null or 0.0: loud, never silent.
#include <android/log.h>
#include <dlfcn.h>
#include <stdint.h>
extern "C" __attribute__((visibility("hidden"))) void leq_vk_missing(const char *name, void *from) {
    static int count;
    Dl_info info = {};
    dladdr(from, &info);
    __android_log_print(ANDROID_LOG_WARN, "leq", "vk stub %d %s, called at %lx", __atomic_add_fetch(&count, 1, __ATOMIC_RELAXED), name, (unsigned long)((uintptr_t)from - (uintptr_t)info.dli_fbase));
}
