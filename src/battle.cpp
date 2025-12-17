#include "battle.h"
#include <cmath>
#include <random>

double distance(const Npc& a, const Npc& b) {
    Position pa = a.position();
    Position pb = b.position();
    double dx = pa.x - pb.x;
    double dy = pa.y - pb.y;
    return std::sqrt(dx * dx + dy * dy);
}

void CanKillVisitor::visit(Bear& bear) {
    result_ = (victim_ != NpcType::Bear);
}

void CanKillVisitor::visit(Bittern& bittern) {
    result_ = false;
}

void CanKillVisitor::visit(Desman& desman) {
    result_ = (victim_ == NpcType::Bear);
}

bool canKill(const Npc& attacker, const Npc& victim) {
    CanKillVisitor v(victim.type());
    const_cast<Npc&>(attacker).accept(v);
    return v.result();
}

int rollD6() {
    thread_local std::mt19937 rng{std::random_device{}()};
    std::uniform_int_distribution<int> d(1, 6);
    return d(rng);
}
