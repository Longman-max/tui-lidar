#pragma once

#include <sys/ioctl.h>
#include <unistd.h>

struct TerminalSize {
    int width;
    int height;
};

class TerminalUtils {
public:
    static TerminalSize getTerminalSize() {
        struct winsize w;
        if (isatty(STDOUT_FILENO)) {
            if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == 0) {
                if (w.ws_col > 0 && w.ws_row > 0) {
                    return {w.ws_col, w.ws_row};
                }
            }
        }
        // Fallback to a standard sensible dimension if query fails
        return {80, 24};
    }
};
