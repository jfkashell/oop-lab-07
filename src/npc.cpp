#include "npc.h"

Npc::Npc(std::string name, Position pos)
    : name_(std::move(name)), pos_(pos) {}

void Npc::print(std::ostream& os) const {
    os << name_ << " (" << pos_.x << ", " << pos_.y << ")";
}

std::ostream& operator<<(std::ostream& os, const Npc& npc) {
    npc.print(os);
    return os;
}

void Bear::accept(Visitor& v) { v.visit(*this); }
void Bittern::accept(Visitor& v) { v.visit(*this); }
void Desman::accept(Visitor& v) { v.visit(*this); }

void Bear::print(std::ostream& os) const {
    os << "[Bear] ";
    Npc::print(os);
}

void Bittern::print(std::ostream& os) const {
    os << "[Bittern] ";
    Npc::print(os);
}

void Desman::print(std::ostream& os) const {
    os << "[Desman] ";
    Npc::print(os);
}
