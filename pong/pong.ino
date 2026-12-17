// 8 - 15 : Rows High for on
// 0 - 7  : Cols Low  for on

#define RUp 18
#define RDp 19
#define LUp 20
#define LDp 21

void on(int pin)
{
    if (pin < 8)
        digitalWrite(pin, LOW);
    else
        digitalWrite(pin, HIGH);
}
void off(int pin)
{
    if (!(pin < 8))
        digitalWrite(pin, LOW);
    else
        digitalWrite(pin, HIGH);
}

void setup()
{
    for (int i = 0; i < 16; i++)
    {
        pinMode(i, OUTPUT);
        off(i);
    }
    pinMode(RDp, INPUT);
    pinMode(LDp, INPUT);
    pinMode(RUp, INPUT);
    pinMode(LUp, INPUT);
}

int display[8][8] = {
    0, 0, 0, 0, 0, 0, 0, 0,
    1, 0, 0, 0, 0, 0, 0, 0,
    1, 0, 0, 0, 0, 0, 0, 1,
    1, 0, 0, 0, 0, 0, 0, 1,
    0, 0, 0, 0, 0, 0, 0, 1,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0

};

struct pos
{
    int x, y, u;
    bool r;
};
int last_value = 0;
struct pos ball_pos = {3, 3, 0, true};
int l_stick_y = 1;
int r_stick_y = 2;

void update_display()
{
    for (int k = 0; k < 2; k++)
    {
        for (int i = 0; i < 8; i++)
        {
            on(i);
            for (int j = 8; j < 16; j++)
            {
                if (display[i][j - 8])
                    on(j);
            }
            delay(1);
            off(i);
            for (int j = 8; j < 16; j++)
                off(j);
        }
    }
}

void stick_change(bool r, bool up)
{
    int st = 0;
    int st_pos = l_stick_y;
    if (r)
    {
        st = 7;
        st_pos = r_stick_y;
    }
    if (st_pos == 0 && up)
        return;

    if (st_pos == 5 && !up)
        return;

    if (up)
        st_pos--;
    else
        st_pos++;

    for (int i = 0; i < 8; i++)
    {
        if (i >= st_pos && i <= st_pos + 2)
            display[i][st] = 1;
        else
            display[i][st] = 0;
    }

    // A paddle can move while the ball still occupies its column.
    if (ball_pos.x == st)
    {
        last_value = display[ball_pos.y][st];
        display[ball_pos.y][st] = 1;
    }

    if (r)
    {
        r_stick_y = st_pos;
    }
    else
    {
        l_stick_y = st_pos;
    }
}

void rd() { stick_change(true, false); }
void ru() { stick_change(true, true); }
void ld() { stick_change(false, false); }
void lu() { stick_change(false, true); }

void reset()
{
    ball_pos = {3, 3, 0, true};
    l_stick_y = 1;
    r_stick_y = 2;
    last_value = 0;
    for (int i = 0; i < 8; i++)
        for (int j = 0; j < 8; j++)
            display[i][j] = 0;

    update_display();
    delay(100);
    ld();
    lu();
    rd();
    ru();

}

void ball_update()
{
    display[ball_pos.y][ball_pos.x] = last_value;
    if (ball_pos.u == 1)
        ball_pos.y--;
    else if (ball_pos.u == -1)
        ball_pos.y++;

    if (ball_pos.r)
        ball_pos.x++;
    else
        ball_pos.x--;

    if (ball_pos.x > 7 || ball_pos.x < 0)
    {
        reset();
    }
    if (ball_pos.x == 0)
    {
        if (ball_pos.y == l_stick_y)
        {
            ball_pos.r = true;
            ball_pos.u = 1;
        }

        if (ball_pos.y == l_stick_y + 1)
        {
            ball_pos.r = true;
            ball_pos.u = 0;
        }
        if (ball_pos.y == l_stick_y + 2)
        {
            ball_pos.r = true;
            ball_pos.u = -1;
        }
    }

    if (ball_pos.x == 7)
    {
        if (ball_pos.y == r_stick_y)
        {
            ball_pos.r = false;
            ball_pos.u = 1;
        }

        if (ball_pos.y == r_stick_y + 1)
        {
            ball_pos.r = false;
            ball_pos.u = 0;
        }
        if (ball_pos.y == r_stick_y + 2)
        {
            ball_pos.r = false;
            ball_pos.u = -1;
        }
    }

    if (ball_pos.y == 0 || ball_pos.y == 7)
    {
        ball_pos.u = -ball_pos.u;
    }
    last_value = display[ball_pos.y][ball_pos.x];
    display[ball_pos.y][ball_pos.x] = 1;
}
int clk = 0;
void loop()
{

    if (digitalRead(RDp) == LOW)
    {
        rd();
    }

    if (digitalRead(RUp) == LOW)
    {
        ru();
    }

    if (digitalRead(LDp) == LOW)
    {
        ld();
    }

    if (digitalRead(LUp) == LOW)
    {
        lu();
    }

    if (clk % 2 == 0)
        ball_update();

    update_display();

    clk++;
    clk = clk % 1000;
}
