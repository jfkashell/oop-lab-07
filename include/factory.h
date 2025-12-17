#pragma once
#include "npc.h"
#include <memory>
#include <vector>
#include <string>

class NpcFactory {
public:
    static std::shared_ptr<Npc> create(NpcType type,
                                       const std::string& name,
                                       double x, double y);

    static void saveToFile(const std::vector<std::shared_ptr<Npc>>& npcs,
                           const std::string& filename);

    static std::vector<std::shared_ptr<Npc>> loadFromFile(const std::string& filename);
};

NpcType npcTypeFromString(const std::string& s);
std::string npcTypeToString(NpcType t);
