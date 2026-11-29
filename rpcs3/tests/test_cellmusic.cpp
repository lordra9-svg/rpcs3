#include "stdafx.h"

#include "Emu/Cell/Modules/cellMusic.h"

#include <gtest/gtest.h>

namespace
{
	music_selection_context make_context(CellSearchRepeatMode repeat_mode, u32 current_track)
	{
		music_selection_context context;
		context.playlist = {"track0.mp3", "track1.mp3"};
		context.repeat_mode = repeat_mode;
		context.current_track = current_track;
		return context;
	}

	TEST(cellMusic, StepTrackRepeatOneKeepsTheTrack)
	{
		music_selection_context context = make_context(CELL_SEARCH_REPEATMODE_REPEAT1, 1);

		EXPECT_EQ(context.step_track(true), 1u);
		EXPECT_EQ(context.current_track, 1u);

		EXPECT_EQ(context.step_track(false), 1u);
		EXPECT_EQ(context.current_track, 1u);
	}

	TEST(cellMusic, StepTrackRepeatAllWrapsAround)
	{
		music_selection_context context = make_context(CELL_SEARCH_REPEATMODE_ALL, 1);

		EXPECT_EQ(context.step_track(true), 0u);
		EXPECT_EQ(context.current_track, 0u);

		EXPECT_EQ(context.step_track(false), 1u);
		EXPECT_EQ(context.current_track, 1u);
	}

	TEST(cellMusic, StepTrackNoneStopsAtThePlaylistEnds)
	{
		music_selection_context end = make_context(CELL_SEARCH_REPEATMODE_NONE, 1);
		EXPECT_EQ(end.step_track(true), umax);
		EXPECT_EQ(end.current_track, 1u); // stays on the last track

		music_selection_context start = make_context(CELL_SEARCH_REPEATMODE_NONE, 0);
		EXPECT_EQ(start.step_track(false), umax);
		EXPECT_EQ(start.current_track, 0u);
	}
}
