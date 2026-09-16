# DibOS — instructions for AI agents

See [.github/copilot-instructions.md](.github/copilot-instructions.md) — it is the
single source of truth for agent behaviour in this repository, and applies to every
agent, not only Copilot.

Summary, so this file is useful on its own:

1. Read `wiki/protocols/boot-protocol.md` before starting work.
2. `ROADMAP.md` defines what to build and in what order. Do not skip phases.
3. `make test` must stay green — it boots the ISO in QEMU and asserts `DIBOS_BOOT_OK`.
4. There is no display in a Codespace; serial (COM1) is the console.
5. This is a learning project: explain the reasoning, prefer the instructive solution.
6. Finish with `wiki/protocols/wrap-up-protocol.md`, including commit **and push**.
