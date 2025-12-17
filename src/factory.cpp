#include "factory.h"
#include "config.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <algorithm>

static void checkCoords(double x, double y) {
    if (x < 0.0 || x >= static_cast<double>(MAP_W) || y < 0.0 || y >= static_cast<double>(MAP_H)) {
        throw std::out_of_range("Coordinates must be in map bounds");
    }
}

std::shared_ptr<Npc> NpcFactory::create(NpcType type,
                                        const std::string& name,
                                        double x, double y) {
    checkCoords(x, y);
    Position pos{x, y};
    switch (type) {
        case NpcType::Bear:
            return std::make_shared<Bear>(name, pos);
        case NpcType::Bittern:
            return std::make_shared<Bittern>(name, pos);
        case NpcType::Desman:
            return std::make_shared<Desman>(name, pos);
        default:
            throw std::runtime_error("Unknown NPC type");
    }
}

NpcType npcTypeFromString(const std::string& s) {
    std::string up = s;
    std::transform(up.begin(), up.end(), up.begin(), ::toupper);
    if (up == "BEAR") return NpcType::Bear;
    if (up == "BITTERN") return NpcType::Bittern;
    if (up == "DESMAN") return NpcType::Desman;
    throw std::runtime_error("Unknown NPC type string: " + s);
}

std::string npcTypeToString(NpcType t) {
    switch (t) {
        case NpcType::Bear: return "Bear";
        case NpcType::Bittern: return "Bittern";
        case NpcType::Desman: return "Desman";
        default: return "Unknown";
    }
}

void NpcFactory::saveToFile(const std::vector<std::shared_ptr<Npc>>& npcs,
                            const std::string& filename) {
    std::ofstream out(filename);
    if (!out) {
        throw std::runtime_error("Cannot open file for writing: " + filename);
    }

    for (const auto& npc : npcs) {
        Position p = npc->position();
        out << npcTypeToString(npc->type()) << " "
            << npc->name() << " "
            << p.x << " " << p.y << "\n";
    }
}

std::vector<std::shared_ptr<Npc>>
NpcFactory::loadFromFile(const std::string& filename) {
    std::ifstream in(filename);
    if (!in) {
        throw std::runtime_error("Cannot open file for reading: " + filename);
    }

    std::vector<std::shared_ptr<Npc>> result;
    std::string typeStr, name;
    double x, y;

    while (in >> typeStr >> name >> x >> y) {
        NpcType t = npcTypeFromString(typeStr);
        result.push_back(create(t, name, x, y));
    }

    return result;
}
