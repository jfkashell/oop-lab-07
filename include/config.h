#pragma once

#include "npc.h"

constexpr int MAP_W = 100;
constexpr int MAP_H = 100;

inline double moveDistance(NpcType t) {
    switch (t) {
        case NpcType::Bear: return 5.0;
        case NpcType::Bittern: return 50.0;
        case NpcType::Desman: return 5.0;
        default: return 1.0;
    }
}

inline double killDistance(NpcType t) {
    switch (t) {
        case NpcType::Bear: return 10.0;
        case NpcType::Bittern: return 10.0;
        case NpcType::Desman: return 20.0;
        default: return 1.0;
    }
}
