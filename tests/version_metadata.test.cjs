const test = require("node:test");
const assert = require("node:assert/strict");
const fs = require("node:fs");
const path = require("node:path");

function read(relPath) {
  return fs.readFileSync(path.join(__dirname, "..", relPath), "utf8");
}

test("build metadata matches the latest documented stable version", () => {
  const changelog = read("CHANGELOG.md");
  const cmake = read("CMakeLists.txt");
  const manifest = JSON.parse(read("vcpkg.json"));

  const stableMatch = changelog.match(/^## \[(\d+\.\d+\.\d+)\] - \d{4}-\d{2}-\d{2}$/m);
  assert.ok(stableMatch, "CHANGELOG should expose a stable semantic version");

  const stableVersion = stableMatch[1];
  assert.match(
    cmake,
    new RegExp(`project\\(CodexOfPowerNG VERSION ${stableVersion.replaceAll(".", "\\.")} LANGUAGES CXX\\)`),
  );
  assert.equal(manifest["version-string"], stableVersion);
});

test("release scripts emit and validate artifact identity and archive safety", () => {
  const packageScript = read("scripts/package_release.sh");
  const checkScript = read("scripts/check_release_zip.sh");
  const validateWorkflow = read(".github/workflows/validate.yml");

  assert.match(packageScript, /sha256sum "\$OUTPUT_ZIP"/);
  assert.match(packageScript, /"\$\{OUTPUT_ZIP\}\.sha256"/);
  assert.match(checkScript, /unsafe release entry/);
  assert.match(checkScript, /duplicate release entry/);
  assert.match(checkScript, /forbidden release entry/);
  assert.match(checkScript, /packaged DLL is not a non-empty Windows PE file/);
  assert.match(checkScript, /release checksum mismatch/);
  assert.match(
    validateWorkflow,
    /printf 'MZ smoke placeholder dll\\n'/,
    "Release smoke fixture should satisfy the packaged DLL identity gate",
  );
});
