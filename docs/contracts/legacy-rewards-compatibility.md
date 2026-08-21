# Legacy rewards compatibility boundary

Codex of Power NG no longer grants random rewards for new registrations. New
progression is owned by the Attack, Defense, and Utility build system.

The following legacy paths remain intentionally supported so existing NG saves
can migrate without leaving ActorValue changes behind:

- deserialize and clamp historical `RWDS` and undo reward records;
- remove historical reward totals during build migration;
- roll back legacy reward deltas from old undo records;
- expose reward snapshot/refund operations for recovery and diagnostics.

The removed random reward generator is not part of this compatibility boundary
and must not be reintroduced into the registration path.
