#pragma once

#include <cstddef>

namespace CodexOfPowerNG::Registration::Internal
{
	[[nodiscard]] constexpr bool ShouldUseInventorySnapshotFallback(
		bool        inventoryChangesAvailable,
		bool        entryListAvailable,
		std::size_t entriesScanned) noexcept
	{
		return !inventoryChangesAvailable || !entryListAvailable || entriesScanned == 0u;
	}
}
