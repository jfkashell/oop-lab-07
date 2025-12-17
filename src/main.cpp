#include <chrono>
#include <condition_variable>
#include <deque>
#include <iostream>
#include <memory>
#include <random>
#include <shared_mutex>
#include <string>
#include <atomic>
#include <thread>
#include <vector>

#include "battle.h"
#include "config.h"
#include "factory.h"
#include "observer.h"
#include "output_lock.h"

std::mutex g_cout_mutex;

struct GameState {
    std::vector<std::shared_ptr<Npc>> npcs;
    std::vector<bool> alive;
    Subject subject;
    mutable std::shared_mutex mtx;
};

struct TaskQueue {
    std::deque<FightTask> q;
    std::mutex mtx;
    std::condition_variable cv;

    void push(FightTask t) {
        {
            std::lock_guard<std::mutex> lk(mtx);
            q.push_back(t);
        }
        cv.notify_one();
    }

    bool pop(FightTask& out, const std::atomic<bool>& stop_flag) {
        std::unique_lock<std::mutex> lk(mtx);
        cv.wait(lk, [&] { return stop_flag.load() || !q.empty(); });
        if (q.empty()) return false;
        out = q.front();
        q.pop_front();
        return true;
    }
};

static char npcChar(NpcType t) {
    switch (t) {
        case NpcType::Bear: return 'B';
        case NpcType::Bittern: return 'I';
        case NpcType::Desman: return 'D';
        default: return '?';
    }
}

static void printMap(const GameState& st, int sec) {
    constexpr int GRID_W = 25;
    constexpr int GRID_H = 25;
    constexpr double CELL_W = static_cast<double>(MAP_W) / GRID_W;
    constexpr double CELL_H = static_cast<double>(MAP_H) / GRID_H;

    std::vector<std::string> grid(GRID_H, std::string(GRID_W, '.'));

    {
        std::shared_lock<std::shared_mutex> lk(st.mtx);
        for (std::size_t i = 0; i < st.npcs.size(); ++i) {
            if (!st.alive[i]) continue;
            Position p = st.npcs[i]->position();
            int cx = static_cast<int>(p.x / CELL_W);
            int cy = static_cast<int>(p.y / CELL_H);
            if (cx < 0) cx = 0;
            if (cy < 0) cy = 0;
            if (cx >= GRID_W) cx = GRID_W - 1;
            if (cy >= GRID_H) cy = GRID_H - 1;

            char c = npcChar(st.npcs[i]->type());
            char& cell = grid[cy][cx];
            if (cell == '.') cell = c;
            else if (cell != c) cell = '*';
        }
    }

    std::lock_guard<std::mutex> out_lk(g_cout_mutex);
    std::cout << "\n=== t = " << sec << "s ===\n";
    for (int y = 0; y < GRID_H; ++y) {
        std::cout << grid[y] << "\n";
    }
}

