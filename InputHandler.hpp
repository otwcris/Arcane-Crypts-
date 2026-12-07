#pragma once

#ifdef _WIN32
#include <conio.h>
#else
#include <fcntl.h>
#include <termios.h>
#include <unistd.h>
#endif

#include <vector>

class InputHandler {
public:
    InputHandler() {
#ifndef _WIN32
        tcgetattr(STDIN_FILENO, &origTerm_);
        termios raw = origTerm_;
        raw.c_lflag &= static_cast<unsigned long>(~(ICANON | ECHO));
        raw.c_cc[VMIN] = 0;
        raw.c_cc[VTIME] = 0;
        tcsetattr(STDIN_FILENO, TCSANOW, &raw);

        origFlags_ = fcntl(STDIN_FILENO, F_GETFL, 0);
        fcntl(STDIN_FILENO, F_SETFL, origFlags_ | O_NONBLOCK);
#endif
    }

    ~InputHandler() {
#ifndef _WIN32
        tcsetattr(STDIN_FILENO, TCSANOW, &origTerm_);
        fcntl(STDIN_FILENO, F_SETFL, origFlags_);
#endif
    }

    InputHandler(const InputHandler&) = delete;
    InputHandler& operator=(const InputHandler&) = delete;

    std::vector<int> pollKeys() const {
        std::vector<int> keys;
#ifdef _WIN32
        while (_kbhit()) {
            int ch = _getch();
            if (ch == 0 || ch == 224) {
                int ext = _getch();
                if (ext == 72) keys.push_back(KEY_UP);
                else if (ext == 80) keys.push_back(KEY_DOWN);
                else if (ext == 75) keys.push_back(KEY_LEFT);
                else if (ext == 77) keys.push_back(KEY_RIGHT);
            } else {
                keys.push_back(ch);
            }
        }
#else
        char buf[64];
        ssize_t n = read(STDIN_FILENO, buf, sizeof(buf));
        for (ssize_t i = 0; i < n; ++i) {
            if (buf[i] == '\x1b' && i + 2 < n && buf[i + 1] == '[') {
                char code = buf[i + 2];
                if (code == 'A') keys.push_back(KEY_UP);
                else if (code == 'B') keys.push_back(KEY_DOWN);
                else if (code == 'C') keys.push_back(KEY_RIGHT);
                else if (code == 'D') keys.push_back(KEY_LEFT);
                i += 2;
            } else {
                keys.push_back(static_cast<unsigned char>(buf[i]));
            }
        }
#endif
        return keys;
    }

    static constexpr int KEY_UP = 1001;
    static constexpr int KEY_DOWN = 1002;
    static constexpr int KEY_LEFT = 1003;
    static constexpr int KEY_RIGHT = 1004;

private:
#ifndef _WIN32
    termios origTerm_{};
    int origFlags_ = 0;
#endif
};
