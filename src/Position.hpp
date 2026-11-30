#pragma once

struct Position {
    int x;
    int y;

    //Pour comparer les positions entre elles
    bool operator==(const Position& other) const {
        return x == other.x && y == other.y;
    }
};