static void movementThread(GameState& st, TaskQueue& tasks, const std::atomic<bool>& stop_flag) {
    thread_local std::mt19937 rng{std::random_device{}()};
    std::uniform_real_distribution<double> angle_dist(0.0, 6.283185307179586);
    std::uniform_real_distribution<double> jitter(-0.25, 0.25);

    while (!stop_flag.load()) {
        {
            std::lock_guard<std::shared_mutex> lk(st.mtx);

            for (std::size_t i = 0; i < st.npcs.size(); ++i) {
                if (!st.alive[i]) continue;

                double step = moveDistance(st.npcs[i]->type());
                double ang = angle_dist(rng);

                double dx = std::cos(ang) * step + jitter(rng);
                double dy = std::sin(ang) * step + jitter(rng);

                Position p = st.npcs[i]->position();
                p.x += dx;
                p.y += dy;

                if (p.x < 0.0) p.x = 0.0;
                if (p.y < 0.0) p.y = 0.0;
                if (p.x >= MAP_W) p.x = MAP_W - 1e-6;
                if (p.y >= MAP_H) p.y = MAP_H - 1e-6;

                st.npcs[i]->setPosition(p);
            }

            for (std::size_t i = 0; i < st.npcs.size(); ++i) {
                if (!st.alive[i]) continue;
                for (std::size_t j = i + 1; j < st.npcs.size(); ++j) {
                    if (!st.alive[j]) continue;

                    double d = distance(*st.npcs[i], *st.npcs[j]);
                    double ki = killDistance(st.npcs[i]->type());
                    double kj = killDistance(st.npcs[j]->type());

                    if (d <= ki && canKill(*st.npcs[i], *st.npcs[j])) {
                        tasks.push(FightTask{i, j});
                    }
                    if (d <= kj && canKill(*st.npcs[j], *st.npcs[i])) {
                        tasks.push(FightTask{j, i});
                    }
                }
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(150));
    }
}

static void battleThread(GameState& st, TaskQueue& tasks, const std::atomic<bool>& stop_flag) {
    while (!stop_flag.load()) {
        FightTask t{};
        if (!tasks.pop(t, stop_flag)) continue;

        std::lock_guard<std::shared_mutex> lk(st.mtx);

        if (t.attacker >= st.npcs.size() || t.defender >= st.npcs.size()) continue;
        if (!st.alive[t.attacker] || !st.alive[t.defender]) continue;

        const auto& a = st.npcs[t.attacker];
        const auto& b = st.npcs[t.defender];

        double d = distance(*a, *b);
        if (d > killDistance(a->type())) continue;
        if (!canKill(*a, *b)) continue;

        int atk = rollD6();
        int def = rollD6();

        if (atk > def) {
            st.alive[t.defender] = false;
            st.subject.notifyKill(*a, *b);
        }
    }
}

static std::string makeName(NpcType t, int idx) {
    switch (t) {
        case NpcType::Bear: return "Bear" + std::to_string(idx);
        case NpcType::Bittern: return "Bittern" + std::to_string(idx);
        case NpcType::Desman: return "Desman" + std::to_string(idx);
        default: return "Npc" + std::to_string(idx);
    }
}

int main() {
    GameState st;
    st.subject.addObserver(std::make_shared<ConsoleObserver>());
    st.subject.addObserver(std::make_shared<FileObserver>("log.txt"));

    {
        std::lock_guard<std::shared_mutex> lk(st.mtx);

        thread_local std::mt19937 rng{std::random_device{}()};
        std::uniform_real_distribution<double> xdist(0.0, MAP_W - 1e-6);
        std::uniform_real_distribution<double> ydist(0.0, MAP_H - 1e-6);
        std::uniform_int_distribution<int> tdist(0, 2);

        st.npcs.reserve(50);
        st.alive.assign(50, true);

        for (int i = 0; i < 50; ++i) {
            NpcType t = static_cast<NpcType>(tdist(rng));
            double x = xdist(rng);
            double y = ydist(rng);
            st.npcs.push_back(NpcFactory::create(t, makeName(t, i + 1), x, y));
        }
    }

    {
        std::shared_lock<std::shared_mutex> lk(st.mtx);
        std::lock_guard<std::mutex> out_lk(g_cout_mutex);

        std::cout << "=== Initial NPC list (50) ===\n";
        for (std::size_t i = 0; i < st.npcs.size(); ++i) {
            std::cout << " #" << (i + 1) << " " << *st.npcs[i] << "\n";
        }
        std::cout << "============================\n\n";
    }

    TaskQueue tasks;
    std::atomic<bool> stop_flag{false};

    std::thread mover([&] { movementThread(st, tasks, stop_flag); });
    std::thread fighter([&] { battleThread(st, tasks, stop_flag); });

    for (int sec = 1; sec <= 30; ++sec) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        printMap(st, sec);
    }

    stop_flag.store(true);
    tasks.cv.notify_all();

    mover.join();
    fighter.join();

    {
        std::shared_lock<std::shared_mutex> lk(st.mtx);
        std::lock_guard<std::mutex> out_lk(g_cout_mutex);

        std::cout << "\n=== Survivors ===\n";
        for (std::size_t i = 0; i < st.npcs.size(); ++i) {
            if (!st.alive[i]) continue;
            std::cout << " - " << *st.npcs[i] << "\n";
        }
    }

    return 0;
}
