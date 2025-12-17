#include "gtest/gtest.h"

#include "factory.h"
#include "battle.h"
#include "observer.h"

TEST(FactoryTest, CreateBear) {
    auto bear = NpcFactory::create(NpcType::Bear, "B1", 10.0, 20.0);
    EXPECT_EQ(bear->type(), NpcType::Bear);
    EXPECT_EQ(bear->name(), "B1");
}

TEST(BattleTest, BearKillsBittern) {
    std::vector<std::shared_ptr<Npc>> npcs;
    npcs.push_back(NpcFactory::create(NpcType::Bear, "Bear1", 0.0, 0.0));
    npcs.push_back(NpcFactory::create(NpcType::Bittern, "Bittern1", 1.0, 0.0));

    Subject subject;
    runBattle(npcs, 10.0, subject);

    ASSERT_EQ(npcs.size(), 1u);
    EXPECT_EQ(npcs[0]->type(), NpcType::Bear);
}

TEST(BattleTest, DesmanAndBearCanBothDie) {
    std::vector<std::shared_ptr<Npc>> npcs;
    npcs.push_back(NpcFactory::create(NpcType::Bear, "Bear1", 0.0, 0.0));
    npcs.push_back(NpcFactory::create(NpcType::Desman, "Desman1", 1.0, 0.0));

    Subject subject;
    runBattle(npcs, 10.0, subject);

    // оба могут погибнуть
    EXPECT_EQ(npcs.size(), 0u);
}

TEST(BattleTest, BitternIsPeaceful) {
    std::vector<std::shared_ptr<Npc>> npcs;
    npcs.push_back(NpcFactory::create(NpcType::Bittern, "V1", 0.0, 0.0));
    npcs.push_back(NpcFactory::create(NpcType::Bittern, "V2", 1.0, 0.0));

    Subject subject;
    runBattle(npcs, 10.0, subject);

    EXPECT_EQ(npcs.size(), 2u); // никто никого не трогает
}

TEST(IoTest, SaveAndLoad) {
    std::vector<std::shared_ptr<Npc>> npcs;
    npcs.push_back(NpcFactory::create(NpcType::Bear, "B1", 10.0, 10.0));
    npcs.push_back(NpcFactory::create(NpcType::Desman, "D1", 20.0, 20.0));

    const std::string filename = "test_npc.txt";
    NpcFactory::saveToFile(npcs, filename);
    auto loaded = NpcFactory::loadFromFile(filename);

    ASSERT_EQ(loaded.size(), npcs.size());
    EXPECT_EQ(loaded[0]->name(), npcs[0]->name());
    EXPECT_EQ(loaded[1]->name(), npcs[1]->name());
}
