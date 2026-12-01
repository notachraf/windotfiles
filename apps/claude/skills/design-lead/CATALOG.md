# Catalog

One line per skill: what it does · best for · avoid for · cost. Cost is **light** (one short file), **medium** (a long file or a few rounds) or **heavy** (launcher, many files, several rounds). `user-only` marks `disable-model-invocation`; a design-lead pick still runs it (mattpocock user-only skills get handed to the user as slash commands).

## impeccable

Load: Skill tool `impeccable`, args `"<command> <target>"`. Every command runs the launcher, loads PRODUCT.md, DESIGN.md and the surface brief, and keeps them updated. Base cost medium to heavy.

| Skill | Does | Best for | Avoid for | Cost |
|---|---|---|---|---|
| new work (no command) | Decides extend / new surface / replacement world, commits it, builds, inspects | New app screens (Operate), whole redesigns, new pages in an existing world | A one-area fix; a quick marketing page | heavy |
| `shape` | Plans UX and UI before code | Unclear flows, information architecture | Pure visual polish | medium |
| `init` | Interview → PRODUCT.md | First run on a project | Projects that already have PRODUCT.md | medium |
| `document` | DESIGN.md from the code | Capturing an existing visual system | Overwriting a curated DESIGN.md | medium |
| `extract` | Consolidates repeated patterns into tokens and components | Drift across the codebase | New builds | medium |
| `critique` | Scored UX review (Nielsen, cognitive load, personas), saved snapshot | A deep, repeatable screen review | A diff review | heavy |
| `audit` | Technical checks: a11y, performance, responsive | Pre-ship technical pass | Aesthetic direction | medium |
| `polish` | Final quality pass; closes the critique backlog | Before shipping a surface | Early builds | medium |
| `bolder` / `quieter` | Turn up or down a design's intensity | Bland or loud surfaces | Operate surfaces that should stay standard (bolder) | light |
| `distill` | Strip to essentials | Cluttered screens | Content-thin pages | light |
| `delight` / `overdrive` | Personality; technically extraordinary effects | Marketing and showcase moments | Admin and tools | medium |
| `colorize` | Adds strategic color | Monochrome UIs | Tuning an existing palette (jakubkrehel/better-colors) | light |
| `typeset` | Type hierarchy and font choice | Changing the type voice | Keeping the current fonts (jakubkrehel/better-typography) | light |
| `layout` | Spacing, rhythm, hierarchy | Restructuring a layout | Small spacing fixes | light |
| `clarify` | UX copy, labels, errors | Copy tied to UX flow | Voice-only edits | light |
| `onboard` | First-run, empty states, activation | Onboarding and empty states | Everything else | medium |
| `harden` | Errors, i18n, edge cases | Production readiness | Visual direction | medium |
| `adapt` | Devices and screen sizes | Responsive work | Native feel on phones (emilkowalski/mobile-native) | medium |
| `optimize` | UI performance | Slow rendering, layout shift | Logic bugs | medium |
| `animate` | Motion thesis: one authored moment | A signature moment in an impeccable build | Micro-interaction code (emilkowalski/animate) | medium |
| `live` | In-browser element variants | Iterating visually with the dev server running | No dev server; native apps | heavy |

## Single skills

Load: Skill tool with the skill's name. `design-taste-frontend` reads its `references/` and runs its `scripts/` checks itself.

| Skill | Does | Best for | Avoid for | Cost |
|---|---|---|---|---|
| `design-taste-frontend` | tasteskill: anti-slop company and marketing sites, one system, hero and scroll moments, real photos and product UI, a browser checker and finish gate | Landing pages, company and product sites, portfolios, restyling a generic-looking marketing site | Dashboards, admin tools, multi-step product UI | heavy (launcher, many references, browser gate) |
| `brandkit` | Brand-board images | Only with an image tool | Claude Code without one | heavy |

## emilkowalski

Load: read `~/.claude/skills/emilkowalski/<skill>/SKILL.md`; companions `animate/RECIPES.md`, `review-animations/STANDARDS.md`, `improve-animations/AUDIT.md` + `PLAN-TEMPLATE.md`, `prototype/PICKER.md`.

| Skill | Does | Best for | Avoid for | Cost |
|---|---|---|---|---|
| `animate` | Builds motion: whether, purpose, tool, properties, curve, interruption, exit | Any UI motion | GSAP scroll stories | light |
| `review-animations` (user-only) | Critiques motion code against a strict bar | A diff or component with motion | Proposing new motion | light |
| `improve-animations` | Whole-app motion audit + plans for other agents | "Make the whole app feel better" | One component | medium |
| `find-animation-opportunities` | Proposes where motion belongs, with values | "Make it feel alive" | Implementing | light |
| `animation-vocabulary` | Names an effect from a description | "What's it called when…" | Everything else | light |
| `mobile-native` | Phone fixes: 100vh, tap highlight, input zoom, notch, sticky hover, sheets | A web app on phones | Desktop-only surfaces | light |
| `prototype` (user-only) | Several versions behind a live picker | Comparing motion and feel | Comparing layouts inside the page (jakubkrehel/variant) | medium |
| `pick-ui-library` (user-only) | Curated library picks | Choosing charts, toasts, OTP, DnD… | Already-decided stacks | light |
| `emil-design-eng` | Polish philosophy, component and motion principles | Detail polish and "does this feel right" | Visual direction | medium (670 lines) |

