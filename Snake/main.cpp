#include <iostream>
#include <unistd.h>

#define W 40
#define H 20

char map[H][W];

#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/select.h>
#include <termios.h>
#include <queue>

struct termios orig_termios;

void reset_terminal_mode()
{
    tcsetattr(0, TCSANOW, &orig_termios);
}

void set_conio_terminal_mode()
{
    struct termios new_termios;

    /* take two copies - one for now, one for later */
    tcgetattr(0, &orig_termios);
    memcpy(&new_termios, &orig_termios, sizeof(new_termios));

    /* register cleanup handler, and set the new terminal mode */
    atexit(reset_terminal_mode);
    cfmakeraw(&new_termios);
    tcsetattr(0, TCSANOW, &new_termios);
}

int kbhit()
{
    struct timeval tv = { 0L, 0L };
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(0, &fds);
    return select(1, &fds, NULL, NULL, &tv) > 0;
}

int getch()
{
    int r;
    unsigned char c;
    if ((r = read(0, &c, sizeof(c))) < 0) {
        return r;
    } else {
        return c;
    }
}

void init_map()
{
    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            if (i == 0 || j == 0 || i == H - 1 || j == W - 1)
                map[i][j] = '#';
            else
                map[i][j] = ' ';
        }
    }
}

struct Pos
{
    int x, y;
};


struct Player
{
    bool gameOver;
    int score;
    int dx, dy;
    int x, y;
    std::queue<Pos> head;

    Player(int x, int y)
        : gameOver(true)
        , score(0)
        , dy(0)
        , dx(1)
        , x(x)
        , y(y)
    {
        head.push(Pos{x, y});
        map[y][x] = '*';
        GenFrute();
    }

    void Update()
    {
        map[head.front().y][head.front().x] = ' ';
        head.pop();
        x += dx;
        y += dy;

        if (x == 0 || y == 0 || x == W - 1 || y == H - 1) {
            gameOver = false;
            return ;
        }

        if (map[y][x] == '*') {
            gameOver = false;
            return ;
        }

        if (map[y][x] == 'f') {
            head.push(Pos{x, y});
            score += 10;
            GenFrute();
        }
        map[y][x] = '*';
        head.push(Pos{x, y});
    }

    void Move(char c)
    {
        if (c == 'a' && dy != 0) {
            dx = -1;
            dy = 0;
        }
        else if (c == 's' && dx != 0) {
            dx = 0;
            dy = 1;
        }
        else if (c == 'd' && dy != 0) {
            dx = 1;
            dy = 0;
        }
        else if (c == 'w' && dx != 0) {
            dx = 0;
            dy = -1;
        }
    }

    void GenFrute()
    {
        int x, y;

        do {
            x = rand() % W;
            y = rand() % H;
        } while (map[y][x] != ' ');

        map[y][x] = 'f';
    }

};

void print_map(Player& player)
{
    std::cout << "Score: " << player.score << "\r\n";
    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            std::cout << map[i][j];
        }
        // for cursor line
        std::cout << "\r\n";
    }
}

int main()
{
    srand(time(NULL));
    set_conio_terminal_mode();
    init_map();
    Player player(5, 5);
    while (player.gameOver) {

        system("clear");

        if (kbhit()) {
            char c = getch();

            if (c == 'q')
                break ;
            player.Move(c);
        }
        player.Update();
        if (!player.gameOver) {
            std::cout << "Score: " << player.score << "\r\n";
            std::cout << "Game Over!\r\n";
            break ;
        }
        print_map(player);

        usleep(100000);

    }


    reset_terminal_mode();
    return 0;
}