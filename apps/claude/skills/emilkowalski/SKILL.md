---
name: emilkowalski
description: Entry point for Emil Kowalski's design-engineering skills, bundled in this folder. Picks the right one for the task and loads it. Use when asked to animate something, add motion or a transition, make a component feel alive, review or critique animation code, audit or improve an app's motion, find what could be animated, make a web app feel native on a phone (100vh, tap highlight, input zoom, notch, sticky hover, bottom sheet, carousel, PWA), name a motion effect ("what's it called when…"), prototype several versions of a UI piece, pick a frontend library, or polish UI and component details. Also when the user invokes /emilkowalski or asks for Emil's take.
---

# emilkowalski (router)

This skill does no design work itself. It picks one of the skills below, loads it, and follows it.

The skills are subfolders of this one. Agents only discover this entry skill, not the subfolders, so every request for any of them comes through here.

## 1. Pick the skill

Match the user's request to the first row that fits. If two rows fit, prefer the more specific one (for example, reviewing one component's motion is `review-animations`, not `improve-animations`).

| The user wants to… | Skill | Writes code? |
|---|---|---|
| Build or add an animation, transition or motion to something specific | `animate` | Yes |
| Critique motion code that exists: a diff, a component, a PR | `review-animations` | No, flags issues |
| Audit the motion of a whole app and get a prioritized fix plan | `improve-animations` | No, writes plans |
| Know what *could* be animated ("make this feel more alive") | `find-animation-opportunities` | No, proposes |
| Make a web app feel native on a phone: 100vh, tap highlight, input zoom, notch, sticky hover, bottom sheet, carousel, PWA | `mobile-native` | Yes |
| Find the name of a motion effect they can only describe ("what's it called when…") | `animation-vocabulary` | No |
| See several different versions of a UI piece side by side and pick one | `prototype` | Yes |
| Choose a library for a frontend job (charts, OTP, toasts, command menu, drag and drop, virtualization…) | `pick-ui-library` | No |
| General UI polish, component design or "does this feel right", not specifically motion | `emil-design-eng` | Depends |

If nothing fits, or the request is only "/emilkowalski" with no task, list the rows above in one short message and ask what they want to do. If the request spans two rows (for example "find what to animate, then build it"), run them in order and say so.

Not installed, so don't route to them: `animate-expo` (React Native), `apple-design`, `ask-sonner`, `write-swift`. If one of these is clearly needed, say so and point to the "Updating" section below for how to add it here.

## 2. Load it

Each skill is at `./<skill>/SKILL.md`, next to this file (`~/.agents/skills/emilkowalski/<skill>/SKILL.md`).

- Read `./<skill>/SKILL.md` in full and follow it as if the user had invoked that skill directly. The Skill tool can't load these because they are nested here, so always read the file.
- When the loaded skill refers to a companion file, read it from that skill's own subfolder:
  - `animate/RECIPES.md`
  - `review-animations/STANDARDS.md`
  - `improve-animations/AUDIT.md`, `improve-animations/PLAN-TEMPLATE.md`
  - `prototype/PICKER.md`
- Pass the user's original request through unchanged. Don't summarize or reinterpret it first.

## 3. Tell the user

Begin your reply with one line naming the skill you picked and why, for example: "Using `review-animations`: you asked for a critique of the existing drawer motion." That lets them redirect you if you picked wrong.

## Project rules still win

Where a project has its own rules (AGENTS.md, CLAUDE.md, DESIGN.md, a component system, design tokens, lint rules), they override a loaded skill wherever the two conflict. Build the skill's advice with the project's components and tokens. Don't add one-off styles.

## Updating

These subfolders are not tracked by the `npx skills` lock file, so `npx skills update` won't touch them. To update one or add another (for example `apple-design`):

1. `npx skills add https://github.com/emilkowalski/skills --skill <name> -g -y` installs it at `~/.agents/skills/<name>`, with links in `~/.claude/skills/` and `~/.trae/skills/`.
2. Delete those two links (they are junctions: remove the link, not the target), move `~/.agents/skills/<name>` into this folder, and remove `<name>` from `skills` in `~/.agents/.skill-lock.json`.
3. For a new skill, add a row to the table above.
4. For a new skill, also add its name to `Bundle` for `emilkowalski` in `RepoSkills` in windotfiles' `lib/Apps.ps1`, so restoring on a new PC downloads it.
