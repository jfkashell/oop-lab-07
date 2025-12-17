#pragma once
#include <memory>
#include <vector>
#include <string>

class Npc;

class IObserver {
public:
    virtual ~IObserver() = default;
    virtual void onKill(const Npc& killer, const Npc& victim) = 0;
};

class ConsoleObserver : public IObserver {
public:
    void onKill(const Npc& killer, const Npc& victim) override;
};

class FileObserver : public IObserver {
    std::string filename_;
public:
    explicit FileObserver(const std::string& filename = "log.txt");
    void onKill(const Npc& killer, const Npc& victim) override;
};

class Subject {
    std::vector<std::shared_ptr<IObserver>> observers_;
public:
    void addObserver(const std::shared_ptr<IObserver>& obs);
    void notifyKill(const Npc& killer, const Npc& victim);
};
