#include "RegistrationQuickListBuilder.h"

#include "CodexOfPowerNG/BuildProgression.h"
#include "CodexOfPowerNG/Inventory.h"
#include "CodexOfPowerNG/L10n.h"
#include "CodexOfPowerNG/RegistrationInventoryFallback.h"
#include "CodexOfPowerNG/RegistrationRules.h"

#include <SKSE/Logger.h>

#include <algorithm>
#include <cstddef>
#include <unordered_set>
#include <utility>

namespace CodexOfPowerNG::Registration::Internal
{
	namespace
	{
		struct QuickListDiagnostics
		{
			bool        inventoryChangesMissing{ false };
			bool        entryListMissing{ false };
			std::size_t entriesScanned{ 0 };
			std::size_t nullEntries{ 0 };
			std::size_t missingObject{ 0 };
			std::size_t missingRegisterKey{ 0 };
			std::size_t undiscoverable{ 0 };
			std::size_t excluded{ 0 };
			std::size_t alreadyRegistered{ 0 };
			std::size_t duplicateRegisterKey{ 0 };
			std::size_t notOwned{ 0 };
			std::size_t questProtectedRows{ 0 };
			std::size_t tccBlockedRows{ 0 };
			std::size_t favoriteProtectedRows{ 0 };
			std::size_t notActionableRows{ 0 };
			std::size_t rowsBuilt{ 0 };
			bool        fallbackInventoryUsed{ false };
			std::size_t fallbackEntriesScanned{ 0 };
			std::size_t fallbackMissingEntryData{ 0 };
		};

		[[nodiscard]] std::string DetermineDisabledReason(
			bool questProtected,
			TccGateDecision tccGate,
			const Inventory::RemoveSelection& removal) noexcept
		{
			if (questProtected) {
				return "quest_protected";
			}
			if (tccGate != TccGateDecision::kAllow) {
				return "not_actionable";
			}
			if (removal.safeCount > 0) {
				return {};
			}
			if (removal.blockedByFavorite) {
				return "favorite_protected";
			}
			return "not_actionable";
		}

		[[nodiscard]] bool IsExcludedFast(
			const RegistrationStateStore::QuickListSnapshot& quickListState,
			const RE::TESForm* item) noexcept
		{
			if (!item) {
				return true;
			}

			const auto id = item->GetFormID();
			if (Internal::IsExcludedByMap(id) || quickListState.blockedItems.contains(id)) {
				return true;
			}

			return RegistrationRules::IsIntrinsicExcluded(item);
		}

		[[nodiscard]] std::uint32_t GetDiscoveryGroupFast(
			const RegistrationStateStore::QuickListSnapshot& quickListState,
			const RE::TESForm* item) noexcept
		{
			if (!item || IsExcludedFast(quickListState, item)) {
				return 255;
			}

			return RegistrationRules::GroupFromFormType(item->GetFormType());
		}

		void LogQuickListDiagnostics(const QuickListDiagnostics& diag, std::size_t finalCount) noexcept
		{
			if (finalCount > 0) {
				return;
			}

			SKSE::log::warn(
				"Quick Register: built empty list; inventoryChangesMissing={} entryListMissing={} entriesScanned={} nullEntries={} missingObject={} missingRegisterKey={} undiscoverable={} excluded={} alreadyRegistered={} duplicateRegisterKey={} notOwned={} questProtectedRows={} tccBlockedRows={} favoriteProtectedRows={} notActionableRows={} rowsBuilt={} fallbackInventoryUsed={} fallbackEntriesScanned={} fallbackMissingEntryData={}",
				diag.inventoryChangesMissing,
				diag.entryListMissing,
				diag.entriesScanned,
				diag.nullEntries,
				diag.missingObject,
				diag.missingRegisterKey,
				diag.undiscoverable,
				diag.excluded,
				diag.alreadyRegistered,
				diag.duplicateRegisterKey,
				diag.notOwned,
				diag.questProtectedRows,
				diag.tccBlockedRows,
				diag.favoriteProtectedRows,
				diag.notActionableRows,
				diag.rowsBuilt,
				diag.fallbackInventoryUsed,
				diag.fallbackEntriesScanned,
				diag.fallbackMissingEntryData);
		}

