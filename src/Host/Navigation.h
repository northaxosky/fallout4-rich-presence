#pragma once

#include <DearModdingUI/Client.h>

namespace Host
{
	inline constexpr auto kClientID = "dearmodding.richpresence";

	// translated names skip automatic icon guessing, so every entry names its icon
	inline constexpr dmui::CategoryInfo kGeneralCategory{
		.id = "general",
		.name = "$RichPresence_CategoryGeneral",
		.icon = "gear"
	};

	inline constexpr dmui::PageInfo kHomePage{
		.id = "home",
		.name = "$RichPresence_PageHome",
		.category = kGeneralCategory.id,
		.summary = "$RichPresence_PageHomeSummary",
		.icon = "house",
		.sortKey = 0
	};

	inline constexpr dmui::PageInfo kSettingsPage{
		.id = "settings",
		.name = "$RichPresence_PageSettings",
		.category = kGeneralCategory.id,
		.summary = "$RichPresence_PageSettingsSummary",
		.icon = "sliders-horizontal",
		.sortKey = 10
	};
}
