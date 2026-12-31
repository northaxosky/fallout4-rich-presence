#pragma once

#include "Game/Conflicts.h"

#include <DearModdingUI/Client.h>

#include <string>
#include <vector>

namespace Host::HomePage
{
	struct Info
	{
		std::string                 runtime;
		std::vector<Game::Conflict> conflicts;
		dmui::Page                  settingsPage;
	};

	dmui::Page Add(dmui::Client& a_client, Info a_info);
}
