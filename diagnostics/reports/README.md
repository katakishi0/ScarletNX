# Diagnostics reports

This folder keeps one report for each log that a player or a developer sends. The
`skyline-x-log-diagnostics` skill (`.claude/skills/`) gives the procedure. Start each report from
[TEMPLATE.md](TEMPLATE.md).

A report names a game by its tag (`tools/game_tag.py`, the `game-tag` skill), never by its title or title ID.
A report holds no key, no dump, no extracted file and no log line with a folder that names an account. You can
quote short log lines, addresses and symbol names.

When a new log arrives, read the newest report for the same symptom first. If the first failure changed, the
earlier correction worked, and the report says so.
