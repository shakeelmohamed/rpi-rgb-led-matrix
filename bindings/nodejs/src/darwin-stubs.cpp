// Stub implementation for macOS/Darwin development
// This provides minimal functionality for testing without GPIO hardware

#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <unistd.h>

// Stub functions missing on macOS
extern "C" {
    char *strchrnul(const char *s, int c) {
        char *result = const_cast<char*>(strchr(s, c));
        return result ? result : const_cast<char*>(s + strlen(s));
    }
    
    int getresuid(uid_t *ruid, uid_t *euid, uid_t *suid) {
        *ruid = getuid();
        *euid = geteuid();
        *suid = getuid();
        return 0;
    }
    
    int getresgid(gid_t *rgid, gid_t *egid, gid_t *sgid) {
        *rgid = getgid();
        *egid = getegid();
        *sgid = getgid();
        return 0;
    }
    
    int setresuid(uid_t ruid, uid_t euid, uid_t suid) {
        return setuid(ruid); // Simplified
    }
    
    int setresgid(gid_t rgid, gid_t egid, gid_t sgid) {
        return setgid(rgid); // Simplified
    }
}