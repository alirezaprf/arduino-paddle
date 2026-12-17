// Host-side Arduino pin recorder. All movement and scanning comes from the sketch.
#include <cassert>
#include <cstdio>
#include <initializer_list>
#include <cstring>

enum { LOW = 0, HIGH = 1, INPUT = 2, OUTPUT = 3 };
int mode[22], level[22], scanned[8][8];
int slices = 0, pauses = 0;

void pinMode(int pin, int value) {
    mode[pin] = value;
    if (value == INPUT) level[pin] = HIGH;
}
void digitalWrite(int pin, int value) {
    assert(pin >= 0 && pin < 16 && mode[pin] == OUTPUT);
    level[pin] = value;
}
int digitalRead(int pin) {
    assert(pin >= 18 && pin <= 21 && mode[pin] == INPUT);
    return level[pin];
}
void delay(int ms) {
    if (ms == 100) {
        ++pauses;
        for (auto &row : scanned) for (int led : row) assert(!led);
        return;
    }
    assert(ms == 1);
    int y = slices++ % 8;
    for (int i = 0; i < 8; ++i) {
        assert(level[i] == (i == y ? LOW : HIGH));
        scanned[y][i] = level[i + 8] == HIGH;
    }
}

#include "../pong/pong.ino"

void check_frame() {
    for (int y = 0; y < 8; ++y) {
        for (int x = 0; x < 8; ++x) {
            bool left = x == 0 && y >= l_stick_y && y < l_stick_y + 3;
            bool right = x == 7 && y >= r_stick_y && y < r_stick_y + 3;
            bool ball = x == ball_pos.x && y == ball_pos.y;
            assert(scanned[y][x] == (left || right || ball));
        }
    }
}

void rally(bool trace) {
    // Drop both paddles once. After two returns, move the right one out of reach.
    for (int tick = 0; tick < 32; ++tick) {
        level[RDp] = (tick == 0 || tick == 13 || tick == 14) ? LOW : HIGH;
        level[LDp] = tick == 1 ? LOW : HIGH;
        int before = slices;
        loop();
        check_frame();
        if (trace) {
            if (slices - before == 32) std::puts("reset");
            for (auto &row : scanned) for (int led : row) std::putchar('0' + led);
            std::putchar('\n');
        }
        level[RDp] = level[LDp] = HIGH;
        loop();
        check_frame();
        if (tick == 3) assert(!ball_pos.r && ball_pos.u == 1);
        if (tick == 6) assert(ball_pos.y == 0 && ball_pos.u == -1);
        if (tick == 10) assert(ball_pos.r && ball_pos.u == -1);
        if (pauses) {
            assert(ball_pos.x == 3 && ball_pos.y == 3);
            assert(l_stick_y == 1 && r_stick_y == 2);
            return;
        }
    }
    assert(false && "script should end with a miss");
}

int main(int argc, char **argv) {
    setup();
    if (argc == 2 && !std::strcmp(argv[1], "--trace")) {
        rally(true);
        return 0;
    }
    for (int i = 0; i < 16; ++i) assert(mode[i] == OUTPUT);
    for (int i = 18; i <= 21; ++i) assert(mode[i] == INPUT);
    update_display();
    assert(slices == 16);
    for (int i = 0; i < 16; ++i) assert(level[i] == (i < 8 ? HIGH : LOW));
    std::puts("PASS  two complete scans and idle pin levels");

    rally(false);
    assert(pauses == 1);
    std::puts("PASS  two returns, wall bounce, miss, blank and restart");

    for (int i = 0; i < 10; ++i) { lu(); ru(); }
    assert(l_stick_y == 0 && r_stick_y == 0);
    for (int i = 0; i < 10; ++i) { ld(); rd(); }
    assert(l_stick_y == 5 && r_stick_y == 5);
    std::puts("PASS  both paddles stop at both limits");

    for (int side : {0, 1}) {
        for (int offset = 0; offset < 3; ++offset) {
            reset();
            int y = (side ? r_stick_y : l_stick_y) + offset;
            ball_pos = {side ? 6 : 1, y, 0, bool(side)};
            ball_update();
            assert(ball_pos.r == !side && ball_pos.u == 1 - offset);
        }
    }
    std::puts("PASS  all six paddle contact zones");

    reset();
    ball_pos = {6, 2, 0, true};
    ball_update();
    rd();
    update_display();
    check_frame();
    ball_update();
    update_display();
    check_frame();
    assert(display[2][7] == 0);
    std::puts("PASS  no ghost LED after moving a paddle under the ball");

    unsigned int state = 17;
    for (int i = 0; i < 10000; ++i) {
        state = state * 1664525u + 1013904223u;
        for (int pin = 18; pin <= 21; ++pin) level[pin] = (state >> (pin + 1)) & 1;
        loop();
        check_frame();
    }
    std::puts("PASS  10,000 loops with deterministic button changes");
}
