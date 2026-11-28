#pragma once

#include "rpcs3qt/render_creator.h"

#include <string>
#include <QThread>

struct EmuCallbacks;
class gs_frame;

// Logs the installed firmware version (or "Missing Firmware") to sys_log.
// Called at startup and again after a successful firmware install, so the log/TTY does not
// keep showing a stale "Missing Firmware" line for the rest of the session.
void log_firmware_version();

class main_application
{
public:
	main_application();

	virtual void Init() = 0;

	static void InitializeEmulator(const std::string& user, bool show_gui, bool headless);

	void SetActiveUser(const std::string& user)
	{
		m_active_user = user;
	}

protected:
	virtual QThread* get_thread() = 0;

	void OnEmuSettingsChange();

	virtual void create_callbacks();

	// Only call from main thread.
	// It is useful when replacing the game window without restarting the game.
	void attach_input_to_game_window();

	std::shared_ptr<render_creator> m_render_creator;
	std::string m_active_user;
	gs_frame* m_game_window = nullptr;
};
