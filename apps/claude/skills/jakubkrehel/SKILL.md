---
name: jakubkrehel
description: Entry point for Jakub Krehel's interface skills (interfaces.dev, github.com/jakubkrehel/skills), bundled in this folder. Picks the right one and loads it. Use when the user invokes /jakubkrehel, or wants to: polish UI details (concentric radius, optical alignment, surface depth, icons, hit areas, enter/exit motion); improve typography, color systems and palettes, contrast, layout and spacing, product copy or accessibility; review a screen across all of those at once; review a branch, PR or uncommitted UI change; stress-test a component in every state; build several variants of a component to pick from; or figure out how something on the web was built.
---

# jakubkrehel (router)

This skill does no design work itself. It picks one of the skills below, loads it, and follows it.

The skills are subfolders of this one. Claude only discovers this entry skill, so every request for any of them comes through here.

## 1. Pick the skill

Match the request to the first row that fits. If one area is named, prefer its single skill over `better-interface`.

| The user wants… | Skill |
|---|---|
| A review of a branch, pull request, commit range or uncommitted changes | `interface-review` |
| A review of a screen or page across every area at once (a11y, layout, copy, type, color, polish) | `better-interface` |
| UI polish: concentric radius, optical alignment, surfaces and depth, icons, icon transitions, enter/exit animation, hit areas, rendering performance | `better-ui` |
| Typography: type scale, spacing, font choice, variable fonts, OpenType, wrapping, truncation | `better-typography` |
| Color: a palette or color system, semantic tokens, format conversion, contrast | `better-colors` |
| Layout: grouping, alignment, reading order, spacing, progressive disclosure, adaptivity | `better-layout` |
| Product copy: labels, errors, empty states, microcopy | `better-writing` |
| Accessibility: semantics and ARIA, focus and keyboard, forms, screen readers, motion and zoom | `better-accessibility` |
| A component rendered in every state and scenario on a temporary page, to stress-test it | `break` |
| Several variants of a component to compare and pick one | `variant` |
| How an effect or interface on the web was built, from a URL, an image, or a description | `explain-interface` |

If nothing fits, or the request is only "/jakubkrehel", list the rows above in one short message and ask what they want.

`break`, `variant`, `explain-interface` and `interface-review` are meant to be started by the user. Route to them only when the user clearly asked for that job, not as a side step of another task.

## 2. Load it

Each skill is at `./<skill>/SKILL.md`, next to this file (`~/.agents/skills/jakubkrehel/<skill>/SKILL.md`).

- Read `./<skill>/SKILL.md` in full and follow it as if the user had invoked it directly. The Skill tool can't load these because they are nested here, so always read the file.
- Companion files (`focus-and-keyboard.md`, `palette-generation.md`, `picker.md` and so on) sit in that skill's own subfolder. Read them from there when the skill links to them.
- When a loaded skill names another of these skills, `better-interface` does for all six `better-*` skills, read `./<that-skill>/SKILL.md` from this folder.
- `better-interface` says change reviews must go to `interface-review`, which "cannot be started from here". Since the user came through this router, load `./interface-review/SKILL.md` directly when they asked for a change review instead of telling them to run it.
- Pass the user's request through unchanged.

Begin your reply with one line naming the skill you picked and why, for example: "Using `better-typography`: you asked about the heading scale."

## Project rules still win

Where a project has its own rules (AGENTS.md, CLAUDE.md, DESIGN.md, a component system, design tokens, lint rules), they override a loaded skill wherever the two conflict. Apply the skill's advice through the project's components and tokens, and fix shared components rather than single instances. Don't add one-off styles.

## Updating

These subfolders are not tracked by the `npx skills` lock file, so `npx skills update` won't touch them. To update one or all:

1. `npx skills add https://github.com/jakubkrehel/skills --skill <name> -g -y` installs it at `~/.agents/skills/<name>`, with links in `~/.claude/skills/` and `~/.trae/skills/`.
2. Delete those two links (they are junctions: remove the link, not the target), replace `./<name>` here with `~/.agents/skills/<name>`, and remove `<name>` from `skills` in `~/.agents/.skill-lock.json`.
3. For a new skill, add a row to the table above.
4. For a new skill, also add its name to `Bundle` for `jakubkrehel` in `RepoSkills` in windotfiles' `lib/Apps.ps1`, so restoring on a new PC downloads it.
