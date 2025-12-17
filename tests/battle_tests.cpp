#include <gtest/gtest.h>

#include "factory.h"
#include "battle.h"
#include "observer.h"

class TestObserver : public IObserver {
public:
    int killCount = 0;
    std::vector<std::pair<std::string, std::string>> kills;

    void onKill(const Npc& killer, const Npc& victim) override {
        ++killCount;
        kills.emplace_back(killer.name(), victim.name());
    }
};

TEST(FactoryTest, CreatesCorrectType) {
    auto bear = NpcFactory::create(NpcType::Bear, "B1", 10.0, 20.0);
    auto bittern = NpcFactory::create(NpcType::Bittern, "V1", 5.0, 5.0);
    auto desman = NpcFactory::create(NpcType::Desman, "D1", 0.0, 0.0);

    EXPECT_EQ(bear->type(), NpcType::Bear);
    EXPECT_EQ(bittern->type(), NpcType::Bittern);
    EXPECT_EQ(desman->type(), NpcType::Desman);

    EXPECT_EQ(bear->name(), "B1");
    EXPECT_EQ(bittern->name(), "V1");
    EXPECT_EQ(desman->name(), "D1");
}

TEST(FactoryTest, ThrowsOnOutOfRangeCoords) {
    EXPECT_THROW(
        NpcFactory::create(NpcType::Bear, "Bad", -1.0, 0.0),
        std::out_of_range
    );
    EXPECT_THROW(
        NpcFactory::create(NpcType::Bittern, "Bad2", 0.0, 600.0),
        std::out_of_range
    );
}

TEST(BattleRulesTest, BearKillsBitternInRange) {
    std::vector<std::shared_ptr<Npc>> npcs;
    npcs.push_back(NpcFactory::create(NpcType::Bear, "Bear1", 0.0, 0.0));
    npcs.push_back(NpcFactory::create(NpcType::Bittern, "Bit1", 1.0, 0.0));

    Subject subject;
    auto obs = std::make_shared<TestObserver>();
    subject.addObserver(obs);

    runBattle(npcs, 10.0, subject);

    ASSERT_EQ(npcs.size(), 1u);
    EXPECT_EQ(npcs[0]->type(), NpcType::Bear);
    EXPECT_EQ(npcs[0]->name(), "Bear1");

    EXPECT_EQ(obs->killCount, 1);
    ASSERT_EQ(obs->kills.size(), 1u);
    EXPECT_EQ(obs->kills[0].first, "Bear1");
    EXPECT_EQ(obs->kills[0].second, "Bit1");
}

TEST(BattleRulesTest, BitternsArePeaceful) {
    std::vector<std::shared_ptr<Npc>> npcs;
    npcs.push_back(NpcFactory::create(NpcType::Bittern, "V1", 0.0, 0.0));
    npcs.push_back(NpcFactory::create(NpcType::Bittern, "V2", 1.0, 0.0));

    Subject subject;
    auto obs = std::make_shared<TestObserver>();
    subject.addObserver(obs);

    runBattle(npcs, 10.0, subject);

    EXPECT_EQ(npcs.size(), 2u);
    EXPECT_EQ(obs->killCount, 0);
}

TEST(BattleRulesTest, BearAndDesmanCanKillEachOther) {
    std::vector<std::shared_ptr<Npc>> npcs;
    npcs.push_back(NpcFactory::create(NpcType::Bear, "Bear1", 0.0, 0.0));
    npcs.push_back(NpcFactory::create(NpcType::Desman, "Des1", 1.0, 0.0));

    Subject subject;
    auto obs = std::make_shared<TestObserver>();
    subject.addObserver(obs);

    runBattle(npcs, 10.0, subject);

    EXPECT_EQ(npcs.size(), 0u);
    EXPECT_GE(obs->killCount, 2);
}

TEST(BattleRulesTest, NobodyDiesIfOutOfRange) {
    std::vector<std::shared_ptr<Npc>> npcs;
    npcs.push_back(NpcFactory::create(NpcType::Bear, "Bear1", 0.0, 0.0));
    npcs.push_back(NpcFactory::create(NpcType::Bittern, "Bit1", 100.0, 100.0));
    npcs.push_back(NpcFactory::create(NpcType::Desman, "Des1", 200.0, 200.0));

    Subject subject;
    auto obs = std::make_shared<TestObserver>();
    subject.addObserver(obs);

    runBattle(npcs, 10.0, subject);

    EXPECT_EQ(npcs.size(), 3u);
    EXPECT_EQ(obs->killCount, 0);
}

TEST(IoTest, SaveAndLoadKeepsTypeNameAndCoords) {
    std::vector<std::shared_ptr<Npc>> npcs;
    npcs.push_back(NpcFactory::create(NpcType::Bear, "B1", 10.0, 10.0));
    npcs.push_back(NpcFactory::create(NpcType::Bittern, "V1", 20.0, 30.0));
    npcs.push_back(NpcFactory::create(NpcType::Desman, "D1", 40.0, 50.0));

    const std::string filename = "test_npcs.txt";

    NpcFactory::saveToFile(npcs, filename);
    auto loaded = NpcFactory::loadFromFile(filename);

    ASSERT_EQ(loaded.size(), npcs.size());

    for (size_t i = 0; i < npcs.size(); ++i) {
        EXPECT_EQ(loaded[i]->type(), npcs[i]->type());
        EXPECT_EQ(loaded[i]->name(), npcs[i]->name());

        auto p1 = npcs[i]->position();
        auto p2 = loaded[i]->position();

        EXPECT_DOUBLE_EQ(p1.x, p2.x);
        EXPECT_DOUBLE_EQ(p1.y, p2.y);
    }
}
