const test = require("node:test");
const assert = require("node:assert/strict");
const fs = require("node:fs");
const path = require("node:path");

function read(relPath) {
  return fs.readFileSync(path.join(__dirname, "..", relPath), "utf8");
}

test("build graph includes quick register builder module", () => {
  const cmake = read("CMakeLists.txt");
  assert.match(cmake, /src\/RegistrationQuickListBuilder\.cpp/);
});

test("quick register delegates eligible-item scan to builder module", () => {
  const quickRegisterSrc = read("src/RegistrationQuickRegister.cpp");
  assert.match(quickRegisterSrc, /#include "RegistrationQuickListBuilder\.h"/);
  assert.match(quickRegisterSrc, /Internal::BuildQuickListEligibleItems\(/);
  assert.doesNotMatch(quickRegisterSrc, /std::unordered_set<RE::FormID>\s+seenRegKeys/);
});

test("quick register builder owns quest protection, TCC gating, and stable sorting", () => {
  const builderSrc = read("src/RegistrationQuickListBuilder.cpp");
  assert.match(builderSrc, /entry\.IsQuestObject\(\)/);
  assert.match(builderSrc, /Internal::EvaluateTccGate\(settings, tccLists, obj, regKey\)/);
  assert.match(builderSrc, /player\.GetItemCount\(obj\)/);
  assert.match(builderSrc, /std::sort\(allEligible\.begin\(\), allEligible\.end\(\)/);
});

test("quick register builder logs empty-list diagnostics", () => {
  const builderSrc = read("src/RegistrationQuickListBuilder.cpp");

  assert.match(
    builderSrc,
    /struct QuickListDiagnostics/,
    "Quick register scan should keep diagnostic counters for empty-list reports",
  );
  assert.match(
    builderSrc,
    /LogQuickListDiagnostics/,
    "Quick register scan should log why an inventory request produced no rows",
  );
  assert.match(
    builderSrc,
    /inventoryChangesMissing/,
    "Diagnostics should distinguish missing InventoryChanges from normal zero candidates",
  );
  assert.match(
    builderSrc,
    /entryListMissing/,
    "Diagnostics should distinguish missing entryList from normal zero candidates",
  );
  assert.match(
    builderSrc,
    /entriesScanned/,
    "Diagnostics should report how many inventory entries were scanned",
  );
});

test("quick register builder falls back only when inventory changes are unavailable", () => {
  const builderSrc = read("src/RegistrationQuickListBuilder.cpp");

  assert.match(
    builderSrc,
    /ScanFallbackInventory/,
    "Quick register should have an explicit fallback inventory scan path",
  );
  assert.match(
    builderSrc,
    /player\.GetInventory\(/,
    "Fallback scan should use TESObjectREFR::GetInventory when InventoryChanges cannot provide entries",
  );
  assert.match(
    builderSrc,
    /fallbackInventoryUsed/,
    "Fallback usage should be reported in diagnostics",
  );
  assert.match(
    builderSrc,
    /ShouldUseInventorySnapshotFallback/,
    "Fallback should stay limited to missing or empty InventoryChanges scans",
  );
});

test("quick register consume path uses the same inventory fallback policy as the list", () => {
  const quickRegisterSrc = read("src/RegistrationQuickRegister.cpp");

  assert.match(
    quickRegisterSrc,
    /ShouldUseInventorySnapshotFallback/,
    "List and consume paths should share one fallback policy",
  );
  assert.match(
    quickRegisterSrc,
    /fallbackInventory = player->GetInventory\(/,
    "An item shown through the fallback snapshot should also be resolvable for registration",
  );
  assert.match(
    quickRegisterSrc,
    /foundEntry = fallbackIt->second\.second\.get\(\)/,
    "The fallback entry must feed the existing quest/favorite-safe removal path",
  );
});
