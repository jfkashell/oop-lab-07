#pragma once
#include "visitor.h"
#include "observer.h"
#include "npc.h"
#include <cstddef>

struct FightTask {
    std::size_t attacker{};
    std::size_t defender{};
};

double distance(const Npc& a, const Npc& b);

class CanKillVisitor : public Visitor {
    NpcType victim_;
    bool result_{false};
public:
    explicit CanKillVisitor(NpcType victim) : victim_(victim) {}
    bool result() const { return result_; }

    void visit(Bear& bear) override;
    void visit(Bittern& bittern) override;
    void visit(Desman& desman) override;
};

bool canKill(const Npc& attacker, const Npc& victim);

int rollD6();
