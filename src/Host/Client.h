#pragma once

#include "Game/Conflicts.h"

#include <REL/Version.h>

#include <vector>

namespace Host
{
	void SetConflicts(std::vector<Game::Conflict> a_conflicts) noexcept;
	void Connect(const REL::Version& a_runtime) noexcept;
}
