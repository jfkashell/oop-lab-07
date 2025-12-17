#include "observer.h"
#include "npc.h"
#include "output_lock.h"
#include <iostream>
#include <fstream>
#include <mutex>

void ConsoleObserver::onKill(const Npc& killer, const Npc& victim) {
    std::lock_guard<std::mutex> lk(g_cout_mutex);
    std::cout << "Event: ";
    killer.print(std::cout);
    std::cout << " killed ";
    victim.print(std::cout);
    std::cout << std::endl;
}

FileObserver::FileObserver(const std::string& filename)
    : filename_(filename) {}

void FileObserver::onKill(const Npc& killer, const Npc& victim) {
    static std::mutex file_mutex;
    std::lock_guard<std::mutex> lk(file_mutex);
    std::ofstream out(filename_, std::ios::app);
    if (!out) return;
    out << "Kill: ";
    killer.print(out);
    out << " -> ";
    victim.print(out);
    out << "\n";
}

void Subject::addObserver(const std::shared_ptr<IObserver>& obs) {
    observers_.push_back(obs);
}

void Subject::notifyKill(const Npc& killer, const Npc& victim) {
    for (auto& obs : observers_) {
        obs->onKill(killer, victim);
    }
}
