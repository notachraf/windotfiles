---
name: design-lead
description: Pick the best skills for a UI, design or motion task from design-taste-frontend, impeccable, emilkowalski, jakubkrehel and mattpocock-skills. Proposes 3 options (1 recommended), waits for your pick, then runs it.
disable-model-invocation: true
---

# design-lead

A router over four skill families plus `design-taste-frontend`. It proposes **options**, the user picks one, then it runs that option's skills in order. It does no design work before the pick.

Names are always `family/skill`: `impeccable/typeset`, `emilkowalski/animate`, `jakubkrehel/break`, `mattpocock/grilling`. Single skills go by their own name: `design-taste-frontend`, `brandkit`. For one line on any skill (what it's for, what it costs, how to load it), read [CATALOG.md](CATALOG.md) when a pick is borderline.

## 1. Read the situation

Gather, without editing anything:

- the request, and the surface it targets (a route, a component, a diff);
- project rules: AGENTS.md, CLAUDE.md, DESIGN.md, PRODUCT.md, and recalled memory;
- whether a dev server is running (needed for `impeccable/live`).

Classify two things:

- **Mode:** Persuade (landing, marketing), Operate (app, admin, dashboard, settings), Read (docs), Experience (portfolio, showcase).
- **Job:** build new, redesign, refine one area, review, motion, phone feel, variants, broken UI, explain, library, product context, images.

Done when you can name the mode and the job in one line each.

## 2. Build 3 options

Each **option** is an ordered chain of skills from any family: clarify → direction → build → motion/phone → review. It holds only skills that each do a distinct job, usually 1 to 4, and passes every rule in **Compatibility**.

- **Option 1** is the recommended one: the table's first choice, adjusted to the mode and the project.
- **Options 2 and 3** each differ from option 1 in one clear way: a different lead family, a different depth (light and fast vs deep and heavy), or a different mix (add a `mattpocock` step, swap the variant tool). Three near-copies of one chain is a failed step.
- A skill the user named goes in option 1.
- When fewer than 3 sensible options exist, give fewer and say why.
- `brandkit` (brand-board images) runs only when an image-generation tool is available. Otherwise leave them out and note the gap in one line.
- A request with no UI in it: say so, and point to `/mattpocock-skills:ask-matt`.

### Routing table

First choice first. The alternatives feed options 2 and 3.

| Job | First choice | Alternatives |
|---|---|---|
| New landing page, marketing page, portfolio | `design-taste-frontend` → `emilkowalski/animate` | `impeccable` new work (Persuade); `design-taste-frontend` alone (it brings its own hero and scroll moments) |
| New app, admin or dashboard screen | `impeccable` new work (Operate, "category standard") → `emilkowalski/mobile-native` if phones matter | `mattpocock/prototype` (UI) first when the layout is undecided |
| Redesign an existing app | `impeccable` new work (replacement world) | `impeccable/critique` → `impeccable/polish` for a softer pass |
| Quick upgrade of a marketing site | `design-taste-frontend` (restyle the existing site) | `impeccable/polish`; `jakubkrehel/better-interface` → fixes |
| Vague brief, unclear what to build | `mattpocock/grilling` → then the matching build row | `impeccable/shape` when the gap is users and brand, not decisions |
| Typography inside the current look | `jakubkrehel/better-typography` | `impeccable/typeset` to change the type voice |
| Color | `jakubkrehel/better-colors` (system, contrast) | `impeccable/colorize` (a gray UI needs color) |
| Layout, spacing | `jakubkrehel/better-layout` | `impeccable/layout` |
| Copy, labels, errors, empty states | `jakubkrehel/better-writing` | `impeccable/clarify`; `impeccable/onboard` for first-run and empty states |
| Accessibility | `jakubkrehel/better-accessibility` | `impeccable/audit` |
| Detail polish (radius, alignment, depth, hit areas) | `jakubkrehel/better-ui` | `emilkowalski/emil-design-eng`; `impeccable/polish` |
| Change the tone | `impeccable/bolder` · `quieter` · `distill` · `delight` · `overdrive` (the one asked for) | `design-taste-frontend` for a full restyle of a marketing page |
| Production-ready, edge cases, i18n | `impeccable/harden` → `jakubkrehel/break` | `impeccable/audit` |
| Responsive layout | `impeccable/adapt` | `jakubkrehel/better-layout` |
| Feels like a website on a phone | `emilkowalski/mobile-native` | `impeccable/adapt` |
| Slow or janky rendering | `impeccable/optimize` | `mattpocock/diagnosing-bugs` for a regression |
| UI broken (wrong state, desync, crash) | `mattpocock/diagnosing-bugs` | add `mattpocock/tdd` for the fix |
| Review a branch, PR or diff | `jakubkrehel/interface-review` + `mattpocock/code-review` | add `emilkowalski/review-animations` when motion changed |
| Review a screen | `jakubkrehel/better-interface` (quick) | `impeccable/critique` (deep, scored, saved); `impeccable/audit` (a11y, perf, responsive) |
| Build motion | `emilkowalski/animate` | `impeccable/animate` for one signature moment; `design-taste-frontend` for hero and scroll moments on marketing |
| Review motion code | `emilkowalski/review-animations` | `emilkowalski/improve-animations` for the whole app |
| What could be animated | `emilkowalski/find-animation-opportunities` | `impeccable/animate` (plans a motion thesis) |
| Name an effect | `emilkowalski/animation-vocabulary` | none |
| Variants of one component | `jakubkrehel/variant` (in the real page) | `emilkowalski/prototype` (picker, motion and feel); `impeccable/live` (browser, dev server running) |
| Early "what should this look like" | `mattpocock/prototype` (UI branch) | `emilkowalski/prototype` |
| Complex UI state (wizard, multi-step, drag) | `mattpocock/prototype` (logic branch) → `mattpocock/tdd` | `mattpocock/codebase-design` for the component API |
| Every state of a component | `jakubkrehel/break` | `impeccable/harden` |
| How was this built | `jakubkrehel/explain-interface` | none |
| Pick a library | `emilkowalski/pick-ui-library` | `mattpocock/research` for docs and API facts |
| Product and design context | `impeccable/init` (PRODUCT.md), `impeccable/document` (DESIGN.md) | `impeccable/extract` (consolidate tokens) |
| Edit DESIGN.md, AGENTS.md or a skill | `mattpocock/writing-for-agents` | `impeccable/document` for DESIGN.md from code |
| Multi-session UI build | suggest `/mattpocock-skills:to-spec` → `to-tickets` → `implement` (typed by the user) | `impeccable` new work in one session |

## 3. Show the options, then stop

Output only this, then end the turn:

```
Reading: <mode> · <job> · <target>

1. (recommended) <family/skill> → <family/skill>
   why: <one line>
2. <family/skill> → <family/skill>
   why: <one line>
3. <family/skill>
   why: <one line>

Watch: <one line, only when a skill rule clashes with the project>
Pick 1, 2 or 3.
```

Load no sub-skill and edit nothing until the user picks.

## 4. Run the picked option

Run its skills in order, announcing each as it starts ("Step 2/3: `emilkowalski/mobile-native`"). Skip the opening line each wrapped router asks for; this skill already named the skills. The pick counts as the user asking for every skill in the option, including ones marked `disable-model-invocation`.

**Loading:**

- `impeccable/<command>`: Skill tool `impeccable` with args `"<command> <target>"`. "`impeccable` new work" means args = the user's request. Its launcher then runs its own setup.
- `design-taste-frontend`, `brandkit`: Skill tool with that name, args = the user's request and the target.
- `emilkowalski/…`, `jakubkrehel/…`: read `~/.claude/skills/<family>/<skill>/SKILL.md` in full, and its companion files from the same folder when it links them.
- `mattpocock/…`: Skill tool `mattpocock-skills:<skill>`. The user-invoked ones (`grill-with-docs`, `implement`, `handoff`, `improve-codebase-architecture`, and the tracker-bound `to-spec`, `to-tickets`, `triage`, `wayfinder`) get their slash command handed to the user instead. The plugin path is versioned; find files with the glob `~/.claude/plugins/cache/*/mattpocock-skills/*/skills/**/SKILL.md`.

When the user asks for another option afterwards ("now try 2"), run it on the same target the same way. Say where each option's result lives (files, route, or branch) so the results can be compared side by side.

## Compatibility

Skills combine freely except for these pairs. Each area has one **owner** per option.

- **Direction:** one owner among `impeccable` new work, `impeccable/shape`, `design-taste-frontend`.
- **Motion:** one owner per surface, `emilkowalski/animate` or `impeccable/animate`. `design-taste-frontend`'s hero and scroll moments sit beside `emilkowalski` only when it owns the page story and emilkowalski owns the UI micro-interactions.
- **Tone:** one direction, either `impeccable/bolder` · `overdrive` · `delight` or `impeccable/quieter` · `distill`.
- **Variant tool:** one of `jakubkrehel/variant`, `emilkowalski/prototype`, `mattpocock/prototype` (UI), `impeccable/live`.
- **Area fixes:** a `jakubkrehel/better-*` skill and the `impeccable` command for the same area (`typeset`, `colorize`, `layout`, `clarify`) are rival owners; keep one.
- **Reviews:** one per kind. Different kinds stack: UI craft (`jakubkrehel/interface-review` or `better-interface` or `impeccable/critique`), code (`mattpocock/code-review`), motion (`emilkowalski/review-animations`), technical (`impeccable/audit`).

## Project rules win

Project docs and memory override every skill, and the `Watch:` line names each clash before the pick. Known clashes:

- `impeccable` bans eyebrows and pushes toward bold worlds. On Operate surfaces pass "category standard" in its args.
- `design-taste-frontend` brings its own rules for fonts, icons, copy and photographs. The project's fonts and icons stay.
- `impeccable/document` writes DESIGN.md. When one exists, it updates it with the user's agreement and keeps its decisions.
