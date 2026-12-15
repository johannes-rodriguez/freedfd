#ifndef FREEDFD_UTILS_COMPAT_H
#define FREEDFD_UTILS_COMPAT_H

#include <cstring>

#if defined(_MSC_VER)
#include <string.h>
namespace dfd::compat {
inline int str_icmp(const char* a, const char* b) {
    return _stricmp(a, b);
}
} // namespace dfd::compat
#else
#include <strings.h>
namespace dfd::compat {
inline int str_icmp(const char* a, const char* b) {
    return strcasecmp(a, b);
}
} // namespace dfd::compat
#endif

#endif // FREEDFD_UTILS_COMPAT_H
