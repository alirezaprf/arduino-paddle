# Reading the 8×8 frame

The [sketch](../pong/pong.ino) represents the playfield as `display[y][x]`. The paddles occupy x = 0 and x = 7. A paddle's top coordinate is limited to 0 through 5, so its three LEDs always fit. The ball starts at (3, 3) and travels right.

## From array indices to pins

The original source comments refer to electrical rows and columns. The replay uses the game coordinates, which depend on how the matrix is oriented. For a lit pixel at (x, y), the sketch selects D`y` LOW and sets D`8+x` HIGH.

```mermaid
flowchart LR
    subgraph Inputs
        L["D20 and D21 · left"]
        R["D18 and D19 · right"]
    end
    L --> M["Mega 2560"]
    R --> M
    M --> S["D0–D7 · one LOW"]
    M --> P["D8–D15 · HIGH for lit pixels"]
    S --> LED["8 × 8 matrix"]
    P --> LED
```

Consider the opening frame in the replay. The right paddle has moved down one position. On line 3 the ball occupies x = 4, and both paddles intersect that line. During the one-millisecond hold, D3 is LOW and D8, D12 and D15 are HIGH. The recorder samples these levels at each delay. It checks all eight scan lines in order before comparing the reconstructed frame with the expected positions.

## Contact changes the return angle

| Hit at | Vertical state `u` | Next y |
| --- | ---: | --- |
| Upper tip | 1 | y − 1 |
| Center | 0 | y |
| Lower tip | −1 | y + 1 |

A paddle reverses horizontal travel. After a contact, reaching y = 0 or y = 7 reverses the vertical state. A miss becomes a reset when the ball moves beyond x = 0 or x = 7.

### Why a single pixel needs a memory

When the ball covers a paddle, `last_value` remembers what was underneath. On the next ball step, the sketch restores that value. But the paddle can move between ball steps. Restoring the previous value would leave a bright dot where the paddle used to be.

The regression test places the ball on the right paddle's top pixel, moves the paddle down one row, and advances the ball. The old pixel must go dark. The publication fix updates `last_value` when the paddle moves under the ball. The other firmware change makes the pin helpers return `void` because neither returns a value.

## Replay timing

Run `./build/matrix --trace` to print one line of 64 bits per ball step and a `reset` marker for the blank interval. The renderer holds each step for 170 ms and stretches the reset so the sequence is readable. This is a deterministic GPIO simulation. It does not measure a physical refresh rate.

[Return to the project](../README.md)
