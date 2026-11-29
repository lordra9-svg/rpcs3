#include "stdafx.h"

#include "Loader/TROPUSR.h"

#include <gtest/gtest.h>

namespace
{
	std::string make_config(u32 trophy_count)
	{
		std::string xml = "<?xml version=\"1.0\" encoding=\"utf-8\"?>\n<trophyconf>\n";

		for (u32 i = 0; i < trophy_count; i++)
		{
			xml += "  <trophy id=\"" + std::to_string(i) + "\" pid=\"0\" ttype=\"B\"/>\n";
		}

		xml += "</trophyconf>\n";
		return xml;
	}

	TEST(tropusr, MergeKeepsUnlocksAndAddsNewTrophies)
	{
		// Trophy data of the base game, with one unlocked trophy
		TROPUSRLoader old_loader;
		ASSERT_TRUE(old_loader.GenerateTablesFromXml(make_config(3)));
		ASSERT_EQ(old_loader.GetTrophiesCount(), 3u);
		ASSERT_TRUE(old_loader.UnlockTrophy(1, 111, 222));
		ASSERT_EQ(old_loader.GetTrophyUnlockState(1), 1u);

		// Config of the game update, which adds two trophies
		TROPUSRLoader fresh;
		ASSERT_TRUE(fresh.GenerateTablesFromXml(make_config(5)));
		ASSERT_EQ(fresh.GetTrophiesCount(), 5u);

		TROPUSRLoader::MergeUnlockStates(old_loader, fresh);

		EXPECT_EQ(fresh.GetTrophiesCount(), 5u);
		EXPECT_EQ(fresh.GetTrophyUnlockState(1), 1u);
		EXPECT_EQ(fresh.GetTrophyTimestamp(1), 222u); // timestamp2 is what GetTrophyTimestamp reports
		EXPECT_EQ(fresh.GetTrophyUnlockState(0), 0u);
		EXPECT_EQ(fresh.GetTrophyUnlockState(4), 0u);
	}

	TEST(tropusr, MergeWithoutNewTrophiesKeepsUnlocks)
	{
		TROPUSRLoader old_loader;
		ASSERT_TRUE(old_loader.GenerateTablesFromXml(make_config(3)));
		ASSERT_TRUE(old_loader.UnlockTrophy(2, 333, 444));
		ASSERT_EQ(old_loader.GetTrophyUnlockState(2), 1u);

		TROPUSRLoader fresh;
		ASSERT_TRUE(fresh.GenerateTablesFromXml(make_config(3)));
		TROPUSRLoader::MergeUnlockStates(old_loader, fresh);

		EXPECT_EQ(fresh.GetTrophiesCount(), 3u);
		EXPECT_EQ(fresh.GetTrophyUnlockState(2), 1u);
		EXPECT_EQ(fresh.GetTrophyTimestamp(2), 444u);
	}
}
