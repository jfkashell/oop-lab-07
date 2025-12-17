#pragma once
#include <string>
#include <memory>
#include <iostream>

#include "visitor.h"

enum class NpcType {
    Bear,
    Bittern,
    Desman
};

struct Position {
    double x{};
    double y{};
};

class Npc {
protected:
    std::string name_;
    Position pos_;
public:
    Npc(std::string name, Position pos);
    virtual ~Npc() = default;

    const std::string& name() const { return name_; }
    Position position() const { return pos_; }
    void setPosition(Position p) { pos_ = p; }

    virtual NpcType type() const = 0;

    virtual void print(std::ostream& os) const;
    virtual void accept(Visitor& v) = 0;
};

std::ostream& operator<<(std::ostream& os, const Npc& npc);

class Bear : public Npc {
public:
    using Npc::Npc;
    NpcType type() const override { return NpcType::Bear; }
    void accept(Visitor& v) override;
    void print(std::ostream& os) const override;
};

class Bittern : public Npc {
public:
    using Npc::Npc;
    NpcType type() const override { return NpcType::Bittern; }
    void accept(Visitor& v) override;
    void print(std::ostream& os) const override;
};

class Desman : public Npc {
public:
    using Npc::Npc;
    NpcType type() const override { return NpcType::Desman; }
    void accept(Visitor& v) override;
    void print(std::ostream& os) const override;
};
