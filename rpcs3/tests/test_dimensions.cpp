#include "stdafx.h"

#include "Emu/Io/Dimensions.h"

#include <gtest/gtest.h>

#include <array>
#include <vector>

namespace
{
	using figure_data = std::array<u8, 0x2D * 0x04>;
	using figure_response = std::array<u8, 32>;

	figure_response::value_type get_slot(figure_response response)
	{
		return response[4]; // 1-based slot index
	}

	figure_response::value_type get_direction(figure_response response)
	{
		return response[5]; // 0x00 = added, 0x01 = removed
	}

	std::array<u8, 7> get_uid(const figure_data& data)
	{
		return {data[0], data[1], data[2], data[4], data[5], data[6], data[7]};
	}

	std::array<u8, 7> get_uid(const figure_response& response)
	{
		return {response[6], response[7], response[8], response[9], response[10], response[11], response[12]};
	}

	std::vector<figure_response> drain_responses(dimensions_toypad& toypad)
	{
		std::vector<figure_response> responses;

		while (const auto response = toypad.pop_added_removed_response())
		{
			responses.push_back(*response);
		}

		return responses;
	}

	TEST(dimensions, MovingOntoAnOccupiedSlotSwapsTheFigures)
	{
		dimensions_toypad toypad;

		figure_data first{};
		figure_data second{};
		ASSERT_TRUE(dimensions_toypad::create_blank_character(first, 1));
		ASSERT_TRUE(dimensions_toypad::create_blank_character(second, 2));

		ASSERT_NE(toypad.load_figure(first, fs::file(), 0, 0, true), 0u);
		ASSERT_NE(toypad.load_figure(second, fs::file(), 0, 1, true), 0u);
		drain_responses(toypad);

		// The dialog picks the figure up, then drops it onto the occupied slot
		ASSERT_TRUE(toypad.temp_remove(0));
		ASSERT_TRUE(toypad.move_figure(0, 1, 0, 0));

		const std::vector<figure_response> responses = drain_responses(toypad);
		ASSERT_EQ(responses.size(), 4u);

		// The moved figure is reported as removed from slot 1
		EXPECT_EQ(get_slot(responses[0]), 1);
		EXPECT_EQ(get_direction(responses[0]), 0x01);
		EXPECT_EQ(get_uid(responses[0]), get_uid(first));

		// The occupant of slot 2 is reported as removed
		EXPECT_EQ(get_slot(responses[1]), 2);
		EXPECT_EQ(get_direction(responses[1]), 0x01);
		EXPECT_EQ(get_uid(responses[1]), get_uid(second));

		// The moved figure is added to slot 2
		EXPECT_EQ(get_slot(responses[2]), 2);
		EXPECT_EQ(get_direction(responses[2]), 0x00);
		EXPECT_EQ(get_uid(responses[2]), get_uid(first));

		// The displaced figure is added back to slot 1 instead of being lost
		EXPECT_EQ(get_slot(responses[3]), 1);
		EXPECT_EQ(get_direction(responses[3]), 0x00);
		EXPECT_EQ(get_uid(responses[3]), get_uid(second));
	}

	TEST(dimensions, MovingToAnEmptySlotOnlyMovesTheFigure)
	{
		dimensions_toypad toypad;

		figure_data first{};
		ASSERT_TRUE(dimensions_toypad::create_blank_character(first, 1));
		ASSERT_NE(toypad.load_figure(first, fs::file(), 0, 0, true), 0u);
		drain_responses(toypad);

		ASSERT_TRUE(toypad.temp_remove(0));
		ASSERT_TRUE(toypad.move_figure(0, 2, 0, 0));

		const std::vector<figure_response> responses = drain_responses(toypad);
		ASSERT_EQ(responses.size(), 2u);
		EXPECT_EQ(get_slot(responses[0]), 1);
		EXPECT_EQ(get_direction(responses[0]), 0x01);
		EXPECT_EQ(get_slot(responses[1]), 3);
		EXPECT_EQ(get_direction(responses[1]), 0x00);
		EXPECT_EQ(get_uid(responses[1]), get_uid(first));
	}
}
