#ifndef PLAYER_H
#define PLAYER_H

class maze;

class player
{
private:
    int x;
    int y;
    int steps;

public:
    enum MoveResult
    {
        BLOCKED,
        MOVED,
        ENTER_ROOM,
        LOCKED_ROOM
    };

    player();
    player(int startY, int startX);

    void reset(int startY, int startX);
    void move(int dx, int dy);
    MoveResult tryMove(char key, const maze& m);

    int getX()const;
    int getY()const;
    int getSteps()const;

};

#endif