		void AppendEligibleItem(
			RE::PlayerCharacter& player,
			const Settings& settings,
			const TccLists& tccLists,
			const RegistrationStateStore::QuickListSnapshot& quickListState,
			const std::unordered_set<RE::FormID>& questProtected,
			std::unordered_set<RE::FormID>& seenRegKeys,
			RE::InventoryEntryData& entry,
			QuickListDiagnostics& diag,
			std::vector<ListItem>& allEligible)
		{
			auto* obj = entry.GetObject();
			if (!obj) {
				++diag.missingObject;
				return;
			}

			auto* regKey = Internal::GetRegisterKey(obj, settings);
			if (!regKey) {
				++diag.missingRegisterKey;
				return;
			}

			const auto group = GetDiscoveryGroupFast(quickListState, regKey);
			if (group > 5) {
				++diag.undiscoverable;
				return;
			}

			if (IsExcludedFast(quickListState, obj) || (regKey != obj && IsExcludedFast(quickListState, regKey))) {
				++diag.excluded;
				return;
			}

			const auto regKeyId = regKey->GetFormID();
			const auto objId = obj->GetFormID();

			if (quickListState.registeredKeys.contains(regKeyId) || quickListState.registeredKeys.contains(objId)) {
				++diag.alreadyRegistered;
				return;
			}

			if (!seenRegKeys.insert(regKeyId).second) {
				++diag.duplicateRegisterKey;
				return;
			}

			const auto totalCount = player.GetItemCount(obj);
			if (totalCount <= 0) {
				++diag.notOwned;
				return;
			}

			const auto removal = Inventory::SelectSafeRemoval(&entry, totalCount, settings.protectFavorites);
			const bool isQuestProtected =
				entry.IsQuestObject() ||
				questProtected.contains(regKeyId) ||
				questProtected.contains(objId);
			const auto tccGate = Internal::EvaluateTccGate(settings, tccLists, obj, regKey);
			if (isQuestProtected) {
				++diag.questProtectedRows;
			}
			if (tccGate != TccGateDecision::kAllow) {
				++diag.tccBlockedRows;
			}
			if (removal.safeCount <= 0) {
				if (removal.blockedByFavorite) {
					++diag.favoriteProtectedRows;
				} else {
					++diag.notActionableRows;
				}
			}

			ListItem item{};
			item.formId = objId;
			item.regKey = regKeyId;
			item.group = group;
			item.totalCount = totalCount;
			item.safeCount = removal.safeCount;
			item.excluded = false;
			item.registered = false;
			item.blocked = false;
			item.buildPointsCenti = BuildProgression::ResolveBuildPointsForFormType(regKey->GetFormType());
			item.disabledReason = DetermineDisabledReason(isQuestProtected, tccGate, removal);
			if (!item.disabledReason.empty()) {
				item.safeCount = 0;
				item.blocked = true;
			}
			item.name = Internal::BestItemName(regKey, obj);
			if (item.name.empty()) {
				item.name = L10n::T("ui.unnamed", "(unnamed)");
			}

			allEligible.push_back(std::move(item));
			++diag.rowsBuilt;
		}

		void ScanFallbackInventory(
			RE::PlayerCharacter& player,
			const Settings& settings,
			const TccLists& tccLists,
			const RegistrationStateStore::QuickListSnapshot& quickListState,
			const std::unordered_set<RE::FormID>& questProtected,
			std::unordered_set<RE::FormID>& seenRegKeys,
			QuickListDiagnostics& diag,
			std::vector<ListItem>& allEligible)
		{
			diag.fallbackInventoryUsed = true;
			auto inventory = player.GetInventory();
			for (auto& [obj, entryData] : inventory) {
				++diag.fallbackEntriesScanned;
				(void)obj;

				auto& entry = entryData.second;
				if (!entry) {
					++diag.fallbackMissingEntryData;
					continue;
				}

				AppendEligibleItem(
					player,
					settings,
					tccLists,
					quickListState,
					questProtected,
					seenRegKeys,
					*entry,
					diag,
					allEligible);
			}
		}
	}

	std::vector<ListItem> BuildQuickListEligibleItems(
		RE::PlayerCharacter& player,
		const Settings& settings,
		const TccLists& tccLists,
		const RegistrationStateStore::QuickListSnapshot& quickListState,
		const std::unordered_set<RE::FormID>& questProtected)
	{
		std::vector<ListItem>          allEligible;
		std::unordered_set<RE::FormID> seenRegKeys;
		QuickListDiagnostics          diag{};

		auto* changes = player.GetInventoryChanges();
		if (changes && changes->entryList) {
			for (auto* entry : *changes->entryList) {
				++diag.entriesScanned;
				if (!entry) {
					++diag.nullEntries;
					continue;
				}

				AppendEligibleItem(
					player,
					settings,
					tccLists,
					quickListState,
					questProtected,
					seenRegKeys,
					*entry,
					diag,
					allEligible);
			}
		} else {
			diag.inventoryChangesMissing = changes == nullptr;
			diag.entryListMissing = changes != nullptr && changes->entryList == nullptr;
		}

		if (allEligible.empty() && ShouldUseInventorySnapshotFallback(
			!diag.inventoryChangesMissing,
			!diag.entryListMissing,
			diag.entriesScanned)) {
			ScanFallbackInventory(
				player,
				settings,
				tccLists,
				quickListState,
				questProtected,
				seenRegKeys,
				diag,
				allEligible);
		}

		std::sort(allEligible.begin(), allEligible.end(), [](const ListItem& a, const ListItem& b) {
			if (a.group != b.group) {
				return a.group < b.group;
			}
			return a.name < b.name;
		});

		LogQuickListDiagnostics(diag, allEligible.size());

		return allEligible;
	}
}
