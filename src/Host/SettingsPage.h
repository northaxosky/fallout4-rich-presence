#pragma once

#include <DearModdingUI/Client.h>

namespace Host::SettingsPage
{
	// Field ids are the TOML keys.
	inline constexpr auto kApplicationIDField = "sApplicationID";
	inline constexpr auto kPrivacyField = "bShowPlayerName";

	// Call after Config::Load: the installed preset supplies each default.
	dmui::Page Add(dmui::Client& a_client);
}
