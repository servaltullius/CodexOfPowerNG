const test = require("node:test");
const assert = require("node:assert/strict");
const fs = require("node:fs");
const path = require("node:path");

function read(relPath) {
  return fs.readFileSync(path.join(__dirname, "..", relPath), "utf8");
}

test("legacy reward compatibility remains migration-only", () => {
  const cmake = read("CMakeLists.txt");
  const rewardsHeader = read("include/CodexOfPowerNG/Rewards.h");
  const serializationLoad = read("src/SerializationLoad.cpp");
  const registrationUndo = read("src/RegistrationUndo.cpp");
  const main = read("src/main.cpp");
  const contract = read("docs/contracts/legacy-rewards-compatibility.md");

  assert.doesNotMatch(cmake, /RewardsCore\.cpp|RewardsRandomTables\.cpp/);
  assert.doesNotMatch(rewardsHeader, /MaybeGrantRegistrationReward/);
  assert.match(serializationLoad, /case kRecordRewards/);
  assert.match(registrationUndo, /Rewards::RollbackRewardDeltas/);
  assert.match(main, /Rewards::CleanupLegacyRewardTotals/);
  assert.match(contract, /no longer grants random rewards for new registrations/);
});
