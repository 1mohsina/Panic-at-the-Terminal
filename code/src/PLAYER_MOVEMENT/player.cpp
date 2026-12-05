#include "player.h"
#include <cctype>
#include "../GENERATE_MAZE/maze.h"

player::player()
{
    x=0;
    y=0;
    steps=0;
}

player::player(int startY, int startX)
{
    x=startX;
    y=startY;
    steps=0;
}

void player::reset(int startY, int startX)
{
    x=startX;
    y=startY;
    steps=0;
}

void player::move(int dx, int dy)
{
    x=x+dx;
    y=y+dy;
    steps++;
}

player::MoveResult player::tryMove(char key,const maze& m)
{
    key=(char)tolower((unsigned char)key);

    int dx=0;
    int dy=0;

    if (key=='w')
    {
        dy=-1;
    }
    else if (key=='s')
    {
        dy=1;
    }
    else if (key=='a')
    {
    dx=-1;
    }
    else if (key=='d')
    {
    dx=1;
    }
    else
    {
        return BLOCKED;
    }

    int newY=y+dy;
    int newX=x+dx;
    if (m.isWall(newY,newX))
    {
        return BLOCKED;
    }

    int room=m.roomAt(newY,newX);
    if (room!=-1 && m.getRoomState(room)==ROOM_LOCKED)
    {
        return LOCKED_ROOM;
    }

    move(dx,dy);

    if (room!=-1 && m.getRoomState(room)==ROOM_UNLOCKED)
    {
        return ENTER_ROOM;
    }
    return MOVED;
}

int player::getX()const
{
    return x;
}
int player::getY()const
{
    return y;
}
int player::getSteps()const
{
    return steps;
}