## jakubkrehel

Load: read `~/.claude/skills/jakubkrehel/<skill>/SKILL.md`; companions sit in the same folder. `better-interface` pulls in all six `better-*` skills.

| Skill | Does | Best for | Avoid for | Cost |
|---|---|---|---|---|
| `better-typography` | Scale, line height, tracking, wrapping, tabular numbers | Type fixes inside the current fonts | Changing the type voice | light |
| `better-colors` | Ramps, semantic tokens, contrast | Palette systems and contrast | Adding color to a gray UI | light |
| `better-layout` | Grouping, alignment, reading order, spacing | Layout fixes | Restructures | light |
| `better-writing` | Voice, verb-first buttons, errors, empty states | Product copy | Marketing copy | light |
| `better-accessibility` | Semantics, focus, keyboard, forms, zoom | A11y fixes | Visual direction | light |
| `better-ui` | Concentric radius, optical alignment, depth, hit areas, icon motion | Detail polish | Big changes | light |
| `better-interface` | All six `better-*` as one screen review | A quick, evidence-based screen review | Diff reviews | medium |
| `interface-review` (user-only) | Reviews a branch, PR or diff across all areas | Change reviews | Whole-app audits | medium |
| `break` (user-only) | Renders a component in every state on a temp page | Stress tests | Building features | medium |
| `variant` (user-only) | Variants built into the real page, then promote one | Polishing one component | Early layout exploration | medium |
| `explain-interface` (user-only) | How an effect or site was built | Reverse-engineering | Building | light |

## mattpocock

Load: Skill tool `mattpocock-skills:<skill>`. Files: glob `~/.claude/plugins/cache/*/mattpocock-skills/*/skills/**/SKILL.md`. Process only, no visual judgement.

| Skill | Does | Best for | Avoid for | Cost |
|---|---|---|---|---|
| `grilling` | Relentless interview down a design tree | A vague brief | Clear requests | medium |
| `prototype` | Throwaway code: UI branch (several versions on one route) or logic branch (HTML state-machine walkthrough) | Early layout questions; complex UI state | Polishing a final component | medium |
| `tdd` | Red-green slices at the right seams | Components with real behaviour | Pure styling | medium |
| `code-review` | Diff reviewed on two axes: repo standards and spec | Branch and PR reviews | UI craft (jakubkrehel/interface-review) | medium |
| `diagnosing-bugs` | Feedback loop → reproduce → hypothesise → fix + regression test | Broken or regressed UI | Visual taste issues | medium |
| `research` | Background agent, primary sources, cited file | Library and API facts | Design direction | light |
| `writing-for-agents` | How to write skills, AGENTS.md, pointed-at docs | Editing DESIGN.md, AGENTS.md, skills | Product copy | light |
| `domain-modeling` | CONTEXT.md glossary and ADRs | Naming, terminology | Visuals | light |
| `codebase-design` | Deep-module vocabulary | Component API shape | Visuals | light |
| `wizard` | Bash wizard for human-only steps | Credentials, dashboards, cutovers | Anything the agent can do | light |
| `grill-with-docs` (user-only) | Grilling that writes CONTEXT.md and ADRs | Vague brief inside a repo | — | medium |
| `to-spec` → `to-tickets` → `implement` (user-only, tracker) | Spec → tracer-bullet tickets → TDD build + review | Multi-session builds | One-session work | heavy |
| `handoff` (user-only) | Portable handoff document | Moving work to a new session or folder | — | light |
| `improve-codebase-architecture` (user-only) | Finds deepening opportunities, HTML report | Codebase upkeep | UI tasks | medium |

Not for UI; route through `/mattpocock-skills:ask-matt`: `triage`, `wayfinder`, `resolving-merge-conflicts`, `setup-matt-pocock-skills`, `grill-me`, `teach`, `to-questionnaire`, `wait-what`, `pr`, `retro`, the `writing-*` skills, `git-guardrails-claude-code`, `migrate-to-shoehorn`, `scaffold-exercises`, `setup-pre-commit`.

## Keeping this current

After updating a family, re-check its rows here and in SKILL.md's routing table:

- **design-taste-frontend, brandkit:** `npx skills update`; then re-read the skill's description.
- **emilkowalski, jakubkrehel:** follow the "Updating" section of each router's own SKILL.md, then list its subfolders.
- **impeccable:** read `impeccable/scripts/command-metadata.json` for the command list.
- **mattpocock:** the plugin updates itself; read the `skills` array in its `.claude-plugin/plugin.json`.
