#include "Config.h"
#include "Discord/Worker.h"
#include "Game/Tick.h"
#include "Host/Client.h"
#include "Logging.h"
#include "Presence/Activity.h"

#include <chrono>

// stand-ins for the game and Discord, so the menu opens in dmui-preview
namespace Game::Tick
{
	Presence::Activity GetPublishedActivity()
	{
		static const auto start = std::chrono::duration_cast<std::chrono::seconds>(
			(std::chrono::system_clock::now() - std::chrono::minutes{ 83 }).time_since_epoch())
		                              .count();
		return {
			.details = "When Freedom Calls",
			.state = "Museum of Freedom - Commonwealth",
			.largeImage = "marker_museum",
			.largeText = "Talk to Preston Garvey",
			.smallImage = "state_powerarmor",
			.smallText = "In Power Armor",
			.startTimestamp = start
		};
	}

	std::size_t GetMarkerCount() { return 412; }
}

namespace Discord::Worker
{
	Status GetStatus()
	{
		return { .state = ConnectionState::kConnected, .pipeIndex = 0, .sentCount = 27 };
	}
}

namespace Logging
{
	void Configure() {}
}

// dmui-preview calls this in place of kPostPostLoad
extern "C" __declspec(dllexport) void DMUI_LoadPreview()
{
	Config::Load();
	Host::SetConflicts({ { "SamplePresence.dll", "Sample Presence" } });
	Host::Connect(REL::Version{ 1, 11, 240 });
}
