#include "CodexOfPowerNG/RegistrationInventoryFallback.h"

#include <iostream>

int main()
{
	using CodexOfPowerNG::Registration::Internal::ShouldUseInventorySnapshotFallback;

	if (!ShouldUseInventorySnapshotFallback(false, false, 0u)) {
		std::cerr << "fallback must cover missing InventoryChanges\n";
		return 1;
	}
	if (!ShouldUseInventorySnapshotFallback(true, false, 0u)) {
		std::cerr << "fallback must cover a missing entry list\n";
		return 1;
	}
	if (!ShouldUseInventorySnapshotFallback(true, true, 0u)) {
		std::cerr << "fallback must cover an empty entry list\n";
		return 1;
	}
	if (ShouldUseInventorySnapshotFallback(true, true, 1u)) {
		std::cerr << "fallback must not replace a populated InventoryChanges scan\n";
		return 1;
	}

	return 0;
}
