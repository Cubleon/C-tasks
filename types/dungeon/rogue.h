#pragma once

#include "dungeon.h"
#include <cstddef>
#include <queue>

#include <stdexcept>
#include <unordered_map>
#include <vector>

struct State {
    Door* door;
    bool blocked;

    State(Door* door, bool blocked) : door(door), blocked(blocked) {
    }
};

Room* FindFinalRoom(Room* starting_room) {

    if (starting_room->IsFinal()) {
        return starting_room;
    }

    std::queue<State> q;
    std::vector<std::string> cur_keys;
    std::unordered_map<Room*, bool> visited;
    std::unordered_map<Door*, bool> processed;

    size_t cur_blocked = 0;

    for (size_t i = 0; i < starting_room->NumDoors(); ++i) {
        if (starting_room->GetDoor(i)->IsOpen()) {
            q.emplace(starting_room->GetDoor(i), false);
        } else {
            q.emplace(starting_room->GetDoor(i), true);
            ++cur_blocked;
        }
    }

    for (size_t i = 0; i < starting_room->NumKeys(); ++i) {
        cur_keys.emplace_back(starting_room->GetKey(i));
    }

    while (!q.empty()) {
        State cur = q.front();

        if (cur.blocked) {
            size_t j = 0;
            while (j < cur_keys.size() && !cur.door->IsOpen()) {
                cur.door->TryOpen(cur_keys[j]);
                ++j;
            }
        }
        q.pop();

        if (cur.door->IsOpen()) {
            --cur_blocked;
            Room* room = cur.door->GoThrough();
            if (visited[room]) {
                continue;
            }
            if (room->IsFinal()) {
                return room;
            }
            for (size_t i = 0; i < room->NumKeys(); ++i) {
                cur_keys.emplace_back(room->GetKey(i));
            }
            for (size_t i = 0; i < room->NumDoors(); ++i) {
                if (!processed[room->GetDoor(i)]) {
                    processed[room->GetDoor(i)] = true;
                    if (room->GetDoor(i)->IsOpen()) {
                        q.emplace(room->GetDoor(i), false);
                    } else {
                        q.emplace(room->GetDoor(i), true);
                        ++cur_blocked;
                    }
                }
            }
        } else {
            q.push(cur);
        }

        if (cur_blocked == q.size()) {
            return nullptr;
        }
    }

    return nullptr;
}
