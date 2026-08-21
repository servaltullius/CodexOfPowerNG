# Changelog

All notable changes to **Codex of Power NG (CodexOfPowerNG)** are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project follows [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

> Codex of Power NG is a new mod line and is not compatible with Codex of Power / SVCollection.

## [Unreleased]

## [1.2.1] - 2026-08-21

### Fixed
- Applied weapon-speed build bonuses as complete multipliers with the `1.0x` identity, preventing a positive speed bonus from reducing attacks to a `0.x` multiplier.
- Made Quick Register inventory fallback consistent between list generation and item consumption when Skyrim's `InventoryChanges` data is unavailable or empty.
- Aligned CMake, vcpkg, generated plugin, and release metadata with the `1.2.1` release line.
- Removed the unreachable random-reward generation path while retaining legacy save migration, refund, and undo compatibility.
- Hardened release ZIP validation against unsafe, duplicate, and development-only entries, and added SHA-256 sidecar generation and verification.

### Notes
- Detailed release note: `docs/releases/v1.2.1.md`
- Save compatibility policy remains unchanged: Codex of Power / SVCollection is not compatible.

## [1.2.0] - 2026-03-22

### Added
- Finalized the build-system progression release line with `Attack / Defense / Utility` disciplines, persistent unlocks, active slot selection, and migration from historical registration data.
- Promoted the expanded build catalog into stable with resistance bundles, utility modifiers, sustain-oriented options, and score-scaled slotted effects.

### Changed
- Consolidated the Build experience around catalog-first browsing, focused option detail, grouped batch registration, and a denser overflow-safe active-slot summary rail.
- Locked in the release-track tuning for weighted build points, unlock pacing, slot competition, and hybrid-vs-specialist efficiency after the `v1.2.0-rc.1` and `v1.2.0-rc.2` balance passes.

### Fixed
- Carried forward the RC-track fixes for native build-selection focus propagation, grouped register/build payload edge cases, and build-slot clipping/overflow regressions.

### Notes
- Detailed release note: `docs/releases/v1.2.0.md`
- This stable release promotes the `v1.2.0-rc.1` and `v1.2.0-rc.2` release track into the main line without additional code changes after `v1.2.0-rc.2`.
- Save compatibility policy remains unchanged: Codex of Power / SVCollection is not compatible.

## [1.2.0-rc.2] - 2026-03-17 (Pre-release)

### Added
- Expanded the build-era catalog with more runtime-backed `Attack / Defense / Utility` options, including resistance bundles, utility modifier rows, and sustain-oriented entries.
- Added score-based slotted-option scaling and a catalog-first Build browsing flow with discipline/theme navigation and focused option detail.

### Changed
- Rebalanced weighted build points, unlock pacing, and hybrid-vs-specialist slot competition after the first public `v1.2.0-rc.1` build-system release.
- Compressed the active-slot summary into a denser, overflow-safe reference rail with one-line slot cards and shorter empty-slot hints.

### Fixed
- Honored native build selection payloads when deciding which discipline/theme/option the Build catalog should focus.
- Fixed Build-tab right-rail slot summary clipping and overflow regressions while preserving the dedicated slot-grid scroll surface.

### Notes
- Detailed release note: `docs/releases/v1.2.0-rc.2.md`
- This pre-release continues tuning the build-system release line introduced in `v1.2.0-rc.1`; balance and Build UI readability feedback remain especially valuable.
- Save compatibility policy remains unchanged: Codex of Power / SVCollection is not compatible.

## [1.2.0-rc.1] - 2026-03-11 (Pre-release)

### Added
- Reworked progression into a build system with `Attack / Defense / Utility` disciplines, persistent unlocks, and active slot selection instead of the old always-on random reward flow.
- Added build-focused PrismaUI flows for option browsing, slot activation, batch registration, and grouped quick-register sections.
- Added migration support that reconstructs build scores from historical registration data while preserving legacy save continuity.
- Added native/UI regression coverage for grouped inventory sections and disabled-reason propagation in the build-era quick-register flow.

### Changed
- Quick-register inventory now exposes register-relevant rows, including temporarily protected entries, so players can see why an item is unavailable before batch registration.
- Legacy reward settings are no longer surfaced in the PrismaUI settings contract; old keys are still read for compatibility but are no longer written back as active controls.
- Release packaging guidance now documents `scripts/test.sh` as the host-safe fast gate and keeps full native verification separate.

### Fixed
- Merged duplicated `Utility` headers in the grouped batch-register view by sectioning inventory payloads on build discipline instead of legacy discovery group boundaries.
- Forwarded concrete disabled reasons such as quest protection and favorite protection from the native quick-register scan into the PrismaUI payload.
- Hardened release artifact staging by verifying the packaged archive from a clean install tree instead of relying on stale `dist/` contents.

### Notes
- Detailed release note: `docs/releases/v1.2.0-rc.1.md`
- This pre-release intentionally changes gameplay progression and balance expectations; feedback should focus on build choice quality, migration correctness, and batch registration UX.
- Save compatibility policy remains unchanged: Codex of Power / SVCollection is not compatible.

## [1.1.0] - 2026-03-09

### Changed
- Finalized the 1.1.0 release track by carrying the PrismaUI modularization, host-testable state-store seams, and release packaging validation work from the pre-release line into the stable release.
- Expanded the quick-register safety path so active quest items are filtered more conservatively both when building the list and immediately before consumption/registration.
- Made PrismaUI native refresh handling tab-aware so inventory, registered-list, reward, and undo updates only re-render the active tab instead of refreshing every panel on each native payload.
- Tuned virtualized list defaults to use a slightly wider overscan window and a faster render throttle for smoother refresh convergence in the Quick/Register views.

### Fixed
- Hardened quick-register quest-item protection after user feedback about items that could still appear in the list or slip through during registration timing races.
- Reduced redundant cross-tab refresh and post-refresh resync work that could occur after native inventory/registration updates, improving UI responsiveness without changing gameplay rules.

### Notes
- Detailed release note: `docs/releases/v1.1.0.md`
- This stable release consolidates the 1.1.0 pre-release track and adds final PrismaUI refresh/virtualization polish.
- Save compatibility policy remains unchanged: Codex of Power / SVCollection is not compatible.

## [1.1.0-rc.4] - 2026-03-08 (Pre-release)

### Added
- Added `ui_i18n.js` so PrismaUI-local message tables and translator helpers are no longer embedded inline in `index.html`.
- Added pure host-testable `Ops` seams for notified, reward-total, and serialization state stores:
  - `include/CodexOfPowerNG/NotifiedStateStoreOps.h`
  - `include/CodexOfPowerNG/RewardStateStoreOps.h`
  - `include/CodexOfPowerNG/SerializationStateStoreOps.h`
- Added host C++ regression tests for those seams:
  - `tests/notified_state_store_ops.test.cpp`
  - `tests/reward_state_store_ops.test.cpp`
  - `tests/serialization_state_store_ops.test.cpp`
- Added release packaging helpers:
  - `scripts/package_release.sh`
  - `scripts/check_release_zip.sh`

### Changed
- Completed the PrismaUI modularization track so `index.html` now acts as DOM skeleton + module assembly, while state, interactions, bootstrap, rendering, native bridge wiring, and UI-local i18n live in dedicated modules.
- Refactored `NotifiedStateStore`, `RewardStateStore`, and `SerializationStateStore` implementations to delegate pure container mutations/copies to dedicated `Ops` helpers.
- Expanded GitHub Actions validation with a release-smoke job that packages a staged archive and verifies required runtime/config/UI assets are present.
- Updated README and release-note rules to document the current PrismaUI architecture and archive smoke validation flow.

### Notes
- Detailed release note: `docs/releases/v1.1.0-rc.4.md`
- This pre-release focuses on maintainability, regression coverage, and packaging reliability rather than intended gameplay changes.
- Save compatibility policy remains unchanged: Codex of Power / SVCollection is not compatible.

## [1.0.8] - 2026-02-23

### Fixed
- Prevented load-time stacking on base-sticky rewards (`Health`, `Magicka`, `Stamina`) by suppressing positive resync when no observable modifier delta exists.
- Quantized skill actor-value application to whole-level effective deltas to avoid floating-point noise in UI/stat display (e.g. `15.100000038147`).
- Hardened Prisma UI worker lifecycle with generation guards and non-blocking replacement to reduce close/focus re-entry freeze risks.
- Removed unsafe synchronous gameplay fallback for register/undo/refund requests when main-thread task queue is unavailable.
- Hardened co-save reward/undo load path with entry caps and supported actor-value validation to improve corrupted-data resilience.

### Changed
- Stabilized CTest registration behavior for WSL presets (`include(CTest)` + gated test registration with `BUILD_TESTING` and `COPNG_BUILD_CPP_TEST_TARGETS`).
- Consolidated 1.0.8-rc track stability fixes into a final release.

### Notes
- Detailed release note: `docs/releases/v1.0.8.md`
- Save compatibility policy remains unchanged: Codex of Power / SVCollection is not compatible.

## [1.0.8-rc.3] - 2026-02-22 (Pre-release)

### Fixed
- Settings save (`settings.user.json`) is now atomic via `.tmp` + rename with `.bak` backup retention, and startup repair for stale `.tmp/.bak` artifacts was added.
- Prisma UI interop now guards JSON serialization (`payload.dump()`) failures to avoid `noexcept` termination.
- Queued SKSE tasks are now wrapped with exception guards to prevent unhandled exceptions from killing the game process.
- PreLoadGame now forces Prisma UI cleanup (FocusMenu/cursor/view) to reduce stuck focus/cursor/pause cases across load boundaries.
- Exclude patch scanning now uses non-throwing `std::filesystem::exists(..., error_code)` to avoid unexpected exceptions.

### Changed
- Logging now flushes on `warn` (instead of `info`) to reduce potential I/O stalls under verbose logs.
- Prisma UI API can be acquired lazily if it was unavailable during PostLoad.

### Notes
- Detailed release note: `docs/releases/v1.0.8-rc.3.md`
- Save compatibility policy remains unchanged: Codex of Power / SVCollection is not compatible.

## [1.0.8-rc.2] - 2026-02-21 (Pre-release)

### Fixed
- Reward sync no longer applies downward "cap-guard" corrections for capped actor values when the observed cap overflow is caused by external buffs/gear (prevents unintended debuffs on e.g. frost resist / move speed).

### Notes
- Detailed release note: `docs/releases/v1.0.8-rc.2.md`
- Save compatibility policy remains unchanged: Codex of Power / SVCollection is not compatible.

## [1.0.8-rc.1] - 2026-02-21 (Pre-release)

### Fixed
- Reward sync now supports early convergence exit, reducing unnecessary post-load pass execution.
- Registration undo now records reward deltas from actual applied grant deltas (instead of full before/after snapshot diff), improving rollback consistency.
- Undo flow now warns when a rollback target existed but no actor-value rollback delta could be applied.
- Save writer flow now aggregates writer success/failure and emits a top-level failure log when co-save write is incomplete.

### Changed
- Quick-register list now uses a short-lived cache with generation-based invalidation to reduce repeated full-scan/sort cost.
- Quick-register cache is invalidated on registration/undo/load/revert/settings updates to keep list correctness.
- Added/updated regression tests for reward sync policy, undo rollback behavior, save writer aggregation, and quick-register cache invalidation.

### Notes
- Detailed release note: `docs/releases/v1.0.8-rc.1.md`
- Save compatibility policy remains unchanged: Codex of Power / SVCollection is not compatible.

## [1.0.7-rc.14] - 2026-02-19 (Pre-release)

### Fixed
- Added a reward cap for `AttackDamageMult` to prevent runaway physical damage scaling from reward accumulation.
- Added a non-converging sync guard in reward resync passes to stop repeated re-application on AV channels that do not reflect expected convergence after `ModActorValue`.
- Reduced risk of extreme early-game damage spikes caused by repeated sync deltas on multiplicative damage channels.

### Notes
- This pre-release focuses on addressing reported “damage spike / inflated hit numbers” behavior.
- Save compatibility policy remains unchanged: Codex of Power / SVCollection is not compatible.

## [1.0.7-rc.13] - 2026-02-19 (Pre-release)

### Fixed
- Carry weight reward sync now applies immediately when a non-trivial carry delta is detected during load-time sync passes.
- Added post-load/new-game carry-weight quick resync scheduling to reduce timing-sensitive load desync cases.
- Added regression coverage for the load scenario where state contains carry bonus but actor snapshots still report base values.

### Notes
- This pre-release specifically targets the reported “carry weight bonus not reflected after loading save” symptom.
- Save compatibility policy is unchanged: Codex of Power / SVCollection is not compatible.

## [1.0.7-rc.12] - 2026-02-19 (Pre-release)

### Fixed
- Reward sync for capped ActorValues was hardened to avoid over-cap drift and over-correction after load/reload.
- Added immediate cap-guard correction path when current value is detected above hard cap during sync.
- Fixed settings payload/UI save handling so `rewardMultiplier = 0` is preserved (no unintended fallback to `1.0`).
- Improved Prisma UI close retry behavior to continue cleanup/retry when UI task enqueue fails.
- Resolved WSL cross-build include path issue by ensuring multiarch glibc headers are available in generated clang-cl flags.

### Changed
- Added conservative capped sync helper and expanded carry-weight/capped sync test coverage.
- Split C++ test target build from release builds via `COPNG_BUILD_CPP_TEST_TARGETS` preset control.
- Updated runtime docs to match actual quick-register pagination/counting behavior.
- Added stricter JSON parse diagnostics in settings/request payload handlers.

### Notes
- This pre-release focuses on sync/cap correctness and build/release reliability.
- Save compatibility policy remains unchanged: Codex of Power / SVCollection is not compatible.

## [1.0.7-rc.11] - 2026-02-19 (Pre-release)

### Changed
- Default reward roll cadence was adjusted from `every: 10` to `every: 5` for new/default settings paths.
- Settings UI fallback for `rewardEvery` now defaults to `5` (instead of `10`) when no valid value exists.
- Prisma UI API contract examples were updated to reflect the new default reward cadence.

### Notes
- Existing users keep their configured `settings.user.json` value if already set.
- This pre-release focuses on reward default tuning only; no new runtime dependency was added.

## [1.0.7-rc.10] - 2026-02-18 (Pre-release)

### Changed
- Reward sync stabilization was iterated through `v1.0.7-rc.1` ~ `v1.0.7-rc.10` with focus on carry-weight reflection timing, cap normalization safety, and sync watchdog behavior.
- The temporary one-time carry recovery UI flow introduced in `v1.0.7-rc.9` was removed in `v1.0.7-rc.10` to keep runtime behavior simpler and avoid misleading recovery semantics.

### Notes
- Detailed per-RC notes are tracked in `docs/releases/v1.0.7-rc.*.md`.
- Latest pre-release in this track: `v1.0.7-rc.10`.

## [1.0.6] - 2026-02-17

### Added
- Added LOTD/TCC registration gate option (`registration.requireTccDisplayed`) with fail-closed behavior when required TCC lists are unavailable.
- Added LOTD gate warning UI elements (status pill, toast, settings banner) and related regression coverage.
- Added Rewards tab character image + orbit visualization.
- Added host regression tests:
  - `tests/registration_formid_parse.test.cpp` (FormID parse/local-id boundary cases)
  - `tests/serialization_write_flow.test.cpp` (save-write flow should not short-circuit after earlier failures)

### Changed
- Internal C++ modules were decomposed for maintainability with no intended gameplay/UI behavior change:
  - Prisma UI payload builders split into `src/PrismaUIPayloadsInventory.cpp` and `src/PrismaUIPayloadsRewards.cpp`.
  - Registration internals split by concern (`src/RegistrationInternal.cpp`, `src/RegistrationInternalMaps.cpp`, `src/RegistrationInternalTcc.cpp`).
  - Serialization callbacks split by responsibility:
    - `src/Serialization.cpp` (install/entrypoint)
    - `src/SerializationSave.cpp` (save + revert)
    - `src/SerializationLoad.cpp` (load path)

## [1.0.5] - 2026-02-12

### Fixed
- Removed overly aggressive `IsQuestObject()` pre-check that blocked registration of items from large quest mods (e.g. Glenmoril). The actual `RemoveItem()` + count verification remains as the safety net.
- Fixed misleading "quest item" error message on excluded items; now correctly reports "excluded item".
- Removed unused `isQuestObject` field from `RemoveSelection`.
- Quick-register list now deduplicates items sharing the same registration key (quest-aliased copies no longer appear as separate rows).

## [1.0.4] - 2026-02-12

### Changed
- Mouse wheel scroll replaced with direct delta application for smoother feel across all tabs.
- Virtual table render throttled to ~30fps to reduce layout thrashing during rapid scroll.
- Virtual table overscan increased from 7 to 15 rows for fewer blank flashes.
- Quick-register pagination now sorts the full eligible list before slicing pages (stable page order).
- `QueueCloseRetry` spin-wait replaced with `std::promise`/`std::future` for cleaner thread synchronization.
- Duplicated `NowMs()` helper consolidated into shared `Util.h`.

### Fixed
- Co-save serialization no longer abandons remaining records (BLCK, NTFY, RWDS) when an earlier record write fails.
- Three detached background threads (settings save, close retry, focus delay) are now stored and joined on shutdown, preventing potential crashes during DLL unload.
- Settings "no changes" comparison now clamps values before comparing, avoiding spurious disk writes for out-of-range inputs.
- Quick-register `total` field now always reflects the true eligible item count (was 0 when `hasMore` was true).
- Normalized inconsistent indentation in `Registration.h`.

## [1.0.2] - 2026-02-08

### Changed
- README and Nexus description now include direct links to prerequisite mods for faster setup.
- README now explains the mod gameplay loop and scope in more detail (KR/EN).

### Fixed
- Quick Register now derives displayed item count from live inventory count (`GetItemCount`) instead of `countDelta` snapshots.
- Ammo items are now categorized under Weapons (instead of Misc) in discovery/quick-register grouping.
- Added regression test `tests/quick_register_rules.test.cjs` for ammo grouping and live count behavior.

## [1.0.1] - 2026-02-08

### Fixed
- Settings tab action controls are now always visible without scrolling via a sticky action bar.
- Added `Close` button next to `Reload`/`Save` inside Settings for faster exit while editing options.
- Added regression test `tests/settings_sticky_actions.test.cjs` to keep sticky Settings actions from regressing.

## [1.0.0] - 2026-02-08

### Added
- Prisma UI-based in-game menu at `PrismaUI/views/codexofpowerng/index.html`.
- English/Korean UI text support with language override option.
- Runtime warning and on-screen notification when legacy `SVCollection` MCM residue is detected.

### Changed
- Inventory listing pipeline updated to pagination + virtualized table rendering for smoother cursor/hover behavior.
- High DPI support improved with input hitbox scaling (`Input scale`) and safer fallback controls (`[`, `]`, `0`, `ESC`, `F4`).
- UI presentation improved with auto scaling for high resolutions and manual UI scale control.

### Removed
- Legacy runtime assets removed from repository/runtime:
  - `MCM/Config/SVCollection/*`
  - `SKSE/Plugins/SVCollection/*`
  - `Scripts/Source/*` legacy Papyrus/JContainers/UIExtensions stack

### Fixed
- Reduced frame hitches by queueing settings writes and localization reloads off the hot path.
- Added defensive handling for stale legacy MCM/keybind files that can interfere with NG startup/runtime behavior.

[Unreleased]: https://github.com/servaltullius/CodexOfPowerNG/compare/v1.1.0...HEAD
[1.1.0]: https://github.com/servaltullius/CodexOfPowerNG/compare/v1.1.0-rc.4...v1.1.0
[1.1.0-rc.4]: https://github.com/servaltullius/CodexOfPowerNG/releases/tag/v1.1.0-rc.4
[1.1.0-rc.3]: https://github.com/servaltullius/CodexOfPowerNG/releases/tag/v1.1.0-rc.3
[1.0.8]: https://github.com/servaltullius/CodexOfPowerNG/compare/v1.0.7...v1.0.8
[1.0.8-rc.3]: https://github.com/servaltullius/CodexOfPowerNG/releases/tag/v1.0.8-rc.3
[1.0.8-rc.2]: https://github.com/servaltullius/CodexOfPowerNG/releases/tag/v1.0.8-rc.2
[1.0.8-rc.1]: https://github.com/servaltullius/CodexOfPowerNG/releases/tag/v1.0.8-rc.1
[1.0.7-rc.14]: https://github.com/servaltullius/CodexOfPowerNG/releases/tag/v1.0.7-rc.14
[1.0.7-rc.13]: https://github.com/servaltullius/CodexOfPowerNG/releases/tag/v1.0.7-rc.13
[1.0.7-rc.12]: https://github.com/servaltullius/CodexOfPowerNG/releases/tag/v1.0.7-rc.12
[1.0.7-rc.11]: https://github.com/servaltullius/CodexOfPowerNG/releases/tag/v1.0.7-rc.11
[1.0.7-rc.10]: https://github.com/servaltullius/CodexOfPowerNG/releases/tag/v1.0.7-rc.10
[1.0.6]: https://github.com/servaltullius/CodexOfPowerNG/compare/v1.0.5...v1.0.6
[1.0.5]: https://github.com/servaltullius/CodexOfPowerNG/compare/v1.0.4...v1.0.5
[1.0.4]: https://github.com/servaltullius/CodexOfPowerNG/compare/v1.0.3...v1.0.4
[1.0.2]: https://github.com/servaltullius/CodexOfPowerNG/compare/v1.0.1...v1.0.2
[1.0.1]: https://github.com/servaltullius/CodexOfPowerNG/compare/v1.0.0...v1.0.1
[1.0.0]: https://github.com/servaltullius/CodexOfPowerNG/releases/tag/v1.0.0
