#pragma once
class Bear;
class Bittern;
class Desman;

class Visitor {
public:
    virtual ~Visitor() = default;
    virtual void visit(Bear& bear) = 0;
    virtual void visit(Bittern& bittern) = 0;
    virtual void visit(Desman& desman) = 0;
};
